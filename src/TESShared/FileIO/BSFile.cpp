// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/BSFile.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <io.h>
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/FileIO/BSFile.h"
#ifdef VIBLIVION
#include "Port/FindOverlay.h"
#include "Port/Platform.h"
#endif

// FUNCTION PC1.2.1 0x004300F0 XB1.2.1 0x82148308 PC1.2 0x0042FE50 PC1.1 0x0042E6E0 PC1.0 0x0042E7B0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00430110 XB1.2.1 ? PC1.2 0x0042FE70 PC1.1 0x00962B46 PC1.0 0x009629B6 XB1.0 ?.
wchar_t* CopyWideString(wchar_t* destination, const wchar_t* source)
{
    ptrdiff_t offset = reinterpret_cast<char*>(destination) -  // pointer-sized on 64-bit
        reinterpret_cast<const char*>(source);
    wchar_t value;
    do
    {
        value = *source;
        *reinterpret_cast<wchar_t*>(
            reinterpret_cast<char*>(const_cast<wchar_t*>(source)) + offset) =
            value;
        ++source;
    } while (value);
    return destination;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSStringT<wchar_t>::Set(const wchar_t* apString, UInt32 aiMaxLen)
{
    UInt32 inewLen;
    if (!apString || (inewLen = wcslen(apString)) <= aiMaxLen)
        inewLen = aiMaxLen;
    if (inewLen <= m_bufLen)
    {
        if (inewLen)
        {
            if (apString)
                CopyWideString(m_data, apString);
            else
                *m_data = 0;
        }
        else
        {
            delete m_data;
            inewLen = 0;
            m_data = 0;
            m_bufLen = 0;
        }
    }
    else
    {
        wchar_t* pold = m_data;
        m_data = new wchar_t[inewLen + 1];
        if (m_data)
        {
            if (apString)
                CopyWideString(m_data, apString);
            else
                *m_data = 0;
        }
        else
            inewLen = 0;
        delete pold;
        m_bufLen = inewLen <= 0xFFFF ? static_cast<UInt16>(inewLen) : 0xFFFF;
    }
    m_dataLen = inewLen <= 0xFFFF ? static_cast<UInt16>(inewLen) : 0xFFFF;
    return inewLen != 0;
}

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSStringT<wchar_t>& BSStringT<wchar_t>::operator+=(const wchar_t* source)
{
    if (source)
    {
        wchar_t* current = m_data;
        if (current)
        {
            UInt32 sourceLength = wcslen(source);
            UInt32 newLength = sourceLength + (m_dataLen == 0xFFFF ? wcslen(current) : m_dataLen);
            if (newLength > m_bufLen)
                Set(current, newLength);
            else
                m_dataLen = newLength <= 0xFFFF ? static_cast<UInt16>(newLength) : 0xFFFF;

            wcscat(m_data, source);
        }
        else
            Set(source, 0);
    }
    return *this;
}

// FUNCTION PC1.2.1 0x00430140 XB1.2.1 ? PC1.2 0x0042FEA0 PC1.1 0x0042E700 PC1.0 0x0042E7D0 XB1.0 ?.
BSFile::BSFile()
{
    m_eMode = READ_ONLY;
    m_uiBufferAllocSize = 0;
    m_uiBufferReadSize = 0;
    m_uiPos = 0;
    m_pBuffer = 0;
    m_pFile = 0;
    pFileName[0] = 0;
    iIOSize = 0;
    iResult = 0;
    iTrueFilePos = 0;
    iCurrentFilePos = 0;
    bUseAuxBuffer = false;
    m_pAuxBuffer = 0;
    iAuxBufferMinIndex = 0;
    iAuxBufferMaxIndex = 0;
    m_bGood = false;
    iAuxTrueFilePos = static_cast<UInt32>(-1);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00430970 XB1.2.1 0x82146C30 PC1.2 0x004306D0 PC1.1 0x0042F0A0 PC1.0 0x0042F170 XB1.0 ?.
BSFile::BSFile(const char* apName, NiFile::OpenMode aeMode, UInt32 aiBufferSize,
#ifndef XENON
    bool abTextMode)
#else
    bool abTextMode, _XCONTENT_DATA* apContentData)
#endif
{
    m_eMode = aeMode;
    m_pfnRead = ReadNoSwap;
    m_pfnWrite = WriteNoSwap;
    m_uiBufferAllocSize = aiBufferSize;
    m_uiBufferReadSize = 0;
    m_uiPos = 0;
    m_pBuffer = 0;
    m_pFile = 0;
    iTrueFilePos = 0;
    iIOSize = 0;
    iResult = 0;
    iFileSize = 0;
    iCurrentFilePos = 0;
    bUseAuxBuffer = false;
    m_pAuxBuffer = 0;
    iAuxTrueFilePos = static_cast<UInt32>(-1);
    iAuxBufferMinIndex = 0;
    iAuxBufferMaxIndex = 0;
    if (strlen(apName) >= sizeof(pFileName))
        this->pFileName[0] = 0;
    else
    {
        strcpy(pFileName, apName);
        if (aeMode == WRITE_ONLY)
        {
            Open(false, abTextMode);
#ifndef XENON
            return;
#endif
        }
    }
#ifdef XENON // the Xbox opens write files and then still records the content package
    if (aeMode == READ_ONLY)
        m_bGood = Exist();
    bIsDDX = false;
    m_pDevice = 0;
    if (apContentData)
        SetDevice(*apContentData);
#else
    if (aeMode == READ_ONLY)
        m_bGood = Exist();
#endif
}

#ifdef XENON
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821481D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void BSFile::SetDevice(_XCONTENT_DATA Device)
{
    if (!m_pDevice)
        m_pDevice = new _XCONTENT_DATA;
    memcpy(m_pDevice, &Device, sizeof(_XCONTENT_DATA));
}
#endif

// FUNCTION PC1.2.1 0x00430670 XB1.2.1 0x82146DB8 PC1.2 0x004303D0 PC1.1 0x0042EC60 PC1.0 0x0042ED30 XB1.0 ?.
BSFile::~BSFile()
{
    if (m_bGood && m_pFile) { Flush(); fclose(m_pFile); }
    void* buffer = m_pBuffer;
    FormHeap_Free(buffer);
    m_pBuffer = 0;
    m_pFile = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004303B0 XB1.2.1 0x82148090 PC1.2 0x00430110 PC1.1 0x0042EB90 PC1.0 0x0042EC60 XB1.0 ?.
void BSFile::Close()
{
    if (m_bGood && m_pFile)
    {
        Flush();
        fclose(m_pFile);
    }
    delete m_pBuffer;
    m_pBuffer = 0;
    m_pFile = 0;
}

// GLOBAL PC1.2.1 0x00B045D0 XB1.2.1 ? PC1.2 0x00B045D0 PC1.1 0x00AC61A0 PC1.0 0x00AB0BA8 XB1.0 ?. Name src: OR PDB
UInt32 uiTESStandardBufferSize = 0x10000;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042FE80 XB1.2.1 0x82146E18 PC1.2 0x0042FBE0 PC1.1 0x0042E840 PC1.0 0x0042E910 XB1.0 ?.
bool BSFile::Open(bool abWaitForOpen, bool abTextMode)
{
#ifdef XENON
    if (m_eFileMethod == FILE_USE_HANDLE ? m_hFile != INVALID_HANDLE_VALUE : m_pFile != 0)
#else
    if (m_pFile)
#endif
        return true;
    m_uiPos = 0;
    m_uiBufferReadSize = 0;
    m_pBuffer = 0;
#ifdef XENON
    if (m_eFileMethod == FILE_USE_HANDLE)
    {
        DWORD uiAccess;
        DWORD uiCreation;
        if (m_eMode == READ_ONLY)
        {
            uiAccess = GENERIC_READ;
            uiCreation = OPEN_EXISTING;
        }
        else if (m_eMode == WRITE_ONLY)
        {
            uiAccess = GENERIC_WRITE;
            uiCreation = CREATE_ALWAYS;
        }
        else
        {
            uiAccess = GENERIC_READ | GENERIC_WRITE;
            uiCreation = OPEN_EXISTING;
        }
        m_hFile = CreateFileA(pFileName, uiAccess, 7, 0, uiCreation, bUseAuxBuffer ? 0x20000080 : FILE_ATTRIBUTE_NORMAL, 0);
        if (m_hFile == INVALID_HANDLE_VALUE)
        {
            GetLastError();
            if (m_eMode == READ_ONLY)
                NiFile::InvokeReadErrorFunc(this);
        }
    }
    else
    {
#endif
    const char* cpMode;
    if (m_eMode == READ_ONLY)
        cpMode = abTextMode ? "rt" : "rb";
    else
        cpMode = abTextMode ? "r+t" : "r+b";
#ifdef VIBLIVION
    // Only read-only opens may come from a mod folder; write and read-write modes keep the plain path.
    m_pFile = m_eMode == READ_ONLY ? port::OpenReadFile(pFileName, cpMode) : fopen(pFileName, cpMode);
#else
    m_pFile = fopen(pFileName, cpMode);
#endif
    if (!m_pFile && m_eMode == WRITE_ONLY)
    {
        m_pFile = fopen(this->pFileName, abTextMode ? "wt" : "wb");
        if (m_pFile)
            fclose(m_pFile);
        m_pFile = fopen(pFileName, cpMode);
    }
#ifdef XENON
    }
    if (m_eFileMethod == FILE_USE_HANDLE ? m_hFile != INVALID_HANDLE_VALUE : m_pFile != 0)
#else
    if (m_pFile)
#endif
    {
        m_bGood = true;
        if (m_uiBufferAllocSize > 0 && !m_pBuffer)
        {
            bool wholeFile = m_uiBufferAllocSize == 0xFFFFFFFF;
            if (wholeFile)
                m_uiBufferAllocSize = GetFileSize();
            m_pBuffer = static_cast<char*>(
                FormHeap_Allocate(m_uiBufferAllocSize));
            if (wholeFile)
            {
                m_uiBufferReadSize = m_uiBufferAllocSize;
                m_uiPos = 0;
                UInt32 iread = DiskRead(m_pBuffer, m_uiBufferAllocSize);
                if (iread != m_uiBufferAllocSize)
                {
                    m_bGood = false;
                }
            }
        }
    }
    else
    {
        m_bGood = false;
    }
    return m_bGood;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042FF80 XB1.2.1 0x821470D0 PC1.2 0x0042FCE0 PC1.1 0x0042E940 PC1.0 0x0042EA10 XB1.0 ?.
void BSFile::Seek(SInt32 aiOffset, SInt32 aiWhence)
{
#ifdef XENON
    // the Xbox seeks a buffered file in memory, preferring the aux buffer window
    if (bUseAuxBuffer)
    {
        UInt32 iOldPos = iTrueFilePos;
        if (aiWhence == SEEK_CUR)
        {
            iTrueFilePos += aiOffset;
            if (iTrueFilePos > iFileSize) iTrueFilePos = iFileSize;
        }
        else if (aiWhence == SEEK_END)
            iTrueFilePos = iFileSize - abs(aiOffset);
        else
            iTrueFilePos = aiOffset;
        if (bAuxBufferActive)
        {
            if (iTrueFilePos >= iAuxBufferMinIndex && iTrueFilePos < iAuxBufferMaxIndex)
            {
                iAuxTrueFilePos = iTrueFilePos;
                iTrueFilePos = iOldPos;
                return;
            }
            iAuxTrueFilePos = -1;
        }
        m_uiPos += iTrueFilePos - iOldPos;
        if (m_uiPos > m_uiBufferReadSize) Flush();
        return;
    }
#endif
    UInt32 ipos;
    if (aiWhence == NiFile::ms_iSeekSet)
    {
        ipos = aiOffset;
        if (m_eMode == READ_ONLY)
        {
            aiWhence = NiFile::ms_iSeekCur;
            aiOffset -= iTrueFilePos;
        }
    }
    else if (aiWhence == NiFile::ms_iSeekCur)
    {
        ipos = this->iTrueFilePos + aiOffset;
    }
    else if (aiWhence == NiFile::ms_iSeekEnd)
    {
        ipos = GetSize() - aiOffset;
    }
    else
    {
        ipos = iTrueFilePos;
    }
    if (ipos != iTrueFilePos)
    {
        NiFile::Seek(aiOffset, aiWhence);
        iTrueFilePos = ipos;
    }
}

#ifdef XENON
// Reads [aiMinIndex, aiMinIndex + aiMaxIndex) into memory so reads and seeks of the form stay off the disk.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82147D20 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool BSFile::AddAuxBuffer(UInt32 aiMinIndex, UInt32 aiMaxIndex)
{
    if (!m_pAuxBuffer)
    {
        iAuxBufferMinIndex = aiMinIndex;
        iAuxBufferMaxIndex = aiMinIndex + aiMaxIndex;
        m_pAuxBuffer = static_cast<char*>(FormHeap_Allocate(aiMaxIndex));
        if (!m_pAuxBuffer)
            return false;
        Seek(aiMinIndex, NiFile::ms_iSeekSet);
        if (ReadF(m_pAuxBuffer, aiMaxIndex) != aiMaxIndex)
        {
            if (m_pAuxBuffer)
                FormHeap_Free(m_pAuxBuffer);
            m_pAuxBuffer = 0;
            iAuxTrueFilePos = -1;
            iAuxBufferMaxIndex = 0;
            iAuxBufferMinIndex = 0;
            return false;
        }
        bAuxBufferActive = true;
    }
    return true;
}
#endif

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00430240 XB1.2.1 0x82147260 PC1.2 0x0042FFA0 PC1.1 0x0042E9D0 PC1.0 0x0042EAA0 XB1.0 ?.
UInt32 BSFile::GetSize()
{
    iFileSize = 0;
    if (m_eMode == WRITE_ONLY) Flush();
    Open(false, false);
    if (m_pFile)
    {
        UInt32 uioldPos = ftell(m_pFile);
        fseek(m_pFile, 0, SEEK_END);
        this->iFileSize = ftell(m_pFile);
        fseek(m_pFile, uioldPos, SEEK_SET);
    }
    return iFileSize;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004300D0 XB1.2.1 0x82147CE0 PC1.2 0x0042FE30 PC1.1 0x0042EB70 PC1.0 0x0042EC40 XB1.0 ?.
bool BSFile::Exists()
{
#ifdef VIBLIVION
    return port::AccessReadFile(pFileName, 0) != -1;
#else
    return _access(pFileName, 0) != -1;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00430010 XB1.2.1 0x82147360 PC1.2 0x0042FD70 PC1.1 0x0042EA40 PC1.0 0x0042EB10 XB1.0 ?.
UInt32 BSFile::GetFileSize() const
{
    if (!iFileSize) const_cast<BSFile*>(this)->GetSize();
    return this->iFileSize;
}

#ifdef XENON
extern bool bDiskReadActive;
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004302B0 XB1.2.1 0x82147620 PC1.2 0x00430010 PC1.1 0x0042ECF0 PC1.0 0x0042EDC0 XB1.0 ?.
UInt32 BSFile::ReadF(void* apBuffer, UInt32 aiBytes)
{
    // GLOBAL PC1.2.1 0x00B33A00 XB1.2.1 ? PC1.2 0x00B33A00 PC1.1 0x00AEBD00 PC1.0 0x00AD5E00 XB1.0 ? `BSFile::ReadF'::`2'::$S1. Name src: EXE
    // GLOBAL PC1.2.1 0x00B33980 XB1.2.1 ? PC1.2 0x00B33980 PC1.1 0x00AEBC80 PC1.0 0x00AD5D80 XB1.0 ? `BSFile::ReadF'::`2'::ReadCritSection. Name src: inferred
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A17B60 XB1.2.1 ? PC1.2 0x00A17880 PC1.1 0x009EFC70 PC1.0 0x009DE620 XB1.0 ?.
    static BSCriticalSection ReadCritSection;
#ifdef XENON // the aux buffer serves repeat reads; DVD reads refill on 2KB sectors and large aligned reads go direct
    if (m_eFileMethod == FILE_USE_HANDLE ? m_hFile == INVALID_HANDLE_VALUE : !m_pFile)
        Open(false, false);
    if (!bUseAuxBuffer)
    {
        UInt32 ibytesRead = NiFile::FileRead(static_cast<UInt8*>(apBuffer), aiBytes);
        iTrueFilePos += ibytesRead;
        return ibytesRead;
    }
    if (bAuxBufferActive && iAuxTrueFilePos != static_cast<UInt32>(-1))
    {
        if (iAuxTrueFilePos + aiBytes <= iAuxBufferMaxIndex)
        {
            memcpy(apBuffer, m_pAuxBuffer - iAuxBufferMinIndex + iAuxTrueFilePos, aiBytes);
            iAuxTrueFilePos += aiBytes;
            return aiBytes;
        }
        bAuxBufferActive = false;
        Seek(iAuxTrueFilePos, NiFile::ms_iSeekSet);
        iAuxTrueFilePos = static_cast<UInt32>(-1);
        bAuxBufferActive = true;
    }
    UInt32 total = 0;
    UInt32 available = m_uiBufferReadSize - m_uiPos;
    if (aiBytes > available)
    {
        if (available)
        {
            memcpy(apBuffer, m_pBuffer + m_uiPos, available);
            apBuffer = static_cast<UInt8*>(apBuffer) + available;
            aiBytes -= available;
            total = available;
        }
        Flush();
        while (aiBytes)
        {
            UInt32 position = iTrueFilePos + total;
            SInt32 sectorStart = (position & ~0x7FF) - position;
            if (!sectorStart && !(m_uiBufferAllocSize & 0x7FF) && aiBytes > m_uiBufferAllocSize && !((UInt32)apBuffer & 3))
            {
                UInt32 read = aiBytes / m_uiBufferAllocSize * m_uiBufferAllocSize;
                if (position != iCurrentFilePos
                    && SetFilePointer(m_hFile, position - iCurrentFilePos, 0, FILE_CURRENT) == INVALID_SET_FILE_POINTER
                    && GetLastError())
                    m_bGood = false;
                ReadCritSection.Enter(0);
                bDiskReadActive = true;
                read = DiskRead(apBuffer, read);
                bDiskReadActive = false;
                ReadCritSection.Leave();
                iCurrentFilePos = position + read;
                apBuffer = static_cast<UInt8*>(apBuffer) + read;
                total += read;
                aiBytes -= read;
            }
            else
            {
                m_uiPos = -sectorStart;
                UInt32 start = iTrueFilePos + sectorStart + total;
                if (start != iCurrentFilePos
                    && SetFilePointer(m_hFile, start - iCurrentFilePos, 0, FILE_CURRENT) == INVALID_SET_FILE_POINTER
                    && GetLastError())
                    m_bGood = false;
                ReadCritSection.Enter(0);
                bDiskReadActive = true;
                m_uiBufferReadSize = DiskRead(m_pBuffer, m_uiBufferAllocSize);
                bDiskReadActive = false;
                ReadCritSection.Leave();
                iCurrentFilePos = m_uiBufferReadSize + start;
                if (!m_uiBufferReadSize)
                    break;
                available = m_uiBufferReadSize - m_uiPos;
                if (aiBytes <= available)
                {
                    memcpy(apBuffer, m_pBuffer + m_uiPos, aiBytes);
                    total += aiBytes;
                    m_uiPos += aiBytes;
                    break;
                }
                memcpy(apBuffer, m_pBuffer + m_uiPos, available);
                total += available;
                aiBytes -= available;
                apBuffer = static_cast<UInt8*>(apBuffer) + (m_uiBufferReadSize - m_uiPos);
            }
        }
        iTrueFilePos += total;
        return total;
    }
    memcpy(apBuffer, m_pBuffer + m_uiPos, aiBytes);
    m_uiPos += aiBytes;
    iTrueFilePos += aiBytes;
    return aiBytes;
#else
    if (!m_pFile) Open(false, false);
    UInt32 ibytesRead = NiFile::FileRead(static_cast<UInt8*>(apBuffer), aiBytes);
    iTrueFilePos += ibytesRead;
    return ibytesRead;
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00430030 XB1.2.1 0x821479F8 PC1.2 0x0042FD90 PC1.1 0x0042EA60 PC1.0 0x0042EB30 XB1.0 ?.
UInt32 BSFile::WriteF(const void* apBuffer, UInt32 aiBytes)
{
    UInt32 ibytesWritten = FileWrite(static_cast<const UInt8*>(apBuffer), aiBytes);
    iTrueFilePos += ibytesWritten;
    return ibytesWritten;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00430050 XB1.2.1 ? PC1.2 0x0042FDB0 PC1.1 0x0042EA80 PC1.0 0x0042EB50 XB1.0 ?.
UInt32 BSFile::ReadNoSwap(NiBinaryStream* stream, void* buffer, UInt32 bytes,
    UInt32*, UInt32)
{ return static_cast<BSFile*>(stream)->ReadF(buffer, bytes); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00430070 XB1.2.1 ? PC1.2 0x0042FDD0 PC1.1 0x0042EAA0 PC1.0 0x0042EB70 XB1.0 ?.
UInt32 BSFile::WriteNoSwap(NiBinaryStream* stream, const void* buffer,
    UInt32 bytes, UInt32*, UInt32)
{ return static_cast<BSFile*>(stream)->WriteF(buffer, bytes); }

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004307F0 XB1.2.1 0x82147A30 PC1.2 0x00430550 PC1.1 0x0042ED80 PC1.0 0x0042EE50 XB1.0 ?.
void BSFile::SetEndianSwap(bool bDoSwap) throw()
{
    if (bDoSwap)
    {
        m_pfnRead = RdSwap;
        m_pfnWrite = WrSwap;
    }
    else
    {
        m_pfnRead = ReadNoSwap;
        m_pfnWrite = WriteNoSwap;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00430090 XB1.2.1 0x82147A98 PC1.2 0x0042FDF0 PC1.1 0x0042EAC0 PC1.0 0x0042EB90 XB1.0 ?.
UInt32 BSFile::RdSwap(NiBinaryStream* apThis, void* apBuffer, UInt32 aiBytes,
    UInt32* apComponentSizes, UInt32 aiNumComponents)
{
    if (aiBytes <= 0) return 0;
    UInt32 aibytesRead = static_cast<BSFile*>(apThis)->ReadF(apBuffer, aiBytes);
    if (apComponentSizes) DoByteSwap(apBuffer, aiBytes, apComponentSizes, aiNumComponents);
    return aibytesRead;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00430350 XB1.2.1 0x82147B10 PC1.2 0x004300B0 PC1.1 0x0042EB00 PC1.0 0x0042EBD0 XB1.0 ?.
UInt32 BSFile::WrSwap(NiBinaryStream* apThis, const void* apBuffer,
    UInt32 aiBytes, UInt32* apComponentSizes, UInt32 aiNumComponents)
{
    if (aiBytes <= 0) return 0;
    UInt8* ptmpArray = new UInt8[aiBytes];
    memcpy(ptmpArray, apBuffer, aiBytes);
    if (apComponentSizes) DoByteSwap(ptmpArray, aiBytes, apComponentSizes, aiNumComponents);
    UInt32 ibytesWritten = static_cast<BSFile*>(apThis)->WriteF(ptmpArray, aiBytes);
    delete[] ptmpArray;
    return ibytesWritten;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00430700 XB1.2.1 0x821474E0 PC1.2 0x00430460 PC1.1 0x0042F1C0 PC1.0 0x0042F290 XB1.0 ?.
UInt32 BSFile::Read(BSStringT<char>& arString, UInt32 aiMaxLength)
{
    char ptempBuf[0x104];
    if (!m_pFile)
        Open(false, false);
    UInt32 ibytesRead = 0;
    UInt32 ibuffer = 0;
    UInt32 itotal = 0;
    char ch;
    do
    {
        UInt32 size = 1;
        UInt32 iread = BinaryRead(&ch, 1, &size, 1);
        itotal += iread;
        if (iread != 1)
            ch = 0;
        if (itotal > aiMaxLength)
            ch = 0;
        ptempBuf[ibytesRead++] = ch;
        if (ibytesRead == 0x103 || !ch)
        {
            ptempBuf[ibytesRead] = 0;
            if (ibuffer)
                arString.operator+=(ptempBuf);
            else
                arString.Set(ptempBuf, 0);
            ibuffer += ibytesRead;
            if (!ch)
                break;
            ibytesRead = 0;
        }
    } while (ch);
    return itotal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00430AB0 XB1.2.1 0x821473A8 PC1.2 0x004307F0 PC1.1 0x0042F2A0 PC1.0 0x0042F370 XB1.0 ?.
UInt32 BSFile::Read(BSStringT<wchar_t>& arString, UInt32 aiMaxLength)
{
    wchar_t buffer[0x104];
    if (!m_pFile)
        Open(false, false);
    UInt32 used = 0;
    UInt32 ibuffer = 0;
    UInt32 itotal = 0;
    wchar_t ch;
    do
    {
        UInt32 size = 1;
        UInt32 iread = BinaryRead(&ch, 2, &size, 1);
        itotal += iread;
        if (iread != 2)
            ch = 0;
        if (itotal > aiMaxLength)
            ch = 0;
        buffer[used++] = ch;
        if (used == 0x104 || !ch)
        {
            if (ibuffer)
                *(&arString) += buffer;
            else
                (&arString)->Set(buffer, 0);
            ibuffer += used;
            if (!ch)
                break;
            used = 0;
        }
    } while (ch);
    return itotal >> 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004308E0 XB1.2.1 0x82147FE8 PC1.2 0x00430640 PC1.1 0x0042EE70 PC1.0 0x0042EF40 XB1.0 ?.
UInt32 BSFile::GetLine(char* pBuffer, UInt32 uiMaxBytes, UInt16 cMark)
{
    UInt32 i = 1;
    UInt32 uiBytesRead = 0;
    UInt32 used = 0;
    if (uiMaxBytes > i)
    {
        do
        {
            char c;
            UInt32 uiSize = 1;
            UInt32 uiRead = BinaryRead(&c, 1, &uiSize, 1);
            uiBytesRead += uiRead;
            if (uiRead != 1 || static_cast<SInt32>(c) == cMark)
                break;
            pBuffer[i - 1] = c;
            ++i;
            ++used;
        } while (i < uiMaxBytes);
    }
    pBuffer[used] = 0;
    return uiBytesRead;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00430880 XB1.2.1 0x82147C50 PC1.2 0x004305E0 PC1.1 0x0042EE10 PC1.0 0x0042EEE0 XB1.0 ?.
UInt32 BSFile::Write(const BSStringT<char>& arString)
{
    UInt32 length = arString.m_dataLen == 0xFFFF ?
        static_cast<UInt32>(strlen(arString.m_data)) : arString.m_dataLen;
    UInt32 size = 1;
    UInt32 ibytesWritten = BinaryWrite(arString.m_data, length + 1, &size, 1);
    iTrueFilePos += ibytesWritten;
    return ibytesWritten;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00430820 XB1.2.1 0x82147BC8 PC1.2 0x00430580 PC1.1 0x0042EDB0 PC1.0 0x0042EE80 XB1.0 ?.
UInt32 BSFile::Write(const BSStringT<wchar_t>& arString)
{
    const BSStringT<wchar_t>* value = &arString;
    UInt32 length = value->m_dataLen == 0xFFFF ?
        static_cast<UInt32>(wcslen(value->m_data)) : value->m_dataLen;
    UInt32 size = 1;
    UInt32 ibytesWritten = BinaryWrite(value->m_data, (length + 1) * 2, &size, 1);
    iTrueFilePos += ibytesWritten;
    return ibytesWritten >> 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00430BA0 XB1.2.1 0x82147E10 PC1.2 0x004308E0 PC1.1 0x0042F380 PC1.0 0x0042F450 XB1.0 ?.
void BSFile::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    apStrings->Add(NiGetViewerString("BSFile"));
    apStrings->Add(NiGetViewerString("Name", pFileName));
    bool good = m_bGood;
    apStrings->Add(NiGetViewerString("Good", good));
    apStrings->Add(NiGetViewerString("Position",
        Tell()));
    apStrings->Add(NiGetViewerString("Size", GetSize()));
    apStrings->Add(NiGetViewerString("BufferSize", m_uiBufferAllocSize));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004303F0 XB1.2.1 0x82148248 PC1.2 0x00430150 PC1.1 0x0042EBD0 PC1.0 0x0042ECA0 XB1.0 ?.
bool BSFile::ChangeBufferSize(UInt32 aiNewSize)
{
    bool bret = true;
    if (aiNewSize == m_uiBufferAllocSize)
        return true;

    NiFile::Seek(0, NiFile::ms_iSeekSet);
    Flush();
    delete[] m_pBuffer;
    m_uiBufferAllocSize = aiNewSize;
    m_pBuffer = static_cast<char*>(g_formHeap.AllocateNoRetry(aiNewSize));
    if (!m_pBuffer)
    {
        m_uiBufferAllocSize = uiTESStandardBufferSize;
        m_pBuffer = static_cast<char*>(operator new(m_uiBufferAllocSize));
        bret = false;
    }
    SetTrueFilePos(0);
    iCurrentFilePos = 0;
    return bret;
}

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSFile::operator bool() const { return m_bGood; }

// FUNCTION PC1.2.1 0x00430A90 XB1.2.1 0x8218CC28 PC1.2 0x0045A610 PC1.1 0x0042F1A0 PC1.0 0x0042F270 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004301A0 XB1.2.1 ? PC1.2 0x0042FF00 PC1.1 0x0042E760 PC1.0 0x0042E830 XB1.0 ?.
_SYSTEMTIME BSFile::GetLastSaveTime()
{
    _SYSTEMTIME AdjustedFileTime;
#ifdef XENON
    if (m_eFileMethod == FILE_USE_HANDLE ? m_hFile == INVALID_HANDLE_VALUE : !m_pFile)
#else
    if (!m_pFile)
#endif
    {
        memset(&AdjustedFileTime, 0, sizeof(AdjustedFileTime));
        return AdjustedFileTime;
    }
    _FILETIME BaseFileTime;
#ifdef XENON // the Xbox has no directory lookup here; the file time is never filled in
    _FILETIME LocalFileTime;
    FileTimeToLocalFileTime(&BaseFileTime, &LocalFileTime);
    FileTimeToSystemTime(&LocalFileTime, &AdjustedFileTime);
    return AdjustedFileTime;
#else
    _WIN32_FIND_DATAA Data;
#ifdef VIBLIVION
    HANDLE hFile = port::FindFirstFileModA(pFileName, &Data);
#else
    HANDLE hFile = FindFirstFileA(pFileName, &Data);
#endif
    if (hFile != INVALID_HANDLE_VALUE)
        BaseFileTime = Data.ftLastWriteTime;
#ifdef VIBLIVION
    port::FindCloseMod(hFile);
#else
    FindClose(hFile);
#endif
    _SYSTEMTIME SystemTime;
    FileTimeToSystemTime(&BaseFileTime, &SystemTime);
    SystemTimeToTzSpecificLocalTime(0, &SystemTime, &AdjustedFileTime);
    return AdjustedFileTime;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFile::SetTrueFilePos(UInt32 auiPos)
{
    iTrueFilePos = auiPos;
}
