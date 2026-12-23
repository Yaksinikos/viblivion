// deko3d backend. Heap-backed blocks fail when memory runs out; deko3d's abort.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkMemory.h"

#include <stdlib.h>

#include <algorithm>

namespace rhi
{
namespace dk
{

// ---- timeline -----------------------------------------------------------------------------------------------------

uint64_t Timeline::Begin()
{
    std::unique_lock<std::mutex> kLock(m_kMutex);
    for (;;)
    {
        uint64_t s = m_uiNext++;
        Entry& e = m_akRing[s % kRing];
        if (e.serial && !e.done)
        {
            // An open list keeps its slot: skip this serial.
            if (!e.submitted)
            {
                VIBLIVION_DK_LOG_ONCE("deko3d: fence ring reached an open list; serial skipped");
                continue;
            }
            DkFence* pFence = &e.fence;
            kLock.unlock();
            dkFenceWait(pFence, -1);
            Poll();
            kLock.lock();
        }
        e.serial = s;
        e.submitted = e.done = false;
        return s;
    }
}

void Timeline::Submit(uint64_t uiSerial, DkCmdList hList, uint32_t uiEntries, uint32_t uiBytes, bool bFlush)
{
    uiEntries += kSubmitEntries;
    for (;;)
    {
        DkFence* pFence = nullptr;
        {
            std::lock_guard<std::mutex> kLock(m_kMutex);
            if (m_kInFlight.empty() ||
                (m_uiInFlightEntries + uiEntries <= kGpfifoBudget && m_uiInFlightBytes + uiBytes <= kBytesBudget))
                break;
            const Entry& e = m_akRing[m_kInFlight.front().serial % kRing];
            if (e.serial == m_kInFlight.front().serial && !e.done)
                pFence = (DkFence*)&e.fence;
        }
        if (pFence && m_bUnflushed)
        {
            dkQueueFlush(m_hQueue);  // the fence may be the unsent one's
            m_bUnflushed = false;
        }
        if (pFence)
            dkFenceWait(pFence, -1);
        Poll();
    }
    if (hList)
        dkQueueSubmitCommands(m_hQueue, hList);
    std::lock_guard<std::mutex> kLock(m_kMutex);
    Entry& e = m_akRing[uiSerial % kRing];
    dkQueueSignalFence(m_hQueue, &e.fence, true);
    m_bUnflushed = !bFlush;
    if (bFlush)
        dkQueueFlush(m_hQueue);
    static const bool s_bSync = getenv("VIBLIVION_DK_SYNC") && atoi(getenv("VIBLIVION_DK_SYNC"));
    if (s_bSync && bFlush)
        dkQueueWaitIdle(m_hQueue);
    e.submitted = true;
    m_kInFlight.push_back({uiSerial, uiEntries, uiBytes});
    m_uiInFlightEntries += uiEntries;
    m_uiInFlightBytes += uiBytes;
}

void Timeline::Poll()
{
    std::lock_guard<std::mutex> kLock(m_kMutex);
    while (!m_kInFlight.empty())
    {
        Entry& e = m_akRing[m_kInFlight.front().serial % kRing];
        if (e.serial == m_kInFlight.front().serial && !e.done)
        {
            if (dkFenceWait(&e.fence, 0) != DkResult_Success)
                break;
            e.done = true;
        }
        m_uiInFlightEntries -= m_kInFlight.front().entries;
        m_uiInFlightBytes -= m_kInFlight.front().bytes;
        m_kInFlight.pop_front();
    }
}

bool Timeline::IsDone(uint64_t uiSerial)
{
    if (!uiSerial)
        return true;
    for (int iPass = 0; iPass < 2; iPass++)
    {
        {
            std::lock_guard<std::mutex> kLock(m_kMutex);
            const Entry& e = m_akRing[uiSerial % kRing];
            if (e.serial != uiSerial)
                return uiSerial < m_uiNext;  // the slot moved on: long finished
            if (e.done)
                return true;
            if (!e.submitted)
                return false;
        }
        if (!iPass)
            Poll();
    }
    return false;
}

bool Timeline::Wait(uint64_t uiSerial)
{
    if (IsDone(uiSerial))
        return true;
    DkFence* pFence;
    {
        std::lock_guard<std::mutex> kLock(m_kMutex);
        Entry& e = m_akRing[uiSerial % kRing];
        if (e.serial != uiSerial || e.done)
            return true;
        if (!e.submitted)
            return false;
        pFence = &e.fence;
    }
    dkFenceWait(pFence, -1);
    Poll();
    return true;
}

uint64_t Timeline::Newest()
{
    std::lock_guard<std::mutex> kLock(m_kMutex);
    return m_uiNext - 1;
}

// ---- blocks -------------------------------------------------------------------------------------------------------

static DkMemBlock CreateBlock(DkDevice hDevice, uint32_t uiFlags, uint32_t uiSize)
{
    void* pStorage = aligned_alloc(DK_MEMBLOCK_ALIGNMENT, AlignUp(uiSize, DK_MEMBLOCK_ALIGNMENT));
    if (!pStorage)
        return nullptr;
    DkMemBlockMaker k;
    dkMemBlockMakerDefaults(&k, hDevice, uiSize);
    k.flags = uiFlags;
    k.storage = pStorage;
    DkMemBlock h = dkMemBlockCreate(&k);
    if (!h)
        free(pStorage);
    return h;
}

static void DestroyBlockMem(DkMemBlock h, void* pStorage)
{
    dkMemBlockDestroy(h);
    free(pStorage);
}

// deko3d does not return the storage pointer of GPU-only blocks.
struct BlockStorage
{
    DkMemBlock h;
    void* p;
};
static std::mutex s_kStorageMutex;
static std::vector<BlockStorage> s_kStorage;

static DkMemBlock CreateTracked(DkDevice hDevice, uint32_t uiFlags, uint32_t uiSize)
{
    void* pStorage = aligned_alloc(DK_MEMBLOCK_ALIGNMENT, AlignUp(uiSize, DK_MEMBLOCK_ALIGNMENT));
    if (!pStorage)
        return nullptr;
    DkMemBlockMaker k;
    dkMemBlockMakerDefaults(&k, hDevice, uiSize);
    k.flags = uiFlags;
    k.storage = pStorage;
    DkMemBlock h = dkMemBlockCreate(&k);
    if (!h)
    {
        free(pStorage);
        return nullptr;
    }
    std::lock_guard<std::mutex> kLock(s_kStorageMutex);
    s_kStorage.push_back({h, pStorage});
    return h;
}

static void DestroyTracked(DkMemBlock h)
{
    void* p = 0;
    {
        std::lock_guard<std::mutex> kLock(s_kStorageMutex);
        for (size_t i = 0; i < s_kStorage.size(); i++)
            if (s_kStorage[i].h == h)
            {
                p = s_kStorage[i].p;
                s_kStorage[i] = s_kStorage.back();
                s_kStorage.pop_back();
                break;
            }
    }
    DestroyBlockMem(h, p);
}

// ---- heap ---------------------------------------------------------------------------------------------------------

void MemHeap::Init(DkDevice hDevice, uint32_t uiFlags, uint32_t uiBlockBytes, uint64_t uiKeepBytes, const char* pName)
{
    m_hDevice = hDevice;
    m_uiFlags = uiFlags;
    m_uiBlockBytes = (uint32_t)AlignUp(std::max<uint32_t>(uiBlockBytes, 1u << 20), DK_MEMBLOCK_ALIGNMENT);
    m_uiKeepBytes = uiKeepBytes;
    m_pName = pName;
}

bool MemHeap::AllocIn(Block& b, uint32_t uiSize, uint32_t uiAlign, MemAlloc& kOut)
{
    for (size_t i = 0; i < b.free.size(); i++)
    {
        Range r = b.free[i];
        // Over a page: aligned within the block, as dkImageInitialize checks.
        uint64_t uiStart =
            uiAlign > DK_MEMBLOCK_ALIGNMENT ? AlignUp(r.offset, uiAlign) : AlignUp(b.gpu + r.offset, uiAlign) - b.gpu;
        if (uiStart + uiSize > (uint64_t)r.offset + r.size)
            continue;
        uint32_t uiHead = (uint32_t)uiStart - r.offset;
        uint32_t uiTail = r.offset + r.size - ((uint32_t)uiStart + uiSize);
        b.free.erase(b.free.begin() + i);
        if (uiTail)
            b.free.insert(b.free.begin() + i, {(uint32_t)uiStart + uiSize, uiTail});
        if (uiHead)
            b.free.insert(b.free.begin() + i, {r.offset, uiHead});
        b.used += uiSize;
        kOut.block = &b;
        kOut.mem = b.mem;
        kOut.offset = (uint32_t)uiStart;
        kOut.size = uiSize;
        kOut.gpu = b.gpu + uiStart;
        kOut.cpu = b.cpu ? b.cpu + uiStart : nullptr;
        m_aUsed.fetch_add(uiSize, std::memory_order_relaxed);
        return true;
    }
    return false;
}

bool MemHeap::Alloc(uint32_t uiSize, uint32_t uiAlign, MemAlloc& kOut)
{
    uiSize = (uint32_t)AlignUp(std::max<uint32_t>(uiSize, 1), 16);
    uiAlign = std::max<uint32_t>(uiAlign, 16);
    std::lock_guard<std::mutex> kLock(m_kMutex);
    for (Block* b : m_kBlocks)
        if (b->size - b->used >= uiSize && AllocIn(*b, uiSize, uiAlign, kOut))
            return true;
    uint32_t uiBlock = uiSize + uiAlign > m_uiBlockBytes
                           ? (uint32_t)AlignUp((uint64_t)uiSize + uiAlign, DK_MEMBLOCK_ALIGNMENT)
                           : m_uiBlockBytes;
    DkMemBlock h = CreateTracked(m_hDevice, m_uiFlags, uiBlock);
    if (!h)
    {
        Log("deko3d: %s heap: no memory for a %u KB block (%llu MB reserved)", m_pName, uiBlock >> 10,
            (unsigned long long)(m_aReserved.load() >> 20));
        return false;
    }
    Block* b = new Block();
    b->mem = h;
    b->cpu = (uint8_t*)dkMemBlockGetCpuAddr(h);
    b->gpu = dkMemBlockGetGpuAddr(h);
    b->size = uiBlock;
    b->used = 0;
    b->free.push_back({0, uiBlock});
    m_kBlocks.push_back(b);
    m_aReserved.fetch_add(uiBlock, std::memory_order_relaxed);
    return AllocIn(*b, uiSize, uiAlign, kOut);
}

void MemHeap::Free(MemAlloc& k)
{
    if (!k.block)
        return;
    std::lock_guard<std::mutex> kLock(m_kMutex);
    Block* b = (Block*)k.block;
    Range r = {k.offset, k.size};
    auto it = std::lower_bound(b->free.begin(), b->free.end(), r,
                               [](const Range& a, const Range& c) { return a.offset < c.offset; });
    it = b->free.insert(it, r);
    if (it + 1 != b->free.end() && it->offset + it->size == (it + 1)->offset)
    {
        it->size += (it + 1)->size;
        b->free.erase(it + 1);
    }
    if (it != b->free.begin() && (it - 1)->offset + (it - 1)->size == it->offset)
    {
        (it - 1)->size += it->size;
        b->free.erase(it);
    }
    b->used -= k.size;
    m_aUsed.fetch_sub(k.size, std::memory_order_relaxed);
    k = MemAlloc();
    if (b->used)
        return;
    uint64_t uiEmpty = 0;
    for (Block* o : m_kBlocks)
        if (!o->used && o != b)
            uiEmpty += o->size;
    if (uiEmpty + b->size <= m_uiKeepBytes && b->size == m_uiBlockBytes)
        return;
    m_aReserved.fetch_sub(b->size, std::memory_order_relaxed);
    DestroyTracked(b->mem);
    m_kBlocks.erase(std::find(m_kBlocks.begin(), m_kBlocks.end(), b));
    delete b;
}

void MemHeap::Shutdown()
{
    std::lock_guard<std::mutex> kLock(m_kMutex);
    for (Block* b : m_kBlocks)
    {
        DestroyTracked(b->mem);
        delete b;
    }
    m_kBlocks.clear();
    m_aReserved = 0;
    m_aUsed = 0;
}

// ---- linear pool --------------------------------------------------------------------------------------------------

void LinearPool::Init(DkDevice hDevice, Timeline* pTimeline, uint32_t uiFlags, uint32_t uiBlockBytes,
                      uint64_t uiBaseBytes, uint64_t uiMaxBytes, const char* pName)
{
    m_hDevice = hDevice;
    m_pTimeline = pTimeline;
    m_uiFlags = uiFlags;
    m_uiBlockBytes = (uint32_t)AlignUp(std::max<uint32_t>(uiBlockBytes, 64u << 10), DK_MEMBLOCK_ALIGNMENT);
    m_uiBaseBytes = uiBaseBytes;
    m_uiMaxBytes = std::max(uiMaxBytes, (uint64_t)m_uiBlockBytes * 2);
    m_pName = pName;
}

bool LinearPool::NewBlock(uint32_t uiSize, bool bOneOff)
{
    DkMemBlock h = CreateBlock(m_hDevice, m_uiFlags, uiSize);
    if (!h)
    {
        Log("deko3d: %s pool: no memory for a %u KB block", m_pName, uiSize >> 10);
        return false;
    }
    Block b;
    b.mem = h;
    b.cpu = (uint8_t*)dkMemBlockGetCpuAddr(h);
    b.gpu = dkMemBlockGetGpuAddr(h);
    b.size = uiSize;
    b.used = 0;
    b.lastSerial = 0;
    b.oneOff = bOneOff;
    m_kBlocks.push_back(b);
    m_aReserved.fetch_add(uiSize, std::memory_order_relaxed);
    return true;
}

void LinearPool::DestroyBlock(size_t i)
{
    Block& b = m_kBlocks[i];
    m_aReserved.fetch_sub(b.size, std::memory_order_relaxed);
    // The storage of a CPU-visible block is its CPU address.
    DestroyBlockMem(b.mem, b.cpu);
    if (m_iCur == (int)i)
        m_iCur = -1;
    else if (m_iCur == (int)m_kBlocks.size() - 1)
        m_iCur = (int)i;
    m_kBlocks[i] = m_kBlocks.back();
    m_kBlocks.pop_back();
}

bool LinearPool::Alloc(uint32_t uiSize, uint32_t uiAlign, uint64_t uiSerial, Slice& kOut, bool bForce)
{
    uiAlign = std::max<uint32_t>(uiAlign, 4);
    uiSize = (uint32_t)AlignUp(std::max<uint32_t>(uiSize, 4), 4);
    std::lock_guard<std::mutex> kLock(m_kMutex);
    auto Take = [&](Block& b) -> bool {
        uint64_t uiStart = AlignUp(b.gpu + b.used, uiAlign) - b.gpu;
        if (uiStart + uiSize > b.size)
            return false;
        b.used = (uint32_t)uiStart + uiSize;
        b.lastSerial = std::max(b.lastSerial, uiSerial);
        kOut.mem = b.mem;
        kOut.offset = (uint32_t)uiStart;
        kOut.cpu = b.cpu + uiStart;
        kOut.gpu = b.gpu + uiStart;
        return true;
    };
    if (uiSize + uiAlign > m_uiBlockBytes)
    {
        for (size_t i = 0; i < m_kBlocks.size(); i++)
            if (m_kBlocks[i].oneOff && m_pTimeline->IsDone(m_kBlocks[i].lastSerial))
                DestroyBlock(i--);
        if (!NewBlock((uint32_t)AlignUp((uint64_t)uiSize + uiAlign, DK_MEMBLOCK_ALIGNMENT), true))
            return false;
        m_kBlocks.back().used = 0;
        return Take(m_kBlocks.back());
    }
    if (m_iCur >= 0 && Take(m_kBlocks[m_iCur]))
        return true;
    for (size_t i = 0; i < m_kBlocks.size(); i++)
    {
        Block& b = m_kBlocks[i];
        if ((int)i == m_iCur || b.oneOff || !m_pTimeline->IsDone(b.lastSerial))
            continue;
        b.used = 0;
        b.lastSerial = 0;
        m_iCur = (int)i;
        return Take(b);
    }
    if (!bForce && Reserved() + m_uiBlockBytes > m_uiMaxBytes)
        return false;
    if (!NewBlock(m_uiBlockBytes, false))
        return false;
    m_iCur = (int)m_kBlocks.size() - 1;
    return Take(m_kBlocks.back());
}

void LinearPool::Trim()
{
    std::lock_guard<std::mutex> kLock(m_kMutex);
    for (size_t i = 0; i < m_kBlocks.size(); i++)
    {
        Block& b = m_kBlocks[i];
        if ((int)i == m_iCur || !m_pTimeline->IsDone(b.lastSerial))
            continue;
        if (b.oneOff || Reserved() > m_uiBaseBytes)
            DestroyBlock(i--);
    }
}

void LinearPool::Shutdown()
{
    std::lock_guard<std::mutex> kLock(m_kMutex);
    while (!m_kBlocks.empty())
        DestroyBlock(m_kBlocks.size() - 1);
    m_iCur = -1;
}

}  // namespace dk
}  // namespace rhi

#endif
