// deko3d backend: GPU memory, and a serial with a fence per command list.
#pragma once

#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkCommon.h"

#include <deque>
#include <mutex>
#include <vector>

namespace rhi
{
namespace dk
{

class Timeline
{
public:
    void Init(DkQueue hQueue) { m_hQueue = hQueue; }
    // Waits while the fence ring still holds the slot's older serial.
    uint64_t Begin();
    // Caller holds the queue mutex. bFlush false: the next Submit kicks both.
    void Submit(uint64_t uiSerial, DkCmdList hList, uint32_t uiEntries, uint32_t uiBytes, bool bFlush = true);
    bool IsDone(uint64_t uiSerial);
    bool Wait(uint64_t uiSerial);
    void Poll();
    uint64_t Newest();

private:
    enum
    {
        kRing = 1024
    };
    struct Entry
    {
        uint64_t serial = 0;
        bool submitted = false, done = false;
        DkFence fence;
    };
    std::mutex m_kMutex;
    Entry m_akRing[kRing];
    struct InFlight
    {
        uint64_t serial;
        uint32_t entries, bytes;
    };
    std::deque<InFlight> m_kInFlight;
    // Kept under the channel's 2048-entry ring.
    uint32_t m_uiInFlightEntries = 0;
    // Kept under the command pools' caps (64 + 16 MB).
    uint64_t m_uiInFlightBytes = 0;
    static constexpr uint64_t kBytesBudget = 24ull << 20;
    static constexpr uint32_t kSubmitEntries = 8;
    static constexpr uint32_t kGpfifoBudget = 1024;
    uint64_t m_uiNext = 1;
    DkQueue m_hQueue = nullptr;
    bool m_bUnflushed = false;
};

struct MemAlloc
{
    void* block = nullptr;
    DkMemBlock mem = nullptr;
    uint32_t offset = 0, size = 0;
    DkGpuAddr gpu = DK_GPU_ADDR_INVALID;
    uint8_t* cpu = nullptr;  // null for GPU-only memory
};

class MemHeap
{
public:
    void Init(DkDevice hDevice, uint32_t uiFlags, uint32_t uiBlockBytes, uint64_t uiKeepBytes, const char* pName);
    bool Alloc(uint32_t uiSize, uint32_t uiAlign, MemAlloc& kOut);
    void Free(MemAlloc& k);
    void Shutdown();
    uint64_t Reserved() const { return m_aReserved.load(std::memory_order_relaxed); }
    uint64_t Used() const { return m_aUsed.load(std::memory_order_relaxed); }

private:
    struct Range
    {
        uint32_t offset, size;
    };
    struct Block
    {
        DkMemBlock mem;
        uint8_t* cpu;
        DkGpuAddr gpu;
        uint32_t size, used;
        std::vector<Range> free;
    };
    bool AllocIn(Block& b, uint32_t uiSize, uint32_t uiAlign, MemAlloc& kOut);
    std::mutex m_kMutex;
    std::vector<Block*> m_kBlocks;
    DkDevice m_hDevice = nullptr;
    uint32_t m_uiFlags = 0, m_uiBlockBytes = 0;
    uint64_t m_uiKeepBytes = 0;
    const char* m_pName = "";
    std::atomic<uint64_t> m_aReserved{0}, m_aUsed{0};
};

struct Slice
{
    DkMemBlock mem = nullptr;
    uint32_t offset = 0;
    uint8_t* cpu = nullptr;
    DkGpuAddr gpu = DK_GPU_ADDR_INVALID;
};

class LinearPool
{
public:
    void Init(DkDevice hDevice, Timeline* pTimeline, uint32_t uiFlags, uint32_t uiBlockBytes, uint64_t uiBaseBytes,
              uint64_t uiMaxBytes, const char* pName);
    // False at the cap with every block in flight; bForce ignores the cap.
    bool Alloc(uint32_t uiSize, uint32_t uiAlign, uint64_t uiSerial, Slice& kOut, bool bForce = false);
    void Trim();
    void Shutdown();
    uint64_t Reserved() const { return m_aReserved.load(std::memory_order_relaxed); }

private:
    struct Block
    {
        DkMemBlock mem;
        uint8_t* cpu;
        DkGpuAddr gpu;
        uint32_t size, used;
        uint64_t lastSerial;
        bool oneOff;
    };
    bool NewBlock(uint32_t uiSize, bool bOneOff);
    void DestroyBlock(size_t i);
    std::mutex m_kMutex;
    std::vector<Block> m_kBlocks;
    int m_iCur = -1;
    DkDevice m_hDevice = nullptr;
    Timeline* m_pTimeline = nullptr;
    uint32_t m_uiFlags = 0, m_uiBlockBytes = 0;
    uint64_t m_uiBaseBytes = 0, m_uiMaxBytes = 0;
    const char* m_pName = "";
    std::atomic<uint64_t> m_aReserved{0};
};

}  // namespace dk
}  // namespace rhi

#endif
