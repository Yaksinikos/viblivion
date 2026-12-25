// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiFile_Win32.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#ifdef VIBLIVION
#include "Port/Platform.h"
#endif

// GLOBAL PC1.2.1 0x00A853D0 XB1.2.1 0x82049A98 PC1.2 0x00A95440 PC1.1 0x00A4C2CC PC1.0 0x00A3B72C XB1.0 ?. Name src: OR PDB
const SInt32 NiFile::ms_iSeekSet = 0;

// GLOBAL PC1.2.1 0x00A853D4 XB1.2.1 0x82049A9C PC1.2 0x00A95444 PC1.1 0x00A4C2D0 PC1.0 0x00A3B730 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const SInt32 NiFile::ms_iSeekCur = 1;

// GLOBAL PC1.2.1 0x00A853D8 XB1.2.1 0x82049AA0 PC1.2 0x00A95448 PC1.1 0x00A4C2D4 PC1.0 0x00A3B734 XB1.0 ?. Name src: OR PDB
const SInt32 NiFile::ms_iSeekEnd = 2;

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00747C70 XB1.2.1 0x828BCAF0 PC1.2 0x008C4A60 PC1.1 0x00709F20 PC1.0 0x0070A100 XB1.0 ?.
NiFile::NiFile(const char* pcName, OpenMode eMode, UInt32 uiBufferSize) throw()
{
    assert(eMode == READ_ONLY || eMode == WRITE_ONLY ||
        eMode == APPEND_ONLY);

    SetEndianSwap(false);

    m_eMode = eMode;
    const char *pcMode;

    if (m_eMode == READ_ONLY)
    {
        pcMode = "rb";
    }
    else
    {
        pcMode = (m_eMode == WRITE_ONLY) ? "wb" : "ab";
    }

#if _MSC_VER >= 1400
#ifdef VIBLIVION
    // Reads go through the mod folders; fopen_s is the one CRT call the Windows build cannot see through.
    if (pcMode[0] == 'r')
        m_bGood = ((m_pFile = port::OpenReadFile(pcName, pcMode)) != NULL);
    else
#endif
        m_bGood = (fopen_s(&m_pFile, pcName, pcMode) == 0 && m_pFile != NULL);
#else //#if _MSC_VER >= 1400
    m_pFile = fopen(pcName, pcMode);
    m_bGood = (m_pFile != NULL);
#endif //#if _MSC_VER >= 1400

    m_uiBufferAllocSize = uiBufferSize;
    m_uiPos = m_uiBufferReadSize = 0;

    if (m_bGood && uiBufferSize > 0)
        m_pBuffer = new char[uiBufferSize];
    else
        m_pBuffer = 0;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00747DE0 XB1.2.1 0x8263E150 PC1.2 0x008C4BD0 PC1.1 0x0070A080 PC1.0 0x0070A260 XB1.0 ?.
NiFile::~NiFile()
{
    if (m_bGood && m_pFile)
    {
        Flush();
        fclose(m_pFile);
    }

    NiFree(m_pBuffer);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00747E20 XB1.2.1 0x8263E248 PC1.2 0x008C4C10 PC1.1 0x0070A0C0 PC1.0 0x0070A2A0 XB1.0 ?.
void NiFile::Seek(SInt32 iOffset, SInt32 iWhence)
{
    assert(iWhence == ms_iSeekSet || iWhence == ms_iSeekCur || 
        iWhence == ms_iSeekEnd);
    assert(m_eMode != APPEND_ONLY);

    if (m_bGood)
    {
        if (iWhence == SEEK_CUR)
        {
            // If we can accomplish the Seek by adjusting m_uiPos, do so.

            int iNewPos = (int) m_uiPos + iOffset;
            if (iNewPos >= 0 && iNewPos < (int) m_uiBufferReadSize)
            {
                m_uiPos = iNewPos;
                return;
            }
            iOffset += m_uiPos - m_uiBufferReadSize;
        }

        Flush();
        m_bGood = fseek(m_pFile, iOffset, iWhence) == 0;
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00747E80 XB1.2.1 ? PC1.2 0x008C4C70 PC1.1 0x0070A120 PC1.0 0x0070A300 XB1.0 ?.
UInt32 NiFile::FileRead(void* pBuffer, UInt32 uiBytes)
{
    assert(m_eMode == READ_ONLY);

    if (m_bGood)
    {
        unsigned int uiAvailBufferBytes, uiRead;

        uiRead = 0;
        uiAvailBufferBytes = m_uiBufferReadSize - m_uiPos;
        if (uiBytes > uiAvailBufferBytes)
        {
            if (uiAvailBufferBytes > 0)
            {
                NiMemcpy(pBuffer, &m_pBuffer[m_uiPos], uiAvailBufferBytes);
                pBuffer = &(((char *) pBuffer)[uiAvailBufferBytes]);
                uiBytes -= uiAvailBufferBytes;
                uiRead = uiAvailBufferBytes;
            }
            Flush();

            if (uiBytes > m_uiBufferAllocSize)
            {
                return uiRead + DiskRead(pBuffer, uiBytes);
            }
            else
            {
                m_uiBufferReadSize = DiskRead(m_pBuffer, m_uiBufferAllocSize);
                if (m_uiBufferReadSize < uiBytes)
                {
                    uiBytes = m_uiBufferReadSize;
                }
            }
        }

        NiMemcpy(pBuffer, &m_pBuffer[m_uiPos], uiBytes);
        m_uiPos += uiBytes;
        return uiRead + uiBytes;
    }
    else
    {
        return 0;
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00747F40 XB1.2.1 0x8263E770 PC1.2 0x008C4D30 PC1.1 0x0070A200 PC1.0 0x0070A3E0 XB1.0 ?.
UInt32 NiFile::FileWrite(const void* pBuffer, UInt32 uiBytes)
{
    assert(m_eMode != READ_ONLY);
    assert(uiBytes != 0);

    if (m_bGood)
    {
        unsigned int uiAvailBufferBytes, uiWrite;

        uiWrite = 0;
        uiAvailBufferBytes = m_uiBufferAllocSize - m_uiPos;
        if (uiBytes > uiAvailBufferBytes)
        {
            if (uiAvailBufferBytes > 0)
            {
                NiMemcpy(&m_pBuffer[m_uiPos], pBuffer, uiAvailBufferBytes);
                pBuffer = &(((char *) pBuffer)[uiAvailBufferBytes]);
                uiBytes -= uiAvailBufferBytes;
                uiWrite = uiAvailBufferBytes;
                m_uiPos = m_uiBufferAllocSize;
            }

            if (!Flush())
                return 0;

            if (uiBytes >= m_uiBufferAllocSize)
            {
                return uiWrite + DiskWrite(pBuffer, uiBytes);
            }
        }

        NiMemcpy(&m_pBuffer[m_uiPos], pBuffer, uiBytes);
        m_uiPos += uiBytes;
        return uiWrite + uiBytes;
    }
    else
    {
        return 0;
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00747D10 XB1.2.1 0x8263DB58 PC1.2 0x008C4B00 PC1.1 0x00709FB0 PC1.0 0x0070A190 XB1.0 ?.
UInt32 NiFile::DiskRead(void* pBuffer, UInt32 uiBytes)
{
    return fread(pBuffer, 1, uiBytes, m_pFile);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00747D30 XB1.2.1 0x8263DE10 PC1.2 0x008C4B20 PC1.1 0x00709FD0 PC1.0 0x0070A1B0 XB1.0 ?.
bool NiFile::Flush() throw()
{
    assert(m_bGood);

    if (m_eMode == READ_ONLY)
    {
        m_uiBufferReadSize = 0;
    }
    else
    {
        if (m_uiPos > 0)
        {
            if (DiskWrite(m_pBuffer, m_uiPos) != m_uiPos)
            {
                m_bGood = false;
                return false;
            }
        }
    }

    m_uiPos = 0;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00747D80 XB1.2.1 0x8263DC00 PC1.2 0x008C4B70 PC1.1 0x0070A020 PC1.0 0x0070A200 XB1.0 ?.
UInt32 NiFile::GetFileSize() const
{
    int iCurrent = ftell(m_pFile);
    if (iCurrent < 0)
        return 0;
    fseek(m_pFile, 0, SEEK_END);
    int iSize = ftell(m_pFile);
    fseek(m_pFile, iCurrent, SEEK_SET);
    if (iSize < 0)
        return 0;
    return (unsigned int)iSize;
}
