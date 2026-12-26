// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/Archive.cpp).
// Both diagnostic pushes reference the same pooled string.
#ifdef VIBLIVION
#include "Port/FindOverlay.h"
#include "Port/Platform.h"
#include "Port/PortLog.h"     // OpenMasterArchives reports which archive owns a master type slot
#endif
#include "BSShared/BSArchive.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <io.h>
#include <mbstring.h>
#include "Oblivion/Interface/Tile.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "TESShared/FileIO/Archive.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTexture.h"
#include "Types.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/XRegSetting.h"
#include <ctype.h>
#include <intrin.h>
#include "TESShared/FileIO/BSFileLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B04360 XB1.2.1 ? PC1.2 0x00B04360 PC1.1 0x00AC5F70 PC1.0 0x00AB0978 XB1.0 ?. Name src: OR PDB
UInt32 ArchiveManager::iArchiveFileBufferSize = 0x200000;

// GLOBAL PC1.2.1 0x00B04368 XB1.2.1 ? PC1.2 0x00B04368 PC1.1 0x00AC5F78 PC1.0 0x00AB0980 XB1.0 ?. Name src: OR PDB
ArchiveTypeExtension ArchiveManager::ArchiveTypeExtensionsMap[24] = {
    { "kf", ARCHIVE_TYPE_MESHES },
    { "nif", ARCHIVE_TYPE_MESHES },
    { "egm", ARCHIVE_TYPE_MESHES },
    { "egt", ARCHIVE_TYPE_MESHES },
    { "tri", ARCHIVE_TYPE_MESHES },
    { "cmp", ARCHIVE_TYPE_MESHES },
    { "lod", ARCHIVE_TYPE_MESHES },
    { "dds", ARCHIVE_TYPE_TEXTURES },
    { "tga", ARCHIVE_TYPE_TEXTURES },
    { "bmp", ARCHIVE_TYPE_TEXTURES },
    { "wav", ARCHIVE_TYPE_SOUNDS },
    { "mp3", ARCHIVE_TYPE_VOICES },
    { "lip", ARCHIVE_TYPE_VOICES },
    { "xml", ARCHIVE_TYPE_MENUS },
    { "spt", ARCHIVE_TYPE_TREES },
    { "fnt", ARCHIVE_TYPE_FONTS },
    { "tex", ARCHIVE_TYPE_FONTS },
    { "vso", ARCHIVE_TYPE_SHADERS },
    { "pso", ARCHIVE_TYPE_SHADERS },
    { "vsh", ARCHIVE_TYPE_SHADERS },
    { "psh", ARCHIVE_TYPE_SHADERS },
    { "lsl", ARCHIVE_TYPE_SHADERS },
    { "h", ARCHIVE_TYPE_SHADERS }
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline ARCHIVE_TYPE ArchiveManager::GetArchiveTypeFromFileName(const char* apFileName)
{
    return GetArchiveTypeFromFileExtension((char*)apFileName + strlen(apFileName) - 3);
}

// Inlined into every caller; the remaster compares against the data root instead.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82142FF8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* ArchiveManager::TrimFileName(const char* apFileName)
{
#ifdef XENON
    // the Xbox also strips the game drive prefix
    if (strncmp(apFileName, "D:\\", 3) == 0 || strncmp(apFileName, "d:\\", 3) == 0)
        apFileName += 3;
#endif
    if (*apFileName == '\\')
        ++apFileName;
    if (strncmp(apFileName, "Data\\", 5) == 0 ||
        strncmp(apFileName, "data\\", 5) == 0)
    {
        apFileName += 5;
    }
    return apFileName;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 ArchiveFile::ReadFromBuffer(void* apReadBuffer, UInt32 aiByteCount)
{
    UInt32 read = ReadBuffered(apReadBuffer, aiByteCount);
    iTrueFilePos += read;
    return read;
}


// Declarations of code that stayed in its original file.

extern SettingT<INISettingCollection> sLocalMasterPath;
extern void (Error)(const char* format, ...);
extern void (SendInitFlowMessage)(const char* format, ...);

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042BA90 XB1.2.1 0x82142F28 PC1.2 0x0042B8A0 PC1.1 0x0042A4B0 PC1.0 0x0042A600 XB1.0 ?.
ARCHIVE_TYPE ArchiveManager::GetArchiveTypeFromFileExtension(char* apExtension)
{
    UInt32 lower = 0;
    UInt32 upper = 24;
    if (*apExtension == '.')
        ++apExtension;
    else if (apExtension[1] == '.')
        apExtension += 2;

    SInt32 comparison;
    UInt32 index;
    UInt32 half;
    do
    {
        half = (upper - lower) >> 1;
        index = lower + half;
        comparison = _stricmp(apExtension, ArchiveManager::ArchiveTypeExtensionsMap[index].Extension);
        if (comparison > 0)
            lower = index;
        else if (comparison < 0)
            upper = index;
        else
            break;
    } while (half);
    if (!comparison)
        return ArchiveManager::ArchiveTypeExtensionsMap[index].eArchiveType;
    return ARCHIVE_TYPE_MISC;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042BE70 XB1.2.1 0x82141B98 PC1.2 0x0042BC10 PC1.1 0x0042B0E0 PC1.0 0x0042B150 XB1.0 ?.
void ArchiveManager::CloseAll()
{
    if (pArchiveList)
    {
        BSSimpleList<Archive*>* node = pArchiveList;
        while (node)
        {
            Archive* archive = node->m_item;
            if (archive)
                delete archive;
            node = node->m_pkNext;
        }
        pArchiveList->RemoveAll();
        delete pArchiveList;
        pArchiveList = 0;
    }

    if (ArchiveManager::pInvalidateFileNameHashes)
    {
        for (UInt32 index = 0;
            index < ArchiveManager::pInvalidateFileNameHashes->m_usSize; ++index)
        {
            delete ArchiveManager::pInvalidateFileNameHashes->m_pBase[index];
        }
        delete ArchiveManager::pInvalidateFileNameHashes;
    }

    if (ArchiveManager::pInvalidateDirectoryHashes)
    {
        for (UInt32 index = 0;
            index < ArchiveManager::pInvalidateDirectoryHashes->m_usSize; ++index)
        {
            delete ArchiveManager::pInvalidateDirectoryHashes->m_pBase[index];
        }
        delete ArchiveManager::pInvalidateDirectoryHashes;
    }

    for (UInt32 index = 0; index < 9; ++index)
    {
        ArchiveManager::pMasterArchives[0][index] = 0;
        ArchiveManager::pMasterArchives[1][index] = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042CAE0 XB1.2.1 0x82143A40 PC1.2 0x0042C880 PC1.1 0x0042B370 PC1.0 0x0042B3E0 XB1.0 ?.
char* Archive::GetDirectoryString(UInt32 aiDirectoryIndex)
{
    if (GetHasDirectoryStrings())
        return static_cast<char*>(pDirectoryStringArray) +
            pDirectoryStringOffsets[aiDirectoryIndex];
    if (QDirStrings())
    {
        Seek(0x10 * Directories() + 0x24, NiFile::ms_iSeekSet);
        UInt8 clength;
        for (UInt32 index = 0; index < aiDirectoryIndex; ++index)
        {
            NiBinaryStreamLoad(this, &clength, 1);
            Seek(clength + pDirectories[index].Files() * 0x10, NiFile::ms_iSeekCur);
        }
        NiBinaryStreamLoad(this, &clength, 1);
        if (this->pDirectoryStringArray)
        {
            delete pDirectoryStringArray;
            pDirectoryStringArray = 0;
        }
        pDirectoryStringArray = (char*)FormHeap_Allocate(clength);
        NiBinaryStreamLoad(this, pDirectoryStringArray, clength);
        return static_cast<char*>(pDirectoryStringArray);
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042E070 XB1.2.1 0x821442A8 PC1.2 0x0042DDD0 PC1.1 0x0042D5E0 PC1.0 0x0042D690 XB1.0 ?.
ArchiveFile* Archive::GetFile(UInt32 aiDirectoryIndex, UInt32 aiFileIndex,
    UInt32 aiBufferSize, const char* apFileName)
{
    IncrementOpenFileCount();
    ArchiveFile* pfile = 0;
    BSFileEntry* pfileEntry =
        pDirectories[aiDirectoryIndex].GetAt(aiFileIndex);
    if (pfileEntry && CheckValidFile(pfileEntry, false))
    {
        UInt32 ioffset = pfileEntry->Offset();
        if (QCompressed() == pfileEntry->GetCompressionFlag())
        {
            pfile = new ArchiveFile(apFileName, this, ioffset,
                pfileEntry->Size(), aiBufferSize);
        }
        else
        {
            pfile = new CompressedArchiveFile(apFileName, this,
                ioffset, pfileEntry->Size(), aiBufferSize);
        }
    }
    DecrementOpenFileCount();
    return pfile;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042E1A0 XB1.2.1 0x82144410 PC1.2 0x0042DF00 PC1.1 0x0042D710 PC1.0 0x0042D7C0 XB1.0 ?.
ArchiveFile* Archive::GetFileByFileEntry(BSFileEntry* apFileEntry, UInt32 aiBufferSize,
    const char* apFileName)
{
    IncrementOpenFileCount();
    ArchiveFile* result = 0;
    if (apFileEntry &&
        !(((UInt8)(apFileEntry->iOffset >> 31) ^ (UInt8)(cArchiveFlags >> 3)) & 1) &&
        (apFileEntry->Offset()))
    {
        if (!(((UInt8)(oFlags.iFlag >> 2) ^
            (UInt8)(apFileEntry->iSize >> 30)) & 1))
        {
            result = new ArchiveFile(apFileName, this, apFileEntry->Offset(),
                apFileEntry->Size(), aiBufferSize);
        }
        else
        {
            result = new CompressedArchiveFile(apFileName, this,
                apFileEntry->Offset(), apFileEntry->Size(),
                aiBufferSize);
        }
    }
    DecrementOpenFileCount();
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042C1D0 XB1.2.1 0x82144CB8 PC1.2 0x0042BF70 PC1.1 0x0042A690 PC1.0 0x0042A7E0 XB1.0 ?.
bool Archive::CheckInvalidateFile(BSFileEntry* apFile, const char* apFileName)
{
#ifdef VIBLIVION
    // Mod folders override the archives whatever bInvalidateOlderFiles says, so the check has to run when the game
    // has layers even if loose file time stamps are switched off. Without layers the retail rule stands.
    if ((ArchiveManager::bInvalidateOlderFiles.uValue.b || port::HasModLayers()) && !apFile->GetCheckedFileFlag())
#else
    if (ArchiveManager::bInvalidateOlderFiles.uValue.b && !apFile->GetCheckedFileFlag())
#endif
    {
        if (apFileName)
        {
            char pfilename[260];
            strcpy(pfilename, XENON_DATA_ROOT "Data\\");
            strcat(pfilename, apFileName);

            struct _stat stats;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            time_t archiveTime = ArchiveFileTime;
#ifdef VIBLIVION
            if (port::StatReadFile(pfilename, &stats) != -1 && stats.st_mtime > archiveTime)
#else
            if (_stat(pfilename, &stats) != -1 && stats.st_mtime > archiveTime)
#endif
#else
            LARGE_INTEGER archiveTime;
            archiveTime.QuadPart = ArchiveFileTime;
#ifdef VIBLIVION
            // A file in a mod folder replaces the archive entry whatever its time stamp is (including mod-only
            // files not present in Data). IsModLayerFile is cached; avoid stat when no loose/mod candidate exists.
            const bool bLayered = port::IsModLayerFile(pfilename);
            const bool bLoose = LooseFileExists(pfilename);
            if (bLayered || (bLoose && port::StatReadFile(pfilename, &stats) != -1 && stats.st_mtime > archiveTime.QuadPart))
#else
            if (_stat(pfilename, &stats) != -1 &&
                stats.st_mtime > archiveTime.QuadPart)
#endif
#endif
            {
                apFile->iOffset &= 0x80000000;
                return true;
            }
#ifdef VIBLIVION
            // A lookup by hash alone (apFileName = 0, from the plugin loads) checks nothing, so it must not mark
            // the entry checked: the later lookup that knows the name is the one that can lose a mod folder file.
            apFile->SetCheckedFileFlag(true);
        }
#else
        }
        apFile->SetCheckedFileFlag(true);
#endif
    }
    return false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042D540 XB1.2.1 0x82145148 PC1.2 0x0042D2E0 PC1.1 0x0042BDA0 PC1.0 0x0042BE10 XB1.0 ?.
ArchiveFile::ArchiveFile(const char* apFileName, Archive* apArchive,
    UInt32 aiOffset, UInt32 aiSize, UInt32 aiBufferSize)
{
    if (apFileName)
        strcpy(pFileName, apFileName);
    pArchive = apArchive;
    m_pBuffer = 0;
    apArchive->IncrementOpenFileCount();
    iArchiveOffset = aiOffset;
    iFileSize = aiSize;
    SetEndianSwap(false);

    if (aiSize > ArchiveManager::GetArchiveFileBufferSize() && aiBufferSize != 0xFFFFFFFF)
        aiSize = ArchiveManager::GetArchiveFileBufferSize();
    m_uiBufferAllocSize = aiSize;
    if (!m_pBuffer)
    {
        m_pFile = this->pArchive->m_pFile;
        m_uiPos = 0;
        m_uiBufferReadSize = 0;
        m_pBuffer = 0;
        if (aiSize > 0)
            m_pBuffer = static_cast<char*>(FormHeap_Allocate(aiSize));
        m_bGood = true;
    }
    if (aiBufferSize == 0xFFFFFFFF)
        m_uiBufferReadSize = ReadFromArchive(m_pBuffer, m_uiBufferAllocSize, 0);
}

// FUNCTION PC1.2.1 0x0042D650 XB1.2.1 0x82145340 PC1.2 0x0042D3F0 PC1.1 0x0042C720 PC1.0 0x0042C790 XB1.0 ?.
ArchiveFile::~ArchiveFile()
{
    pArchive->DecrementOpenFileCount();
    if (m_pBuffer)
        delete m_pBuffer;
    m_pBuffer = 0;
    m_pFile = 0;
    m_bGood = false;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C310 XB1.2.1 0x821453B0 PC1.2 0x0042C0B0 PC1.1 0x0042A7D0 PC1.0 0x0042A920 XB1.0 ?.
bool ArchiveFile::Open(bool abWaitForOpen, bool abTextMode)
{
    if (m_pBuffer)
        return true;
    m_pFile = pArchive->m_pFile;
    m_uiPos = 0;
    m_uiBufferReadSize = 0;
    m_pBuffer = 0;
    if (m_uiBufferAllocSize > 0)
        m_pBuffer = static_cast<char*>(FormHeap_Allocate(m_uiBufferAllocSize));
    m_bGood = true;
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C360 XB1.2.1 ? PC1.2 0x0042C100 PC1.1 0x0042A820 PC1.0 0x0042A970 XB1.0 ?.
void ArchiveFile::Seek(SInt32 aiByteCount, SInt32 aiSeekFlags)
{
    UInt32 ioldFilePos = iTrueFilePos;
    switch (aiSeekFlags)
    {
    case 1:
        this->iTrueFilePos = ioldFilePos + aiByteCount;
        if (iTrueFilePos > iFileSize)
            iTrueFilePos = this->iFileSize;
        break;
    case 2:
    {
        UInt32 distance = aiByteCount < 0 ? -aiByteCount : aiByteCount;
        if (distance > iFileSize)
            distance = iFileSize;
        iTrueFilePos = iFileSize - distance;
        break;
    }
    default:
    {
        UInt32 position = static_cast<UInt32>(aiByteCount);
        if (position > iFileSize)
            position = iFileSize;
        iTrueFilePos = position;
        break;
    }
    }

    m_uiPos += iTrueFilePos - ioldFilePos;
    if (m_uiPos > m_uiBufferReadSize)
        Flush();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C540 XB1.2.1 0x82145780 PC1.2 0x0042C2E0 PC1.1 0x0042AA30 PC1.0 0x0042AB70 XB1.0 ?.
UInt32 ArchiveFile::ReadF(void* apReadBuffer, UInt32 aiByteCount)
{
    return ReadFromBuffer(apReadBuffer, aiByteCount);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042D6D0 XB1.2.1 0x82145A68 PC1.2 0x0042D470 PC1.1 0x0042C790 PC1.0 0x0042C800 XB1.0 ?.
CompressedArchiveFile::CompressedArchiveFile(const char* apFileName,
    Archive* apArchive, UInt32 aiOffset, UInt32 aiSize,
    UInt32 aiBufferSize)
    : ArchiveFile(apFileName, apArchive, aiOffset, aiSize, aiBufferSize)
{
    ArchiveFile::ReadFromBuffer(&iUncompressedFileSize, sizeof(iUncompressedFileSize));

    z_stream* pzstream = static_cast<z_stream*>(
        FormHeap_Allocate(sizeof(z_stream)));
    pZStream = pzstream;
    pzstream->zalloc = BSArchiveZlibAllocate;
    pzstream->zfree = BSArchiveZlibFree;
    pzstream->opaque = 0;
    pzstream->avail_in = 0;
    pzstream->next_in = 0;

    if (inflateInit(pzstream) != Z_OK)
    {
        inflateEnd(pzstream);
        Warning("Error initializing ZLib inflate stream for file %s.",
            apFileName ? apFileName : "<Unknown>");
        delete pzstream;
        this->pZStream = 0;
    }
    else
    {
        UInt32 compressedSize = this->iUncompressedFileSize;
        UInt32 size = ArchiveManager::GetArchiveFileBufferSize();
        if (compressedSize < size)
            size = compressedSize;
        iUncompressedBufferSize = size;
        pUncompressedBuffer = (char*)FormHeap_Allocate(size);
        iUncompressedBufferPos = 0;
        iUncompressedBufferReadSize = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C6A0 XB1.2.1 ? PC1.2 0x0042C440 PC1.1 0x0042AB90 PC1.0 0x0042ACE0 XB1.0 ?.
bool CompressedArchiveFile::Open(bool abWaitForOpen, bool abTextMode)
{
    if (!m_pBuffer)
    {
        m_pFile = pArchive->m_pFile;
        m_uiPos = 0;
        m_uiBufferReadSize = 0;
        m_pBuffer = 0;
        if (m_uiBufferAllocSize > 0)
            m_pBuffer = static_cast<char*>(FormHeap_Allocate(m_uiBufferAllocSize));
        m_bGood = true;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C8C0 XB1.2.1 ? PC1.2 0x0042C660 PC1.1 0x0042AE70 PC1.0 0x0042AFC0 XB1.0 ?.
UInt32 CompressedArchiveFile::Read(BSStringT<char>& arString, UInt32 aiMaxLength)
{
    Error("This function has not been written yet.");
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042BB30 XB1.2.1 ? PC1.2 0x0042B930 PC1.1 0x0042ABE0 PC1.0 0x0042AD30 XB1.0 ?.
void CompressedArchiveFile::Seek(SInt32 aiByteCount, SInt32 aiSeekFlags)
{
    ReadF(0, aiByteCount);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C6F0 XB1.2.1 0x82145C38 PC1.2 0x0042C490 PC1.1 0x0042AC10 PC1.0 0x0042AD60 XB1.0 ?.
UInt32 CompressedArchiveFile::ReadF(void* apReadBuffer, UInt32 aiByteCount)
{
    z_stream* pzstream = static_cast<z_stream*>(pZStream);
    UInt32 iavailBytes = iUncompressedBufferReadSize - iUncompressedBufferPos;
    UInt32 ibytesToRead = aiByteCount;
    UInt32 ibytesRead = 0;

    if (ibytesToRead > iavailBytes)
    {
        if (iavailBytes > 0)
        {
            if (apReadBuffer)
            {
                memcpy(apReadBuffer, pUncompressedBuffer +
                    this->iUncompressedBufferPos, iavailBytes);
                apReadBuffer = static_cast<UInt8*>(apReadBuffer) + iavailBytes;
            }
            ibytesToRead -= iavailBytes;
            ibytesRead = iavailBytes;
        }
        iUncompressedBufferPos = 0;
        this->iUncompressedBufferReadSize = 0;
        if (ibytesToRead > 0)
        {
            for (;;)
            {
                pzstream->avail_out = iUncompressedBufferSize;
                pzstream->next_out = (Bytef*)this->pUncompressedBuffer;
                if (pzstream->avail_out)
                {
                    for (;;)
                    {
                        UInt32 inputAvailable = m_uiBufferReadSize - m_uiPos;
                        pzstream->avail_in = inputAvailable;
                        pzstream->next_in = (Bytef*)m_pBuffer + m_uiPos;
                        if (inputAvailable)
                        {
                            SInt32 ret = inflate(pzstream, Z_SYNC_FLUSH);
                            if (ret == Z_STREAM_ERROR || ret == Z_NEED_DICT ||
                                ret == Z_DATA_ERROR || ret == Z_MEM_ERROR)
                            {
                                inflateEnd(pzstream);
                                Warning(
                                    "Error inflating ZLib stream for file %s.",
                                    pFileName ? pFileName : "<Unknown>");
                                ibytesToRead = 0;
                                break;
                            }
                            if (ret == Z_STREAM_END)
                                break;
                        }

                        m_uiPos += inputAvailable - pzstream->avail_in;
                        iTrueFilePos += inputAvailable - pzstream->avail_in;
                        if (!pzstream->avail_in)
                        {
                            Flush();
                            m_uiBufferReadSize = ReadFromArchive(m_pBuffer, m_uiBufferAllocSize, 0);
                        }
                        if (!pzstream->avail_out)
                            break;
                    }
                }

                iUncompressedBufferReadSize = this->iUncompressedBufferSize - pzstream->avail_out;
                if (!iUncompressedBufferReadSize)
                    return ibytesRead;
                if (ibytesToRead > iUncompressedBufferReadSize)
                {
                    ibytesToRead -= iUncompressedBufferReadSize;
                    ibytesRead += iUncompressedBufferReadSize;
                    if (apReadBuffer)
                    {
                        memcpy(apReadBuffer, pUncompressedBuffer, iUncompressedBufferReadSize);
                        apReadBuffer = static_cast<UInt8*>(apReadBuffer) + iUncompressedBufferReadSize;
                    }
                    if (ibytesToRead > 0)
                        continue;
                    return ibytesRead;
                }

                if (apReadBuffer)
                    memcpy(apReadBuffer, pUncompressedBuffer, ibytesToRead);
                iUncompressedBufferPos += ibytesToRead;
                return ibytesRead + ibytesToRead;
            }
        }
        return ibytesRead;
    }
    if (apReadBuffer)
        memcpy(apReadBuffer, pUncompressedBuffer +
            iUncompressedBufferPos, ibytesToRead);
    iUncompressedBufferPos += ibytesToRead;
    return ibytesToRead;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042D800 XB1.2.1 0x82145E58 PC1.2 0x004BAA20 PC1.1 0x0042C8B0 PC1.0 0x0042C960 XB1.0 ?.
unsigned int (NiTArray<unsigned int>::* g_pfnNiTArrayUIntAdd)(
    const unsigned int&) = &NiTArray<unsigned int>::Add;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042BA50 XB1.2.1 ? PC1.2 0x0042B860 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void ArchiveManager::SetStartupFinished()
{
    ArchiveManager::iArchiveFileBufferSize = 0x20000;
}

#ifdef VIBLIVION
// The master type slots in ARCHIVE_TYPE_INDEX order, for the start-up report.
static const char* sapszMasterTypes[ARCHIVE_TYPE_INDEX_COUNT] = {
    "meshes", "textures", "menus", "sounds", "voices", "shaders", "trees", "fonts", "misc" };

// True when apList already names apName as a comma-separated token (case-insensitive), so the same archive is not
// opened twice when two plugin wildcards overlap or when a name appears in both lists.
static bool ArchiveListHasName(const char* apList, const char* apName)
{
    if (!apList || !apName || !*apName)
        return false;
    size_t uiName = strlen(apName);
    const char* p = apList;
    while (*p)
    {
        while (*p == ' ' || *p == '\t' || *p == ',' || *p == '\n' || *p == '\r')
            ++p;
        if (!*p)
            break;
        const char* pStart = p;
        while (*p && *p != ',')
            ++p;
        const char* pEnd = p;
        while (pEnd > pStart && (pEnd[-1] == ' ' || pEnd[-1] == '\t' || pEnd[-1] == '\n' || pEnd[-1] == '\r'))
            --pEnd;
        if ((size_t)(pEnd - pStart) == uiName && _strnicmp(pStart, apName, uiName) == 0)
            return true;
    }
    return false;
}

// Hands an archive every master type slot it declares that nobody holds yet.
// A slot is the only archive ArchiveManager::GetFileEntryForFile looks at, and that is how the streaming paths find
// their data, so OpenMasterArchives gives the slots out in Archives.ini order rather than in the order the archives
// are searched in. Claiming a free slot is final, so a line per slot says who serves it for the rest of the session.
static void ClaimMasterTypes(Archive* apArchive, const char* apName)
{
    for (UInt32 type = 0; type < ARCHIVE_TYPE_INDEX_COUNT; ++type)
    {
        if (apArchive->CheckArchiveType((ARCHIVE_TYPE)(1 << type)) &&
            !ArchiveManager::GetMasterArchive((ARCHIVE_TYPE_INDEX)type, false))
        {
            ArchiveManager::SetMasterArchive(apArchive, (ARCHIVE_TYPE_INDEX)type, false);
            PortLog("archives: %s is the %s archive\n", apName, sapszMasterTypes[type]);
        }
    }
}

// The plugin names Loadorder.ini lists, from both sections: ESM first, then ESP, so that neither section hides the
// other. One list holds them all, and the count says whether the file names anything at all.
static UInt32 ReadLoadorderPlugins(char* apPlugins, UInt32 auiSize, const char* apOrderFile)
{
    UInt32 uiPlugins = 0;
    apPlugins[0] = 0;
    for (SInt32 iPass = 0; iPass < 2; iPass++)
    {
        char acSection[0x2000];
        if (!port::ReadUserList(iPass ? "ESP" : "ESM", 0, acSection, sizeof(acSection), apOrderFile))
            continue;
        for (char* p = acSection; *p; p += strlen(p) + 1)
        {
            UInt32 uiNameLen = (UInt32)strlen(p) + 1;
            if (uiPlugins + uiNameLen + 1 > auiSize)
                break;
            memcpy(apPlugins + uiPlugins, p, uiNameLen);
            uiPlugins += uiNameLen;
            apPlugins[uiPlugins] = 0;
        }
    }
    return uiPlugins;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042F610 XB1.2.1 0x821415B8 PC1.2 0x0042F370 PC1.1 0x0042DDE0 PC1.0 0x0042DE90 XB1.0 ?.
bool ArchiveManager::OpenMasterArchives()
{
    memset(ArchiveManager::pMasterArchives, 0, sizeof(ArchiveManager::pMasterArchives));
    bool ballMasterArchivesFound = true;
    if (!ArchiveManager::bUseArchives.uValue.b)
        return true;

    ArchiveManager::LoadInvalidationFile(ArchiveManager::sArchiveInvalidationFile.uValue.str);

    for (UInt32 i = 0; i < 23; ++i)
    {
        UInt32 icurrent = i;
        for (UInt32 j = i + 1; j < 24; ++j)
        {
            if (_stricmp(ArchiveManager::ArchiveTypeExtensionsMap[j].Extension,
                ArchiveManager::ArchiveTypeExtensionsMap[icurrent].Extension) < 0)
            {
                icurrent = j;
            }
        }
        if (i != icurrent)
        {
            ArchiveTypeExtension temp =
                ArchiveManager::ArchiveTypeExtensionsMap[i];
            ArchiveManager::ArchiveTypeExtensionsMap[i] =
                ArchiveManager::ArchiveTypeExtensionsMap[icurrent];
            ArchiveManager::ArchiveTypeExtensionsMap[icurrent] = temp;
        }
    }

    UInt32 startTime = GetTickCount();
#ifdef XENON // the Xbox build logs nothing, copies the list setting as is and reads no Plugins.txt archives
    char* pstring = static_cast<char*>(
        g_formHeap.AllocateMemory(strlen(ArchiveManager::sMasterArchiveList.uValue.str) + 1, 1));
    strcpy(pstring, ArchiveManager::sMasterArchiveList.uValue.str);
    char* pfilename = strtok(pstring, ",");
#else
    SendInitFlowMessage("Loading master archives");
#ifdef VIBLIVION
    // a list past 255 characters keeps retail's room for plugin archives after it
    // An Archives.ini beside Oblivion.ini replaces [Archive] sArchiveList. Its last line is the one whose files win, so
    // the names go in backwards: an archive lookup takes the first entry of the list it opens. The master type slots do
    // not follow the reversal, see ClaimMasterTypes. Never written here.
    char acArchivesFile[0x104];
    char acArchives[0x1000];
    UInt32 uiArchives = 0;
    UInt32 uiArchivesListed = 0;
    if (port::UserFilePath("Archives.ini", acArchivesFile, sizeof(acArchivesFile)))
    {
        uiArchives = port::ReadUserList("BSA", 0, acArchives, sizeof(acArchives), acArchivesFile);
        if (uiArchives >= sizeof(acArchives) - 1)
            PortLog("archives: \"%s\" is too large (>= %u bytes), the list may be truncated\n", acArchivesFile, (unsigned)sizeof(acArchives));
    }
    char acOrderFile[0x104];
    bool bOrderFile = port::UserFilePath("Loadorder.ini", acOrderFile, sizeof(acOrderFile));
    // The file stands in for Plugins.txt only when it names a plugin, which is what Main.cpp requires before it
    // loads anything. A Loadorder.ini that was created and never filled in therefore keeps Plugins.txt here as well:
    // the plugins and their archives have to come from the same page, or neither of them works.
    char acPlugins[0x4000];
    UInt32 uiPlugins = 0;
    if (bOrderFile)
        uiPlugins = ReadLoadorderPlugins(acPlugins, sizeof(acPlugins), acOrderFile);
    if (bOrderFile && !uiPlugins)
    {
        bOrderFile = false;
        PortLog("archives: Loadorder.ini names no plugin, so Plugins.txt is used\n");
    }
    // the file's own room stands in for the length of a list that is stored with separators between its entries
    UInt32 uiListSize = uiArchives ? (UInt32)sizeof(acArchives)
        : (UInt32)strlen(ArchiveManager::sMasterArchiveList.uValue.str);
    char* pstring = static_cast<char*>(g_formHeap.AllocateMemory(0x8000 + uiListSize + 2, 1));
#else
    char* pstring = static_cast<char*>(
        g_formHeap.AllocateMemory(0x8000, 1));
#endif
#ifdef VIBLIVION
    if (uiArchives)
    {
        const char* apNames[0x100];
        UInt32 uiCount = 0;
        for (char* p = acArchives; *p && uiCount < 0x100; p += strlen(p) + 1)
            apNames[uiCount++] = p;
        *pstring = 0;
        for (UInt32 i = uiCount; i-- > 0;)
        {
            if (strlen(pstring) + strlen(apNames[i]) + 3 > 0x8000)
                break;
            if (*pstring)
                strcat(pstring, ", ");
            strcat(pstring, apNames[i]);
            ++uiArchivesListed;
        }
    }
    else
        strcpy(pstring, ArchiveManager::sMasterArchiveList.uValue.str);
#else
    strcpy(pstring, ArchiveManager::sMasterArchiveList.uValue.str);
#endif

    char pPlugArchivePath[260];
    char pPlugName[260];
    char pPluginsTxtPath[260];
    sprintf(pPluginsTxtPath, "%sPlugins.txt", BSUtilities::pLocalAppDataPath);
#ifdef VIBLIVION
    // Loadorder.ini replaces Plugins.txt for plugin selection; use it as the plugin-BSA source too so a stale
    // Plugins.txt cannot block or mix in the wrong plugin archives.
    FILE* pPlugins = NULL;
    if (bOrderFile)
    {
        PortLog("archives: Loadorder.ini is the plugin order, skipping Plugins.txt for plugin BSAs\n");
    }
    else
        pPlugins = fopen(pPluginsTxtPath, "r");
#else
    FILE* pPlugins = fopen(pPluginsTxtPath, "r");
#endif
    if (pPlugins)
    {
        while (!feof(pPlugins))
        {
#ifdef VIBLIVION
            if (!fgets(pPlugName, sizeof(pPlugName), pPlugins))
                break;
#else
            fgets(pPlugName, sizeof(pPlugName), pPlugins);
#endif
            if (pPlugName[0] == '#' || !pPlugName[0] || pPlugName[0] == '\n')
                continue;
#ifdef VIBLIVION
            // Trim line endings and spaces; fgets leaves them and they break extension checks.
            UInt32 uiLen = (UInt32)strlen(pPlugName);
            while (uiLen > 0 && (pPlugName[uiLen - 1] == '\n' || pPlugName[uiLen - 1] == '\r' ||
                   pPlugName[uiLen - 1] == ' ' || pPlugName[uiLen - 1] == '\t'))
                pPlugName[--uiLen] = 0;
            if (!uiLen)
                continue;
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#ifdef VIBLIVION
            // 1.2 change: plugin archives were found by wildcard per .esp; before, each .esp or .esm line
            // named exactly one .bsa that was added when it existed. Keep retail's .esp-only rule so Oblivion.esm
            // does not reopen the vanilla Oblivion*.bsa set.
            char* pext = NULL;
            if (uiLen > 4 && _stricmp(pPlugName + uiLen - 4, ".esp") == 0)
                pext = pPlugName + uiLen - 4;
            if (!pext)
                continue;
            strcpy(pext, ".bsa");

            if (snprintf(pPlugArchivePath, sizeof(pPlugArchivePath), "Data\\%s", pPlugName) >= (int)sizeof(pPlugArchivePath))
                continue;
            if (port::AccessReadFile(pPlugArchivePath, 0) == -1)
                continue;
            if (ArchiveListHasName(pstring, pPlugName))
                continue;
            {
                UInt32 uiCur = (UInt32)strlen(pstring);
                UInt32 uiAdd = (UInt32)strlen(pPlugName);
                if (uiCur + uiAdd + 3 < 0x8000)
                {
                    if (uiCur > 0)
                    {
                        strcat(pstring, ", ");
                        uiCur += 2;
                    }
                    strcat(pstring, pPlugName);
                }
            }
#else
            // 1.2 change: plugin archives were found by wildcard per .esp; before, each .esp or .esm line
            // named exactly one .bsa that was added when it existed.
            char* pext = strstr(pPlugName, ".esp");
            if (!pext)
                pext = strstr(pPlugName, ".esm");
            if (!pext)
                continue;
            strcpy(pext, ".bsa");

            strcpy(pPlugArchivePath, "Data\\");
            strcat(pPlugArchivePath, pPlugName);
#ifdef VIBLIVION
            if (port::AccessReadFile(pPlugArchivePath, 0) == -1)
#else
            if (_access(pPlugArchivePath, 0) == -1)
#endif
                continue;
            if (pstring[strlen(pstring) - 2] == '\n')
                pstring[strlen(pstring) - 2] = 0;
            strcat(pstring, ", ");
            strcat(pstring, pPlugName);
#endif
#else
#ifdef VIBLIVION
            // Retail scans plugin BSAs for .esp lines only; matching .esm here reopens vanilla Oblivion*.bsa.
            char* pext = NULL;
            if (uiLen > 4 && _stricmp(pPlugName + uiLen - 4, ".esp") == 0)
                pext = pPlugName + uiLen - 4;
            if (!pext)
                continue;
            // Retail overwrote the extension with the wildcard in place, which writes one byte past a name that
            // fills the buffer. The pattern is built from the name without its extension instead, so the name the
            // plugin is listed under is never grown.
            if (snprintf(pPlugArchivePath, sizeof(pPlugArchivePath), "Data\\%.*s*.bsa", (int)(uiLen - 4), pPlugName) >= (int)sizeof(pPlugArchivePath))
                continue;
            struct _finddata64i32_t findData;
            intptr_t hFile = port::FindFirstFileModI64(pPlugArchivePath, &findData);
            if (hFile == -1)
                continue;
            do
            {
                if (ArchiveListHasName(pstring, findData.name))
                    continue;
                UInt32 uiCur = (UInt32)strlen(pstring);
                UInt32 uiAdd = (UInt32)strlen(findData.name);
                if (uiCur + uiAdd + 3 >= 0x8000)
                    break;
                if (uiCur > 0)
                    strcat(pstring, ", ");
                strcat(pstring, findData.name);
            }
            while (port::FindNextFileModI64(hFile, &findData) == 0);
            port::FindCloseModI64(hFile);
#else
            char* pext = strstr(pPlugName, ".esp");
            if (!pext)
                continue;
            strcpy(pext, "*.bsa");

            strcpy(pPlugArchivePath, "Data\\");
            strcat(pPlugArchivePath, pPlugName);
            struct _finddata64i32_t findData;
#ifdef VIBLIVION
            // An archive may ship inside a mod folder next to the plugin it belongs to, and the port closes the
            // search handle the retail loop was leaving open.
            intptr_t hFile = port::FindFirstFileModI64(pPlugArchivePath, &findData);
#else
            intptr_t hFile = _findfirst64i32(pPlugArchivePath, &findData);
#endif
            if (hFile == -1)
                continue;
            do
            {
                if (pstring[strlen(pstring) - 2] == '\n')
                    pstring[strlen(pstring) - 2] = 0;
                strcat(pstring, ", ");
                strcat(pstring, findData.name);
            }
#ifdef VIBLIVION
            while (port::FindNextFileModI64(hFile, &findData) == 0);
            port::FindCloseModI64(hFile);
#else
            while (_findnext64i32(hFile, &findData) == 0);
#endif
#endif
        }
#ifdef VIBLIVION
        fclose(pPlugins);
#endif
    }

#ifdef VIBLIVION
    // Those archives are named after Plugins.txt lines, so a Loadorder.ini, which replaces that file, has to name
    // them instead. Both sections are used, and a .esm gets its archives too: retail looks only for .esp here. The
    // names were read when the file was accepted, so a file that lists nothing cannot reach here.
    if (bOrderFile)
    {
        // Append in reverse loadorder so a later plugin's BSA is opened (and therefore searched) first, matching
        // load-order priority. Dedupe keeps the first name seen here, which is the later plugin's copy.
        char* apPlugin[0x100];
        UInt32 uiPluginCount = 0;
        for (char* p = acPlugins; *p && uiPluginCount < 0x100; p += strlen(p) + 1)
            apPlugin[uiPluginCount++] = p;
        for (SInt32 iPlugin = (SInt32)uiPluginCount - 1; iPlugin >= 0; --iPlugin)
        {
            char* p = apPlugin[iPlugin];
            char acPlugin[260];
            size_t uiNameLen = strlen(p);
            // Trim whitespace defensively.
            while (uiNameLen > 0 && (p[uiNameLen - 1] == ' ' || p[uiNameLen - 1] == '\t' || p[uiNameLen - 1] == '\r' || p[uiNameLen - 1] == '\n'))
                uiNameLen--;
            if (uiNameLen == 0 || uiNameLen >= sizeof(acPlugin))
            {
                if (uiNameLen >= sizeof(acPlugin))
                    PortLog("archives: plugin name too long, skipping \"%s\"\n", p);
                continue;
            }
            memcpy(acPlugin, p, uiNameLen);
            acPlugin[uiNameLen] = 0;
            // Oblivion.esm's BSAs are the vanilla master list (Archives.ini/sArchiveList), not plugin archives.
            if (_stricmp(acPlugin, "Oblivion.esm") == 0)
                continue;
            char* pext = NULL;
            if (uiNameLen > 4 && _stricmp(acPlugin + uiNameLen - 4, ".esp") == 0)
                pext = acPlugin + uiNameLen - 4;
            else if (uiNameLen > 4 && _stricmp(acPlugin + uiNameLen - 4, ".esm") == 0)
                pext = acPlugin + uiNameLen - 4;
            if (!pext)
                continue;
            // The wildcard is added to the name without its extension rather than over the extension, so the
            // listed name is never one character longer than the space that was checked for it.
            char acFound[260];
            if (snprintf(acFound, sizeof(acFound), "Data\\%.*s*.bsa", (int)(uiNameLen - 4), acPlugin) >= (int)sizeof(acFound))
                continue;
            struct _finddata64i32_t kData;
            intptr_t hFound = port::FindFirstFileModI64(acFound, &kData);
            if (hFound == -1)
                continue;
            do
            {
                if (ArchiveListHasName(pstring, kData.name))
                    continue;
                size_t uiCur = strlen(pstring);
                size_t uiAdd = strlen(kData.name);
                if (uiCur + uiAdd + 3 >= 0x8000)
                    break;
                if (uiCur > 0) strcat(pstring, ", ");
                strcat(pstring, kData.name);
            }
            while (port::FindNextFileModI64(hFound, &kData) == 0);
            port::FindCloseModI64(hFound);
        }
    }
#endif

    unsigned char* pfilename = _mbstok(
        reinterpret_cast<unsigned char*>(pstring),
        reinterpret_cast<const unsigned char*>(","));
#endif
#ifdef VIBLIVION
    // the archives opened for the Archives.ini part of the list, in the order they were opened, which is that file
    // read backwards, together with the name each one was listed under
    Archive* apOpened[0x200];
    const char* apOpenedNames[0x200];
    UInt32 uiOpened = 0;
    UInt32 uiListed = 0;
    UInt32 uiToken = 0;
#endif
    while (pfilename)
    {
        char* pnewFileName = reinterpret_cast<char*>(pfilename);
        while (*pnewFileName == ' ' || *pnewFileName == '\t' || *pnewFileName == '\n')
            ++pnewFileName;

        Archive* archive = OpenArchive(pnewFileName, 0, false);
        if (archive)
        {
#ifdef VIBLIVION
            if (uiOpened < 0x200)
            {
                apOpened[uiOpened] = archive;
                apOpenedNames[uiOpened] = pnewFileName;
                ++uiOpened;
                if (uiToken < uiArchivesListed)
                    ++uiListed;
            }
            else
            {
                // Past the record's room: open it, but do not claim master type slots here or an overflow plugin BSA
                // could take a slot before Archives.ini's reverse pass runs.
                static bool sbOverflowWarned = false;
                if (!sbOverflowWarned)
                {
                    PortLog("archives: more than %u archives opened, extra archives will not claim master type slots\n", (unsigned)0x200);
                    sbOverflowWarned = true;
                }
            }
#else
            for (UInt32 type = 0; type < 9; ++type)
            {
                if (archive->CheckArchiveType((ARCHIVE_TYPE)(1 << type)) && !GetMasterArchive((ARCHIVE_TYPE_INDEX)type, false))
                    SetMasterArchive(archive, (ARCHIVE_TYPE_INDEX)type, false);
            }
#endif
        }
        else
        {
            ballMasterArchivesFound = false;
#ifdef VIBLIVION
            // Retail drops the archive without a word, which hides a stale Archives.ini line. Say which name failed, and
            // whether nothing can read it, the mods tree holds it behind a mod that is switched off, or it is there and
            // does not open as an archive.
            if (bUseArchives.uValue.b && FileFinder::pFinder)
            {
                char acPath[0x104];
                if (!FileFinder::pFinder->Exist(pnewFileName, acPath, FileFinder::SKIP_ARCHIVE, (UInt32)-1))
                {
                    // A mod folder stands in for Data, so a name is read from Data or from a folder the mod list
                    // switches on, never from the mods root. Where the tree does hold it, say so: the list is wrong.
                    PortLog("archives: \"%s\" is not in Data or an enabled mod folder\n", pnewFileName);
                    char acFolder[0x104];
                    if (port::FindModFileOutsideLayers(pnewFileName, acFolder, sizeof(acFolder)))
                    {
                        if (*acFolder)
                            PortLog("archives: \"%s\" is in the mod \"%s\", which the mod list does not switch on\n",
                                pnewFileName, acFolder);
                        else
                            PortLog("archives: \"%s\" lies loose in the mods root, where no mod folder stands\n",
                                pnewFileName);
                    }
                }
                else
                    PortLog("archives: \"%s\" is on disk but did not open\n", pnewFileName);
            }
#endif
        }
#ifdef VIBLIVION
        ++uiToken;
#endif
#ifdef XENON
        pfilename = strtok(0, ",");
#else
        pfilename = _mbstok(0,
            reinterpret_cast<const unsigned char*>(","));
#endif
    }

#ifdef VIBLIVION
    // The files of an archive are found in the order it was opened, so the last line of Archives.ini still wins a path
    // two archives hold. The type slots are handed out the other way round, from the top line down: they belong to the
    // first archive declaring a type, so a mod archive listed below the vanilla ones cannot take MESHES or TEXTURES
    // away from the archive the streaming paths are built to read. What is left goes to the archives named after the
    // loaded plugins, which the list carries after them all, in list order.
    for (UInt32 i = uiListed; i-- > 0;)
        ClaimMasterTypes(apOpened[i], apOpenedNames[i]);
    for (UInt32 i = uiListed; i < uiOpened; ++i)
        ClaimMasterTypes(apOpened[i], apOpenedNames[i]);
#endif

    g_formHeap.FreeIfNotNull(pstring);
    UInt32 elapsed = GetTickCount() - startTime;
#ifndef XENON
    SendInitFlowMessage("Finished loading master archives in %f seconds",
        static_cast<float>(elapsed) / 1000.0f);
#endif
    return ballMasterArchivesFound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Archive::CheckRetain(bool abArchive, SInt32 aiINI)
{
    if (aiINI == 1)
        return abArchive;
    return aiINI ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Archive::QRetainDirectoryStringTable()
{
    return CheckRetain(QRetainDirectoryNames(), ArchiveManager::iRetainDirectoryStringTable.uValue.i);
}

// FUNCTION PC1.2.1 0x0042CA60 XB1.2.1 ? PC1.2 0x0042C800 PC1.1 0x0042B300 PC1.0 0x0042B370 XB1.0 ?.
Archive::~Archive()
{
    DeleteDirectoryStringArray();
    DeleteFilenameStringArray(false);
    DeleteFileData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042C160 XB1.2.1 ? PC1.2 0x0042BF00 PC1.1 0x0042A620 PC1.0 0x0042A770 XB1.0 ?.
void Archive::DeleteFileData()
{
    if ((cArchiveFlags & ARCHIVE_FLAG_PRIMARY) == 0)
    {
        if (pDirectories)
        {
            for (UInt32 index = 0; index < iDirectories; ++index)
                delete[] pDirectories[index].pFiles;
            delete[] pDirectories;
        }
        pDirectories = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042C2D0 XB1.2.1 ? PC1.2 0x0042C070 PC1.1 0x0042A790 PC1.0 0x0042A8E0 XB1.0 ?.
bool Archive::CheckValidFile(BSFileEntry* apFileEntry,
    bool abSkipSecondaryArchiveCheck)
{
    if (!abSkipSecondaryArchiveCheck && apFileEntry->GetSecondaryArchiveFlag() != GetSecondary())
        return false;
    if (!apFileEntry->Offset())
        return false;
    return true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042D240 XB1.2.1 0x82142478 PC1.2 0x0042CFE0 PC1.1 0x0042BAC0 PC1.0 0x0042BB30 XB1.0 ?.
BSFileEntry* Archive::GetFileEntryForFile(BSHash& arDirectoryHash,
    BSHash& arFileNameHash, const char* apFileName)
{
    UInt32 idirectoryIndex;
    if (FindDirectory(arDirectoryHash, idirectoryIndex, apFileName))
    {
        UInt32 ifileIndex;
        if (FindFileInDirectory(idirectoryIndex, arFileNameHash, ifileIndex, apFileName,
            true))
        {
            BSDirectoryEntry* directories =
                static_cast<BSDirectoryEntry*>(pDirectories);
            return &directories[idirectoryIndex].pFiles[ifileIndex];
        }
    }
    return 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042E020 XB1.2.1 0x82143EB8 PC1.2 0x0042DD80 PC1.1 0x0042C3F0 PC1.0 0x0042C460 XB1.0 ?.
inline bool Archive::FindFile(BSHash& arDirectoryHash,
    BSHash& arFileNameHash, UInt32& ariDirectoryIndex,
    UInt32& ariFileIndex, const char* apFileName)
{
    if (FindDirectory(arDirectoryHash, ariDirectoryIndex, apFileName) &&
        FindFileInDirectory(ariDirectoryIndex, arFileNameHash, ariFileIndex, apFileName, false))
        return true;
    return false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042EA60 XB1.2.1 0x82142248 PC1.2 0x0042E7C0 PC1.1 0x0042CC80 PC1.0 0x0042CD30 XB1.0 ?.
Archive* ArchiveManager::GetArchiveForFile(const char* apFileName, ARCHIVE_TYPE aeArchiveType)
{
    if (!pArchiveList)
        return 0;

    const char* relativePath = ArchiveManager::TrimFileName(apFileName);
    if (aeArchiveType == 0xFFFF)
    {
        aeArchiveType = ArchiveManager::GetArchiveTypeFromFileName(relativePath);
    }

    BSHash directoryHash;
    BSHash filenameHash;
    BSHash::MakeDirAndFile(relativePath, directoryHash, filenameHash);
    UInt32 idirectoryIndex;
    UInt32 ifileIndex;

    Archive* previous = ArchiveManager::pLastArchive;
    if (previous &&
        (static_cast<UInt16>(aeArchiveType) &
            static_cast<UInt16>(previous->iArchiveType)) &&
        previous->FindFile(directoryHash, filenameHash, idirectoryIndex,
            ifileIndex, relativePath))
    {
        return previous;
    }

    for (BSSimpleList<Archive*>* node = pArchiveList;
        node; node = node->m_pkNext)
    {
        Archive* archive = node->m_item;
        if (archive && archive != previous &&
            (static_cast<UInt16>(aeArchiveType) &
                static_cast<UInt16>(archive->iArchiveType)) &&
            archive->FindFile(directoryHash, filenameHash, idirectoryIndex,
                ifileIndex, relativePath))
        {
            ArchiveManager::pLastArchive = archive;
            return archive;
        }
    }
    return 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042EDF0 XB1.2.1 ? PC1.2 0x0042EB50 PC1.1 0x0042CF50 PC1.0 0x0042D000 XB1.0 ?.
void ArchiveManager::InvalidateFileInArchives(BSHash& arDirectoryHash,
    BSHash& arFileHash, UInt32 aiArchiveTypes)
{
    for (BSSimpleList<Archive*>* node = pArchiveList; node;
        node = node->m_pkNext)
    {
        if (node->IsEmpty())
            break;
        Archive* archive = node->m_item;
        if (static_cast<UInt16>(aiArchiveTypes) & static_cast<UInt16>(archive->iArchiveType))
        {
            UInt32 uiDirectory;
            if (archive->FindDirectory(arDirectoryHash, uiDirectory, 0))
            {
                UInt32 uiFile;
                if (archive->FindFileInDirectory(uiDirectory, arFileHash, uiFile, 0, false))
                {
                    BSFileEntry& entry = archive->pDirectories[uiDirectory].pFiles[uiFile];
                    entry.iOffset &= 0x80000000;
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042E000 XB1.2.1 0x82143808 PC1.2 0x0042DD60 PC1.1 0x0042C3D0 PC1.0 0x0042C440 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042BB10 XB1.2.1 ? PC1.2 0x0042B920 PC1.1 0x0042A8A0 PC1.0 0x0061BDA0 XB1.0 ?.
UInt32 ArchiveFile::GetSize()
{
    return iFileSize;
}

// FUNCTION PC1.2.1 0x0042E6A0 XB1.2.1 0x821452E0 PC1.2 0x0042E400 PC1.1 0x0042D940 PC1.0 0x0042D9F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042E790 XB1.2.1 0x82145B80 PC1.2 0x0042E4F0 PC1.1 0x0042DA30 PC1.0 0x0042DAE0 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 0x00772FD0 XB1.0 ?.
UInt32 ArchiveFile::WriteF(const void* apBuffer, UInt32 aiBytes)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0042BB50 XB1.2.1 ? PC1.2 0x0042B950 PC1.1 0x0042AC00 PC1.0 0x0042AD50 XB1.0 ?.
UInt32 CompressedArchiveFile::GetFileSize() const
{
    return iUncompressedFileSize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042BE10 XB1.2.1 0x82141A18 PC1.2 0x0042BBB0 PC1.1 0x0042B080 PC1.0 0x0042B0F0 XB1.0 ?.
bool ArchiveManager::RemoveArchive(Archive* apArchive)
{
    if (!pArchiveList || !apArchive)
        return false;

    ArchiveManager::pLastArchive = 0;
    pArchiveList->Remove(apArchive);
    for (UInt32 index = 0; index < 9; ++index)
    {
        if (ArchiveManager::pMasterArchives[0][index] == apArchive)
            ArchiveManager::pMasterArchives[0][index] = 0;
        if (ArchiveManager::pMasterArchives[1][index] == apArchive)
            ArchiveManager::pMasterArchives[1][index] = 0;
    }
    ArchiveManager::pLastArchive = 0;
    return true;
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82141AB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool ArchiveManager::Unk_82141AB8(const char* apFileName)
{
    char acPath[0x104];
    if (pArchiveList && FileFinder::pFinder && FileFinder::pFinder->Exist(apFileName, acPath, FileFinder::SKIP_ARCHIVE, (UInt32)-1))
    {
        for (BSSimpleList<Archive*>* pNode = pArchiveList; pNode; pNode = pNode->m_pkNext)
        {
            Archive* pArchive = pNode->m_item;
            if (pArchive && !_stricmp(pArchive->pFileName, acPath))
            {
                RemoveArchive(pArchive);
                delete pArchive;
                return true;
            }
        }
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821419B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
Archive* ArchiveManager::Unk_821419B8(const char* apFileName)
{
    for (BSSimpleList<Archive*>* pNode = pArchiveList; pNode; pNode = pNode->m_pkNext)
    {
        Archive* pArchive = pNode->m_item;
        if (pArchive && !_stricmp(pArchive->pFileName, apFileName))
            return pArchive;
    }
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82144DB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Archive::Unk_82144DB8()
{
    if (cArchiveFlags & ARCHIVE_FLAG_DELETED)
    {
        CriticalSectionEnter("Archive: CheckDelete()");
        if (!iOpenFileCount)
        {
            ArchiveManager::RemoveArchive(this);
            bDeleteThis = true;
        }
        CriticalSectionLeave();
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82144E28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
Archive* Archive::Unk_82144E28(Archive* apCached, const char* apCachePath, UInt32 auiCachedBytes,
    UInt32& ariDirectory, UInt32& ariFile)
{
    CriticalSectionEnter(pFileName);
    if (GetDisabled() || !iDirectories || !pDirectories[0].iFiles)
    {
        CriticalSectionLeave();
        return apCached;
    }
    bool bOpened = false;
    if (!apCached)
    {
        if (auiCachedBytes <= pDirectories[0].pFiles[0].Offset())
        {
            CriticalSectionLeave();
            return 0;
        }
        apCached = new Archive((char*)apCachePath, 0x2800, true, false);
        if (!apCached)
        {
            CriticalSectionLeave();
            return 0;
        }
        if (!apCached->m_bGood || apCached->GetDisabled())
        {
            delete apCached;
            CriticalSectionLeave();
            return 0;
        }
        cArchiveFlags |= ARCHIVE_FLAG_PRIMARY;
        apCached->pDirectoryStringArray = pDirectoryStringArray;
        apCached->pDirectoryStringOffsets = pDirectoryStringOffsets;
        apCached->pFileNameStringArray = pFileNameStringArray;
        apCached->pFileNameStringOffsets = pFileNameStringOffsets;
        apCached->pDirectories = pDirectories;
        apCached->iFileNameArrayOffset = iFileNameArrayOffset;
        apCached->SetHasDirectoryStrings((cArchiveFlags & ARCHIVE_FLAG_HAS_DIRECTORY_STRINGS) != 0);
        apCached->SetHasFileStrings((cArchiveFlags & ARCHIVE_FLAG_HAS_FILE_STRINGS) != 0);
        bOpened = true;
    }
    bool bPartial = false;
    for (UInt32 i = ariDirectory; i < iDirectories; i++)
    {
        ariDirectory = i;
        BSDirectoryEntry* pDirectory = GetDirectory(i);
        for (UInt32 j = ariFile; j < pDirectory->Files(); j++)
        {
            ariFile = j;
            BSFileEntry* pEntry = pDirectory->GetAt(j);
            if (pEntry->Offset())
            {
                if (pEntry->Offset() + pEntry->Size() > auiCachedBytes)
                {
                    bPartial = true;
                    break;
                }
                pEntry->iOffset |= 0x80000000;
            }
        }
        if (bPartial)
            break;
        ariFile = 0;
    }
    if (!bPartial)
    {
        cArchiveFlags |= ARCHIVE_FLAG_DISABLED | ARCHIVE_FLAG_DELETED;
        Unk_82144DB8();
    }
    if (bOpened)
    {
        for (UInt32 type = 0; type < 9; ++type)
        {
            if (apCached->CheckArchiveType((ARCHIVE_TYPE)(1 << type))
                && !ArchiveManager::GetMasterArchive((ARCHIVE_TYPE_INDEX)type, true))
                ArchiveManager::SetMasterArchive(apCached, (ARCHIVE_TYPE_INDEX)type, true);
        }
        if (ArchiveManager::pArchiveList)
            ArchiveManager::pArchiveList->AddTail(apCached);
    }
    CriticalSectionLeave();
    CheckDelete();
    return apCached;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042C970 XB1.2.1 0x82141D50 PC1.2 0x0042C710 PC1.1 0x0042B210 PC1.0 0x0042B280 XB1.0 ?.
void ArchiveManager::CleanupArchiveStringsAfterStartup()
{
    if (!pArchiveList)
        return;

    for (BSSimpleList<Archive*>* node = pArchiveList;
        node; node = node->m_pkNext)
    {
        Archive* archive = node->m_item;
        if (!archive->CheckRetain(archive->QRetainDirectoryNames(), ArchiveManager::iRetainDirectoryStringTable.uValue.i))
            archive->DeleteDirectoryStringArray();
        if (!archive->CheckRetain(archive->QRetainFileNames(), ArchiveManager::iRetainFilenameStringTable.uValue.i))
            archive->DeleteFilenameStringArray(
                archive->CheckRetain(archive->QRetainFileNameOffsets(), ArchiveManager::iRetainFilenameOffsetTable.uValue.i));
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042D840 XB1.2.1 0x82141E38 PC1.2 0x0042D5A0 PC1.1 0x0042C8F0 PC1.0 0x0042C9A0 XB1.0 ?.
void ArchiveManager::LoadInvalidationFile(const char* apFileName)
{
    BSFile* pfile = FileFinder::GetBSFile(apFileName, NiFile::READ_ONLY, 0x2800);
    if (!pfile)
        return;
    if (pfile->Open(false, false))
    {
        char pstring[260];
        while (pfile->GetLine(pstring, 260, '\r'))
        {
            char c;
            NiBinaryStreamLoad(pfile, &c, 1);
            if (strstr(pstring, "\\"))
            {
                if (!ArchiveManager::pInvalidateDirectoryHashes)
                    ArchiveManager::pInvalidateDirectoryHashes =
                        new NiTArray<BSHash*>(5, 1);
                const char* pstring2 = pstring;
                if (pstring[0] == '\\')
                    ++pstring2;
                ArchiveManager::pInvalidateDirectoryHashes->Add(new BSHash(pstring2, BSHash::HASH_DIRECTORY));
            }
            else
            {
                if (!ArchiveManager::pInvalidateFileNameHashes)
                    ArchiveManager::pInvalidateFileNameHashes = new NiTArray<BSHash*>(5, 1);
                ArchiveManager::pInvalidateFileNameHashes->Add(new BSHash(pstring, BSHash::HASH_FILENAME));
            }
        }
        delete pfile;
    }
    else
        delete pfile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042EBA0 XB1.2.1 0x827CB538 PC1.2 0x0042E900 PC1.1 0x0042CDD0 PC1.0 0x0042CE80 XB1.0 ?.
bool ArchiveManager::FindFile(const char* apFileName, ARCHIVE_TYPE aeArchiveType)
{
    if (ArchiveManager::GetArchiveForFile(apFileName, aeArchiveType))
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042EBC0 XB1.2.1 0x82142368 PC1.2 0x0042E920 PC1.1 0x0042DD30 PC1.0 0x0042DDE0 XB1.0 ?.
ArchiveFile* ArchiveManager::GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex,
    BSFileEntry* apFileEntry, UInt32 aiBufferSize, const char* apFileName)
{
    ArchiveFile* pfile = 0;
    bool inSecondaryArchive = apFileEntry->GetSecondaryArchiveFlag();
    Archive* parchive = GetMasterArchive(aeArchiveTypeIndex, inSecondaryArchive ? 1 : 0);
    if (parchive)
    {
        parchive->IncrementOpenFileCount();
        bool currentSecondary = apFileEntry->GetSecondaryArchiveFlag();
        if (inSecondaryArchive != currentSecondary)
        {
            parchive->DecrementOpenFileCount();
            parchive = GetMasterArchive(aeArchiveTypeIndex, currentSecondary ? 1 : 0);
            if (parchive)
                parchive->IncrementOpenFileCount();
            else
                return pfile;
        }
        pfile = parchive->GetFileByFileEntry(apFileEntry, aiBufferSize, apFileName);
        parchive->DecrementOpenFileCount();
    }
    return pfile;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042DB10 XB1.2.1 ? PC1.2 0x0042D870 PC1.1 0x0042BF00 PC1.0 0x0042BF70 XB1.0 ?.
BSFileEntry* ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex,
    BSHash& arDirectoryHash, BSHash& arFileNameHash,
    const char* apFileName)
{
    BSFileEntry* pentry = 0;
    Archive* parchive = GetMasterArchive(aeArchiveTypeIndex, false);
    if (!parchive)
        parchive = GetMasterArchive(aeArchiveTypeIndex, true);
    if (parchive)
        pentry = parchive->GetFileEntryForFile(arDirectoryHash, arFileNameHash, apFileName);
    return pentry;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042EC70 XB1.2.1 0x82142530 PC1.2 0x0042E9D0 PC1.1 0x0042CDF0 PC1.0 0x0042CEA0 XB1.0 ?.
void ArchiveManager::AddToFileList(BSSimpleList<const char*>* apFileNameList,
    const char* apSearchName, const char* apBaseFilename, ARCHIVE_TYPE aeArchiveType)
{
    if (!pArchiveList)
        return;

    const char* relativePath = apSearchName;
    if (*relativePath == '\\')
        ++relativePath;
    if (strncmp(relativePath, "Data\\", 5) == 0 ||
        strncmp(relativePath, "data\\", 5) == 0)
    {
        relativePath += 5;
    }

    char pbaseFileName[260];
    strcpy(pbaseFileName, apBaseFilename);
    char* pslash = strrchr(pbaseFileName, '\\');
    if (pslash)
        pslash[1] = 0;

    if (aeArchiveType == ARCHIVE_TYPE_ALL)
    {
        aeArchiveType = ArchiveManager::GetArchiveTypeFromFileName(relativePath);
    }

    BSHash** phashArray = 0;
    BSHash directoryHash;
    BSHash searchHash;
    BSHash::MakeDirAndFile(relativePath, directoryHash, searchHash);

    UInt32 excludedCount = apFileNameList->ItemsInList();

    for (BSSimpleList<Archive*>* plist = pArchiveList;
        plist; plist = plist->m_pkNext)
    {
        Archive* parchive = plist->m_item;
        if (parchive && (static_cast<UInt16>(aeArchiveType) &
            static_cast<UInt16>(parchive->iArchiveType)))
        {
            phashArray = ArchiveManager::AddArchiveToFileList(parchive,
                excludedCount, phashArray, directoryHash, searchHash,
                apFileNameList, pbaseFileName);
        }
    }

    if (phashArray)
    {
        for (UInt32 index = 0; index < excludedCount; ++index)
            delete phashArray[index];
        delete[] phashArray;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042BFB0 XB1.2.1 0x821426F0 PC1.2 0x0042BD50 PC1.1 0x0042A3E0 PC1.0 0x0042A530 XB1.0 ?.
static void QuickSortHashArray(BSHash** apHashArray, SInt32 aiLeft, SInt32 aiRight)
{
    SInt32 itempLeft = aiLeft;
    SInt32 iRightHold = aiRight;
    BSHash* ppivot = apHashArray[aiLeft];
    while (aiLeft < aiRight)
    {
        while (apHashArray[aiRight]->Compare(ppivot) >= 0 && aiLeft < aiRight)
            aiRight--;
        if (aiLeft != aiRight)
        {
            apHashArray[aiLeft] = apHashArray[aiRight];
            aiLeft++;
        }
        while (apHashArray[aiLeft]->Compare(ppivot) <= 0 && aiLeft < aiRight)
            aiLeft++;
        if (aiLeft != aiRight)
        {
            apHashArray[aiRight] = apHashArray[aiLeft];
            aiRight--;
        }
    }
    apHashArray[aiLeft] = ppivot;
    SInt32 iPivot = aiLeft;
    aiLeft = itempLeft;
    aiRight = iRightHold;
    if (aiLeft < iPivot)
        QuickSortHashArray(apHashArray, aiLeft, iPivot - 1);
    if (aiRight > iPivot)
        QuickSortHashArray(apHashArray, iPivot + 1, aiRight);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042DB50 XB1.2.1 0x82142800 PC1.2 0x0042D8B0 PC1.1 0x0042BF40 PC1.0 0x0042BFB0 XB1.0 ?.
BSHash** ArchiveManager::AddArchiveToFileList(Archive* apArchive,
    UInt32 aiNumFiles, BSHash** apHashArray,
    BSHash& arDirectoryHash,
    BSHash& arSearchHash, BSSimpleList<const char*>* apFileNameList,
    const char* apBaseFilename)
{
    apArchive->CriticalSectionEnter("ArchiveManager::AddArchiveToFileList");
    UInt32 idirectoryIndex;
    if (apArchive->FindDirectory(arDirectoryHash, idirectoryIndex, 0))
    {
        if (!apHashArray && aiNumFiles > 0)
        {
            apHashArray = new BSHash*[aiNumFiles];
            BSSimpleList<const char*>* psearchList = apFileNameList;
            for (UInt32 i = 0; i < aiNumFiles; ++i)
            {
                const char* pfilename = psearchList->GetItem();
                BSHash* hash = new BSHash(pfilename, BSHash::HASH_FILENAME);
                apHashArray[i] = hash;
                psearchList = psearchList->GetNext();
            }
            QuickSortHashArray(apHashArray, 0, aiNumFiles - 1);
        }

        BSDirectoryEntry& pdirectory =
            *apArchive->GetDirectory(idirectoryIndex);
        for (UInt32 fileIndex = 0; fileIndex < pdirectory.Files();
            ++fileIndex)
        {
            BSFileEntry* pfile = pdirectory.GetAt(fileIndex);
            if (!apArchive->CheckValidFile(pfile, false))
                continue;

            SInt32 iwildcardCompare = arSearchHash.WildCardCompare(pfile->hash);
            if (iwildcardCompare == 0)
            {
                bool excluded = false;
                if (aiNumFiles)
                {
                    UInt32 ilowerBound = 0;
                    UInt32 iupperBound = aiNumFiles;
                    UInt32 ioffset = 1;
                    while (ioffset)
                    {
                        ioffset = (iupperBound - ilowerBound) >> 1;
                        UInt32 icurrent = ilowerBound + ioffset;
                        SInt32 hashComparison = pfile->hash.Compare(apHashArray[icurrent]);
                        if (hashComparison > 0)
                            ilowerBound = icurrent;
                        else if (hashComparison < 0)
                            iupperBound = icurrent;
                        else
                        {
                            excluded = true;
                            break;
                        }
                    }
                }
                if (!excluded)
                {
                    const char* pfound = apArchive->GetFileString(
                        idirectoryIndex, fileIndex);
                    char* pfileName = new char[strlen(apBaseFilename) + strlen(pfound) + 1];
                    strcpy(pfileName, apBaseFilename);
                    strcat(pfileName, pfound);
                    apFileNameList->AddHead(pfileName);
                }
            }
            else if (iwildcardCompare < 0)
                break;
        }
    }
    apArchive->CriticalSectionLeave();
    return apHashArray;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042DDF0 XB1.2.1 0x82142AE0 PC1.2 0x0042DB50 PC1.1 0x0042C1C0 PC1.0 0x0042C230 XB1.0 ?.
bool ArchiveManager::GetRandomFileNameForDirectory(const char* apDirectory,
    char* apFileName, ARCHIVE_TYPE aeArchiveType)
{
    UInt32 idirectoryIndex = 0;
    const char* relativePath = ArchiveManager::TrimFileName(apDirectory);

    UInt32 length = static_cast<UInt32>(strlen(relativePath));
    if (aeArchiveType == ARCHIVE_TYPE_ALL && relativePath[length - 1] != '\\')
    {
        aeArchiveType = ArchiveManager::GetArchiveTypeFromFileName(relativePath);
    }

    BSHash directoryHash(relativePath, BSHash::HASH_DIRECTORY);
    Archive* pfoundArchive = ArchiveManager::pLastArchive;
    BSDirectoryEntry* pdirectory = 0;
    bool bFound = false;
    if (pfoundArchive && (static_cast<UInt16>(aeArchiveType) &
        static_cast<UInt16>(pfoundArchive->iArchiveType)) &&
        pfoundArchive->FindDirectory(directoryHash, idirectoryIndex, 0))
    {
        pfoundArchive->IncrementOpenFileCount();
        pdirectory = pfoundArchive->GetDirectory(idirectoryIndex);
        bFound = true;
    }

    if (!bFound)
    {
        for (BSSimpleList<Archive*>* plist = pArchiveList;
            plist; plist = plist->m_pkNext)
        {
            Archive* parchive = plist->m_item;
            if (parchive && parchive != pfoundArchive &&
                (static_cast<UInt16>(aeArchiveType) &
                    static_cast<UInt16>(parchive->iArchiveType)) &&
                parchive->FindDirectory(directoryHash, idirectoryIndex, 0))
            {
                pfoundArchive = parchive;
                ArchiveManager::pLastArchive = parchive;
                pdirectory = parchive->GetDirectory(idirectoryIndex);
                bFound = true;
                break;
            }
        }
    }
    if (!bFound)
        return false;

    if (!pdirectory || !pdirectory->Files())
    {
        pfoundArchive->DecrementOpenFileCount();
        return false;
    }

    bool buseCriticalSection = true;
    if (pfoundArchive->cArchiveFlags & 0x20)
        buseCriticalSection = false;
    else
    {
        pfoundArchive->ArchiveCriticalSection.Enter(
            "ArchiveManager::GetRandomFileNameForDirectory");
    }

    UInt32 fileCount = pdirectory->Files();
    const char* pstring = pfoundArchive->GetFileString(idirectoryIndex, (static_cast<UInt32>(Random()) % fileCount));
    strcpy(apFileName, relativePath);
    char* pslash = strrchr(apFileName, '\\');
    if (!pslash)
        return false;
    strcpy(pslash + 1, pstring);
    if (buseCriticalSection)
        pfoundArchive->ArchiveCriticalSection.Leave();
    return true;
}

#ifdef XENON
// The Xbox copy of GetRandomFileNameForDirectory that takes the directory's smallest file instead of a random one.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82142CF0 PC1.2 - PC1.1 - PC1.0 - XB1.0 -.
bool ArchiveManager::GetSmallestFileNameForDirectory(const char* apDirectory,
    char* apFileName, ARCHIVE_TYPE aeArchiveType)
{
    UInt32 idirectoryIndex = 0;
    const char* relativePath = ArchiveManager::TrimFileName(apDirectory);

    UInt32 length = static_cast<UInt32>(strlen(relativePath));
    if (aeArchiveType == ARCHIVE_TYPE_ALL && relativePath[length - 1] != '\\')
    {
        aeArchiveType = ArchiveManager::GetArchiveTypeFromFileName(relativePath);
    }

    BSHash directoryHash(relativePath, BSHash::HASH_DIRECTORY);
    Archive* pfoundArchive = ArchiveManager::pLastArchive;
    BSDirectoryEntry* pdirectory = 0;
    bool bFound = false;
    if (pfoundArchive && (static_cast<UInt16>(aeArchiveType) &
        static_cast<UInt16>(pfoundArchive->iArchiveType)) &&
        pfoundArchive->FindDirectory(directoryHash, idirectoryIndex, 0))
    {
        pfoundArchive->IncrementOpenFileCount();
        pdirectory = pfoundArchive->GetDirectory(idirectoryIndex);
        bFound = true;
    }

    if (!bFound)
    {
        for (BSSimpleList<Archive*>* plist = pArchiveList;
            plist; plist = plist->m_pkNext)
        {
            Archive* parchive = plist->m_item;
            if (parchive && parchive != pfoundArchive &&
                (static_cast<UInt16>(aeArchiveType) &
                    static_cast<UInt16>(parchive->iArchiveType)) &&
                parchive->FindDirectory(directoryHash, idirectoryIndex, 0))
            {
                pfoundArchive = parchive;
                ArchiveManager::pLastArchive = parchive;
                pdirectory = parchive->GetDirectory(idirectoryIndex);
                bFound = true;
                break;
            }
        }
    }
    if (!bFound)
        return false;

    if (!pdirectory || !pdirectory->Files())
    {
        pfoundArchive->DecrementOpenFileCount();
        return false;
    }

    bool buseCriticalSection = true;
    if (pfoundArchive->cArchiveFlags & 0x20)
        buseCriticalSection = false;
    else
    {
        pfoundArchive->ArchiveCriticalSection.Enter(
            "ArchiveManager::GetRandomFileNameForDirectory");
    }

    UInt32 fileCount = pdirectory->Files();
    UInt32 ismallest = 0;
    UInt32 ismallestSize = 0xFFFFFFFF;
    for (UInt32 i = 0; i < fileCount; i++)
    {
        UInt32 isize = pdirectory->GetAt(i)->Size();
        if (isize < ismallestSize)
        {
            ismallestSize = isize;
            ismallest = i;
        }
    }
    const char* pstring = pfoundArchive->GetFileString(idirectoryIndex, ismallest);
    strcpy(apFileName, relativePath);
    char* pslash = strrchr(apFileName, '\\');
    if (!pslash)
        return false;
    strcpy(pslash + 1, pstring);
    if (buseCriticalSection)
        pfoundArchive->ArchiveCriticalSection.Leave();
    return true;
}
#endif

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042EE80 XB1.2.1 0x821430C0 PC1.2 0x0042EBE0 PC1.1 0x0042D000 PC1.0 0x0042D0B0 XB1.0 ?.
Archive::Archive(char* apArchiveName, UInt32 aiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives)
    : BSArchive(), BSFile(apArchiveName, READ_ONLY, aiBufferSize, false)
{
    // assigned after the members are constructed
    iLastDirectoryIndex = 0xFFFFFFFF;
    iLastFileIndex = 0xFFFFFFFF;
    pDirectories = 0;
    pDirectoryStringArray = 0;
    pDirectoryStringOffsets = 0;
    pFileNameStringArray = 0;
    pFileNameStringOffsets = 0;
    cArchiveFlags = 0;
    iOpenFileCount = 0;
    iFileNameArrayOffset = 0;
    bDeleteThis = false;
    UInt32 itime;
    if (!m_bGood)
        return;
    if (abSecondaryArchive)
        SetSecondary(true);

    SetEndianSwap(false);
    NiBinaryStreamLoad(this, (UInt8*)&iTag, 0x24);
    BSArchiveHeader::Endian();
    if (!CheckTag(0x00415342) || iVersion > 0x67)
    {
        SetDisabled(true);
        return;
    }

    if (!GetSecondary())
    {
        itime = GetTickCount();
        SendInitFlowMessage("Loading archive %s", apArchiveName);
        pDirectories = new BSDirectoryEntry[Directories()];
#ifdef VIBLIVION
        // On disk a directory entry is 16 bytes (hash, file count, 32-bit offset); in memory the offset is a pointer.
        {
            struct DiskDirectoryEntry { BSHash hash; UInt32 iFiles; UInt32 uiOffset; };
            DiskDirectoryEntry* pdisk = new DiskDirectoryEntry[Directories()];
            NiBinaryStream::Read(pdisk, sizeof(DiskDirectoryEntry) * Directories());
            for (UInt32 i = 0; i < Directories(); ++i)
            {
                memcpy(&pDirectories[i].hash, &pdisk[i].hash, sizeof(BSHash));
                pDirectories[i].iFiles = pdisk[i].iFiles;
                pDirectories[i].pFiles = 0;
            }
            delete[] pdisk;
        }
#else
        NiBinaryStream::Read(pDirectories,
            sizeof(BSDirectoryEntry) * Directories());
#endif

        if (QDirStrings() && QLoadStrings())
        {
            SetHasDirectoryStrings(true);
            this->pDirectoryStringArray = (char*)operator new(DirectoryNamesLength());
            this->pDirectoryStringOffsets = new UInt32[Directories()];
        }
        if (QFileStrings() && QLoadStrings())
        {
            SetHasFileStrings(true);
            this->pFileNameStringArray = (char*)operator new(FileNamesLength());
            this->pFileNameStringOffsets = new UInt32*[Directories()];
        }

        UInt32 icurrentDirectoryStringOffset = 0;
        char ptempBuffer[256];
        for (UInt32 i = 0; i < Directories();
            ++i)
        {
            pDirectories[i].Endian();
            if (QDirStrings())
            {
                UInt8 clength;
                NiBinaryStreamLoad(this, &clength, 1);
                if (QLoadStrings())
                {
                    NiBinaryStream::Read(pDirectoryStringArray +
                        icurrentDirectoryStringOffset, clength);
                    pDirectoryStringOffsets[i] = icurrentDirectoryStringOffset;
                    icurrentDirectoryStringOffset += clength;
                }
                else
                {
                    NiBinaryStream::Read(ptempBuffer, clength);
                }
            }

            BSFileEntry* pfiles = new BSFileEntry[pDirectories[i].Files()];
            NiBinaryStreamLoad(this, (UInt8*)pfiles, sizeof(BSFileEntry) * pDirectories[i].Files());
            pDirectories[i].SetFileArrayPointer(pfiles);
            for (UInt32 j = 0; j < pDirectories[i].Files(); ++j)
                pDirectories[i].GetAt(j)->Endian();
        }

        UInt32 icurrentFileNameStringOffset = 0;
        if (QFileStrings())
        {
            UInt32 position = Tell();
            iFileNameArrayOffset = position;
            if (QLoadStrings())
            {
                NiBinaryStream::Read(pFileNameStringArray, FileNamesLength());
                for (UInt32 i = 0;
                    i < Directories(); ++i)
                {
                    pFileNameStringOffsets[i] =
                        new UInt32[pDirectories[i].Files()];
                    for (UInt32 fileIndex = 0;
                        fileIndex < pDirectories[i].Files(); ++fileIndex)
                    {
                        pFileNameStringOffsets[i][fileIndex] = icurrentFileNameStringOffset;
                        icurrentFileNameStringOffset += static_cast<UInt32>(strlen(
                            static_cast<char*>(pFileNameStringArray) + icurrentFileNameStringOffset)) + 1;
                    }
                }
            }
        }
        UInt32 elapsed = GetTickCount() - itime;
        SendInitFlowMessage("Finished loading archive %s containing %i directories and %i files in %f seconds", apArchiveName, Directories(),
            Files(), (float)elapsed / 1000.0f);
    }

    struct _stat stats;
#ifdef VIBLIVION
    if (port::StatReadFile(pFileName, &stats) == -1)
#else
    if (_stat(pFileName, &stats) == -1)
#endif
        Warning("Could not find Archive %s to get filetime.", this->pFileName);
    ArchiveFileTime = stats.st_mtime;

    if (!GetSecondary())
    {
        if (ArchiveManager::bInvalidateOlderFiles.uValue.b)
        {
            itime = GetTickCount();
            SendInitFlowMessage("Invalidating files in archive %s", apArchiveName);
            UInt32 inumInvalidated = FindNewerAndInvalidate();
            UInt32 elapsed = GetTickCount() - itime;
            SendInitFlowMessage("Finished invalidating %i files in archive %s in %f seconds", inumInvalidated, apArchiveName, (float)elapsed / 1000.0f);
        }
        if (abInvalidateOtherArchives)
        {
            for (UInt32 i = 0;
                i < Directories(); ++i)
            {
                for (UInt32 fileIndex = 0; fileIndex < Directories();
                    ++fileIndex)
                {
                    ArchiveManager::InvalidateFileInArchives(pDirectories[i].hash,
                        pDirectories[i].GetAt(fileIndex)->hash,
                        static_cast<UInt16>(iArchiveType));
                }
            }
        }
    }
    ChangeBufferSize(0x2800);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042C080 XB1.2.1 0x821438E8 PC1.2 0x0042BE20 PC1.1 0x0042A530 PC1.0 0x0042A680 XB1.0 ?.
void Archive::DeleteDirectoryStringArray()
{
    if ((cArchiveFlags & ARCHIVE_FLAG_PRIMARY) == 0)
    {
        if (pDirectoryStringArray)
            delete this->pDirectoryStringArray;
        if (pDirectoryStringOffsets)
            delete[] this->pDirectoryStringOffsets;
        pDirectoryStringArray = 0;
        pDirectoryStringOffsets = 0;
    }
    SetHasDirectoryStrings(false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042C0D0 XB1.2.1 0x82143970 PC1.2 0x0042BE70 PC1.1 0x0042A580 PC1.0 0x0042A6D0 XB1.0 ?.
void Archive::DeleteFilenameStringArray(bool abPreserveOffsets)
{
    if ((cArchiveFlags & ARCHIVE_FLAG_PRIMARY) == 0)
    {
        if (pFileNameStringArray)
            delete this->pFileNameStringArray;
        pFileNameStringArray = 0;
        if (pFileNameStringOffsets && !abPreserveOffsets)
        {
            for (UInt32 i = 0; i < iDirectories; ++i)
                delete[] this->pFileNameStringOffsets[i];
            delete[] pFileNameStringOffsets;
            pFileNameStringOffsets = 0;
        }
    }
    SetHasFileStrings(false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042CC00 XB1.2.1 0x82143BC8 PC1.2 0x0042C9A0 PC1.1 0x0042B490 PC1.0 0x0042B500 XB1.0 ?.
char* Archive::GetFileString(UInt32 aiDirectoryIndex, UInt32 aiFileIndex)
{
    if (cArchiveFlags & ARCHIVE_FLAG_HAS_FILE_STRINGS)
        return static_cast<char*>(pFileNameStringArray) +
            pFileNameStringOffsets[aiDirectoryIndex][aiFileIndex];
    if (QFileStrings())
    {

    if (this->pFileNameStringArray)
    {
        delete pFileNameStringArray;
        pFileNameStringArray = 0;
    }
    UInt32 ipos = 0;
    pFileNameStringArray = (char*)FormHeap_Allocate(0x100);

    UInt8 retainOffset;
    if (ArchiveManager::iRetainFilenameOffsetTable.uValue.i == 1)
        retainOffset = QRetainFileNameOffsets();
    else
        retainOffset = ArchiveManager::iRetainFilenameOffsetTable.uValue.i != 0;

    if (retainOffset)
    {
        Seek(iFileNameArrayOffset + this->pFileNameStringOffsets[aiDirectoryIndex][aiFileIndex],
            NiFile::ms_iSeekSet);
        NiBinaryStreamLoad(this,
            pFileNameStringArray, 1);
        while (static_cast<char*>(pFileNameStringArray)[ipos])
        {
            ++ipos;
            NiBinaryStreamLoad(this,
                pFileNameStringArray + ipos, 1);
        }
        return static_cast<char*>(pFileNameStringArray);
    }
    else
    {
        Seek(this->iFileNameArrayOffset, NiFile::ms_iSeekSet);
        for (UInt32 directory = 0; directory < aiDirectoryIndex; ++directory)
        {
            for (UInt32 file = 0;
                file < pDirectories[directory].iFiles; ++file)
            {
                UInt8 c = 1;
                while (c)
                {
                    NiBinaryStreamLoad(this, &c, 1);
                }
            }
        }
        for (UInt32 file = 0; file < aiFileIndex; ++file)
        {
            UInt8 c = 1;
            while (c)
            {
                NiBinaryStreamLoad(this, &c, 1);
            }
        }
        NiBinaryStreamLoad(this,
            pFileNameStringArray, 1);
        while (static_cast<char*>(pFileNameStringArray)[ipos])
        {
            ++ipos;
            NiBinaryStreamLoad(this,
                pFileNameStringArray + ipos, 1);
        }
        return static_cast<char*>(pFileNameStringArray);
    }
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042CE40 XB1.2.1 0x82143F28 PC1.2 0x0042CBE0 PC1.1 0x0042B6C0 PC1.0 0x0042B730 XB1.0 ?.
bool Archive::FindDirectory(BSHash& arDirectoryHash,
    UInt32& ariDirectoryIndex, const char* apFileName)
{
    if (GetDisabled())
        return false;

    bool bfound = false;
    UInt32 itempLastDirectoryIndex = iLastDirectoryIndex;
    BSHash* hash = &arDirectoryHash;
    if (itempLastDirectoryIndex < Directories() &&
        hash->Compare(&pDirectories[itempLastDirectoryIndex].hash) == 0)
    {
        ariDirectoryIndex = itempLastDirectoryIndex;
        bfound = true;
    }
    else
    {
        iLastFileIndex = 0xFFFFFFFF;
        if (Directories())
        {
            UInt32 ilowerBound = 0;
            UInt32 iupperBound = Directories();
            SInt32 comparison = 0;
            UInt32 icurrent = 0;
            UInt32 ioffset = 1;
            while (ioffset)
            {
                ioffset = (iupperBound - ilowerBound) >> 1;
                icurrent = ilowerBound + ioffset;
                comparison = hash->Compare(
                    &pDirectories[icurrent].hash);
                if (comparison > 0)
                    ilowerBound = icurrent;
                else if (comparison < 0)
                    iupperBound = icurrent;
                else
                    break;
            }
            if (!comparison)
            {
                ariDirectoryIndex = icurrent;
                this->iLastDirectoryIndex = icurrent;
                bfound = true;
                if (apFileName && ArchiveManager::bCheckRuntimeCollisions.uValue.b &&
                    QDirStrings())
                {
                    char pdirectoryName[260];
                    _splitpath(apFileName, 0, pdirectoryName, 0, 0);
                    char* pdirectoryString = GetDirectoryString(icurrent);
                    if (_stricmp(pdirectoryString, pdirectoryName) != 0)
                    {
                        Warning("HashMap Collision between %s and %s",
                            pdirectoryString, pdirectoryName);
                        bfound = false;
                    }
                }
            }
        }
    }
    return bfound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042D000 XB1.2.1 0x82144078 PC1.2 0x0042CDA0 PC1.1 0x0042B880 PC1.0 0x0042B8F0 XB1.0 ?.
bool Archive::FindFileInDirectory(UInt32 aiDirectoryIndex,
    BSHash& arFileNameHash, UInt32& ariFileIndex, const char* apFileName,
    bool abSkipSecondaryArchiveCheck)
{
    if (GetDisabled())
        return false;

    bool bfound = false;
    BSDirectoryEntry& pdirectory = pDirectories[aiDirectoryIndex];
    UInt32 itempLastFileIndex = iLastFileIndex;
    if (itempLastFileIndex < pdirectory.Files())
    {
        BSFileEntry* pfile = pdirectory.GetAt(itempLastFileIndex);
        if (CheckValidFile(pfile, abSkipSecondaryArchiveCheck) &&
            arFileNameHash.Compare(&pfile->hash) == 0)
        {
            if (!CheckInvalidateFile(pfile, apFileName))
            {
                ariFileIndex = itempLastFileIndex;
                bfound = true;
            }
            else
                return false;
        }
    }

    if (!bfound && pdirectory.Files())
    {
        BSFileEntry* pfile = 0;
        UInt32 ilowerBound = 0;
        UInt32 iupperBound = pdirectory.Files();
        UInt32 icurrent = 0;
        UInt32 ioffset = 1;
        SInt32 icompare = 0;
        while (ioffset)
        {
            ioffset = (iupperBound - ilowerBound) >> 1;
            icurrent = ilowerBound + ioffset;
            pfile = pdirectory.GetAt(icurrent);
            icompare = arFileNameHash.Compare(&pfile->hash);
            if (icompare > 0)
                ilowerBound = icurrent;
            else if (icompare < 0)
                iupperBound = icurrent;
            else
                break;
        }
        if (icompare == 0 && CheckValidFile(pfile, abSkipSecondaryArchiveCheck) &&
            !CheckInvalidateFile(pfile, apFileName))
        {
            ariFileIndex = icurrent;
            this->iLastFileIndex = icurrent;
            bfound = true;
            if (apFileName && ArchiveManager::bCheckRuntimeCollisions.uValue.b &&
                QFileStrings())
            {
                char pfileName[260];
                _splitpath(apFileName, 0, 0, pfileName, 0);
                char* pfileString = GetFileString(aiDirectoryIndex, icurrent);
                if (_stricmp(pfileString, pfileName) != 0)
                {
                    Warning("HashMap Collision between %s and %s",
                        pfileString, pfileName);
                    bfound = false;
                }
            }
        }
    }
    return bfound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042E2D0 XB1.2.1 0x821445F0 PC1.2 0x0042E030 PC1.1 0x0042C440 PC1.0 0x0042C4B0 XB1.0 ?.
UInt32 Archive::FindNewerAndInvalidate()
{
    UInt32 inumInvalidated = 0;
    if (!ArchiveManager::pInvalidateDirectoryHashes &&
        !ArchiveManager::pInvalidateFileNameHashes)
    {
        return 0;
    }

    if (QDirStrings() && QFileStrings())
    {
        for (UInt32 i = 0;
            i < iDirectories; ++i)
        {
            BSDirectoryEntry& pdirectory =
                pDirectories[i];
            bool invalidateDirectory = false;
            if (ArchiveManager::pInvalidateDirectoryHashes)
            {
                for (UInt32 j = 0;
                    j < ArchiveManager::pInvalidateDirectoryHashes->m_usSize;
                    ++j)
                {
                    BSHash* hash = reinterpret_cast<
                        BSHash*>(
                        ArchiveManager::pInvalidateDirectoryHashes->m_pBase[j]);
                    if (hash->Compare(&pdirectory.hash) == 0)
                    {
                        invalidateDirectory = true;
                        break;
                    }
                }
            }

            if (invalidateDirectory)
            {
                for (UInt32 k = 0;
                    k < pdirectory.iFiles; ++k)
                {
                    BSFileEntry& pfile = pdirectory.pFiles[k];
                    pfile.iOffset &= 0x80000000;
                }
                inumInvalidated += pdirectory.iFiles;
                continue;
            }

            char pdirectoryName[260];
            strcpy(pdirectoryName, "Data\\");
            strcat(pdirectoryName, GetDirectoryString(i));
#ifdef VIBLIVION
            if (port::AccessReadFile(pdirectoryName, 0) == -1)
#else
            if (_access(pdirectoryName, 0) == -1)
#endif
                continue;

            for (UInt32 k = 0; k < pdirectory.iFiles;
                ++k)
            {
                BSFileEntry& pfile = pdirectory.pFiles[k];
                bool invalidateFile = false;
                if (ArchiveManager::pInvalidateFileNameHashes)
                {
                    for (UInt32 j = 0;
                        j < ArchiveManager::pInvalidateFileNameHashes->m_usSize;
                        ++j)
                    {
                        BSHash* hash = reinterpret_cast<
                            BSHash*>(
                            ArchiveManager::pInvalidateFileNameHashes->m_pBase[j]);
                        if (hash->Compare(&pfile.hash) == 0)
                        {
                            invalidateFile = true;
                            break;
                        }
                    }
                }
                if (invalidateFile)
                {
                    pfile.iOffset &= 0x80000000;
                    ++inumInvalidated;
                }
            }
        }
    }
    else
    {
        Warning(
            "bInvalidateOlderFiles is true in the INI file, but the archive "
            "doesn't have directory or file strings.  This is going to be "
            "really really slow.");
        WIN32_FIND_DATAA findData;
#ifdef VIBLIVION
        HANDLE handle = port::FindFirstFileModA(pFileName, &findData);
#else
        HANDLE handle = FindFirstFileA(pFileName, &findData);
#endif
        if (handle == INVALID_HANDLE_VALUE)
        {
            Warning("Could not find Archive %s to get file time.",
                this->pFileName);
        }
        else
        {
#ifdef VIBLIVION
            port::FindCloseMod(handle);
#else
            FindClose(handle);
#endif
            // Only an archive that answered the find has a file time to compare against; on the branch above the
            // walker would be handed an uninitialized one.
            InvalidateOlderFilesByPath(sLocalMasterPath.uValue.str, "",
                &findData.ftLastWriteTime);
        }
    }
    return inumInvalidated;
}

#ifdef VIBLIVION
// Whether a name in the walk below comes from a mod folder. Such a file replaces the archive's copy whatever its
// time stamp: the listing the walk runs on already hides the game's own copy of a name a mod supplies.
static bool FileInModLayer(const char* apBasePath, const char* apPath, const char* apName)
{
    if (!port::HasModLayers())
        return false;
    char preload[260];
    strcpy(preload, apBasePath);
    strcat(preload, apPath);
    strcat(preload, apName);
    return port::IsModLayerFile(preload);
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042D2A0 XB1.2.1 0x82144890 PC1.2 0x0042D040 PC1.1 0x0042BB20 PC1.0 0x0042BB90 XB1.0 ?.
UInt32 Archive::InvalidateOlderFilesByPath(const char* apBasePath,
    const char* apPath, FILETIME* apArchiveTime)
{
    SInt32 bcontinue = 0;
    char ppath[260];
    strcpy(ppath, apBasePath);
    strcat(ppath, apPath);
    strcat(ppath, "*.*");

    WIN32_FIND_DATAA findData;
#ifdef VIBLIVION
    HANDLE handle = port::FindFirstFileModA(ppath, &findData);
#else
    HANDLE handle = FindFirstFileA(ppath, &findData);
#endif
    if (handle == INVALID_HANDLE_VALUE)
        return 0;

    char hashPath[260];
    strcpy(hashPath, apPath);
    UInt8 clength = static_cast<UInt8>(strlen(hashPath));
    if (clength > 1)
        hashPath[clength - 1] = 0;

    BSHash directoryHash(hashPath, BSHash::HASH_NORMAL);
    UInt32 idirectoryIndex;
    bool bdirectoryFound = false;
    if (FindDirectory(directoryHash, idirectoryIndex, 0))
        bdirectoryFound = true;
    do
    {
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
            findData.cFileName[0] != '.')
        {
            strcpy(ppath, apPath);
            strcat(ppath, findData.cFileName);
            strcat(ppath, "\\");
            bcontinue += InvalidateOlderFilesByPath(apBasePath,
                ppath, apArchiveTime);
        }
        else if (bdirectoryFound &&
#ifdef VIBLIVION
            (FileInModLayer(apBasePath, apPath, findData.cFileName) ||
                CompareFileTime(&findData.ftLastWriteTime, apArchiveTime) > 0))
#else
            CompareFileTime(&findData.ftLastWriteTime, apArchiveTime) > 0)
#endif
        {
            BSHash filenameHash(findData.cFileName, BSHash::HASH_FILENAME);
            if (InvalidateFile(idirectoryIndex, filenameHash, 0))
                ++bcontinue;
        }
    }
#ifdef VIBLIVION
    while (port::FindNextFileModA(handle, &findData));
    port::FindCloseMod(handle);
#else
    while (FindNextFileA(handle, &findData));
    FindClose(handle);
#endif
    return bcontinue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042E590 XB1.2.1 0x82144B88 PC1.2 0x0042E2F0 PC1.1 0x0042D830 PC1.0 0x0042D8E0 XB1.0 ?.
void Archive::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSFile::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString("Archive"));
    UInt32 uiVersion = iVersion;
    apStrings->Add(NiGetViewerString("uiVersion", uiVersion));
    UInt32 uiDirectoryCount = iDirectories;
    apStrings->Add(NiGetViewerString("uiDirectoryCount", uiDirectoryCount));
    UInt32 uiFileCount = iFiles;
    apStrings->Add(NiGetViewerString("uiFileCount", uiFileCount));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C3E0 XB1.2.1 0x821454F0 PC1.2 0x0042C180 PC1.1 0x0042A8B0 PC1.0 0x0042A9F0 XB1.0 ?.
UInt32 ArchiveFile::ReadFromArchive(void* apReadBuffer, UInt32 aiByteCount, SInt32 aiOffset)
{
    UInt32 absolutePosition = iArchiveOffset + iTrueFilePos + aiOffset;
    CriticalSectionEnter();

    UInt32 iarchivePos = this->pArchive->Tell();
    SInt32 iarchiveSeek = absolutePosition - iarchivePos;
    if (iarchiveSeek)
        this->pArchive->NiFile::Seek(iarchiveSeek, NiFile::ms_iSeekCur);

    if (this->iTrueFilePos + aiOffset + aiByteCount > iFileSize)
        aiByteCount = this->iFileSize - iTrueFilePos - aiOffset;
    UInt32 ibytesRead = DiskRead(apReadBuffer, aiByteCount);
    this->pArchive->SetTruePosition(absolutePosition + ibytesRead);

    CriticalSectionLeave();
    return ibytesRead;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C560 XB1.2.1 0x821457B8 PC1.2 0x0042C300 PC1.1 0x0042AA50 PC1.0 0x0042AB90 XB1.0 ?.
UInt32 ArchiveFile::Read(BSStringT<wchar_t>& arString, UInt32 aiMaxLength)
{
    CriticalSectionEnter();

    UInt32 position = iAuxTrueFilePos;
    if (position == 0xFFFFFFFF)
        position = iTrueFilePos;
    UInt32 absolutePosition = iArchiveOffset + position;
    UInt32 iarchivePos = pArchive->iAuxTrueFilePos;
    if (iarchivePos == 0xFFFFFFFF)
        iarchivePos = pArchive->QTrueFilePos();
    if (iarchivePos != absolutePosition)
        pArchive->Seek(absolutePosition, 0);

    UInt32 ibytesRead = pArchive->Read(arString, iFileSize);
    this->iTrueFilePos += ibytesRead;
    CriticalSectionLeave();
    return ibytesRead;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042C600 XB1.2.1 0x82145888 PC1.2 0x0042C3A0 PC1.1 0x0042AAF0 PC1.0 0x0042AC30 XB1.0 ?.
UInt32 ArchiveFile::Read(BSStringT<char>& arString, UInt32 aiMaxLength)
{
    CriticalSectionEnter();

    UInt32 position = iAuxTrueFilePos;
    if (position == 0xFFFFFFFF)
        position = iTrueFilePos;
    UInt32 absolutePosition = iArchiveOffset + position;
    UInt32 iarchivePos = pArchive->iAuxTrueFilePos;
    if (iarchivePos == 0xFFFFFFFF)
        iarchivePos = pArchive->QTrueFilePos();
    if (iarchivePos != absolutePosition)
        pArchive->Seek(absolutePosition, 0);

    UInt32 ibytesRead = pArchive->Read(arString, iFileSize);
    this->iTrueFilePos += ibytesRead;
    CriticalSectionLeave();
    return ibytesRead;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042E6C0 XB1.2.1 0x82145978 PC1.2 0x0042E420 PC1.1 0x0042D960 PC1.0 0x0042DA10 XB1.0 ?.
void ArchiveFile::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSFile::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString("ArchiveFile"));
    apStrings->Add(NiGetViewerString("From", pArchive->FileName()));
    apStrings->Add(NiGetViewerString("Offset", iArchiveOffset));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042E7F0 XB1.2.1 0x82145E50 PC1.2 0x0042E550 PC1.1 0x0042DA50 PC1.0 0x0042DB00 XB1.0 ?.
void CompressedArchiveFile::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    ArchiveFile::GetViewerStrings(apStrings);
}

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009DA9B0 XB1.2.1 ? PC1.2 0x009DA6D0 PC1.1 0x0099D0D0 PC1.0 0x0099AB90 XB1.0 ?.
// DEST PC1.2.1 0x00A17A10 XB1.2.1 ? PC1.2 0x00A17730 PC1.1 0x009EFC00 PC1.0 0x009DE5B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04430 XB1.2.1 ? PC1.2 0x00B04430 PC1.1 0x00AEBBA8 PC1.0 0x00AD5D18 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);

// INIT PC1.2.1 0x009DAA10 XB1.2.1 ? PC1.2 0x009DA730 PC1.1 0x0099D0F0 PC1.0 0x0099ABB0 XB1.0 ?.
// DEST PC1.2.1 0x00A17A40 XB1.2.1 ? PC1.2 0x00A17760 PC1.1 0x009EFC10 PC1.0 0x009DE5C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04438 XB1.2.1 ? PC1.2 0x00B04438 PC1.1 0x00AEBBA0 PC1.0 0x00AD5D20 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);

// INIT PC1.2.1 0x009DAA70 XB1.2.1 ? PC1.2 0x009DA790 PC1.1 0x0099D110 PC1.0 0x0099ABD0 XB1.0 ?.
// DEST PC1.2.1 0x00A17A70 XB1.2.1 ? PC1.2 0x00A17790 PC1.1 0x009EFC20 PC1.0 0x009DE5D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04440 XB1.2.1 ? PC1.2 0x00B04440 PC1.1 0x00AEBB68 PC1.0 0x00AD5D08 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);

// INIT PC1.2.1 0x009DAAD0 XB1.2.1 ? PC1.2 0x009DA7F0 PC1.1 0x0099D130 PC1.0 0x0099ABF0 XB1.0 ?.
// DEST PC1.2.1 0x00A17AA0 XB1.2.1 ? PC1.2 0x00A177C0 PC1.1 0x009EFC30 PC1.0 0x009DE5E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04448 XB1.2.1 0x82A700AC PC1.2 0x00B04448 PC1.1 0x00AEBB60 PC1.0 0x00AD5D28 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);

// INIT PC1.2.1 0x009DAB30 XB1.2.1 ? PC1.2 0x009DA850 PC1.1 0x0099D150 PC1.0 0x0099AC10 XB1.0 ?.
// DEST PC1.2.1 0x00A17AD0 XB1.2.1 ? PC1.2 0x00A177F0 PC1.1 0x009EFC40 PC1.0 0x009DE5F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04450 XB1.2.1 ? PC1.2 0x00B04450 PC1.1 0x00AEBBE4 PC1.0 0x00AD5D40 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");

// INIT PC1.2.1 0x009DAB90 XB1.2.1 ? PC1.2 0x009DA8B0 PC1.1 0x0099D170 PC1.0 0x0099AC30 XB1.0 ?.
// DEST PC1.2.1 0x00A17B00 XB1.2.1 ? PC1.2 0x00A17820 PC1.1 0x009EFC50 PC1.0 0x009DE600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04458 XB1.2.1 ? PC1.2 0x00B04458 PC1.1 0x00AEBB94 PC1.0 0x00AD5D38 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::sMasterArchiveList("sArchiveList:Archive", "Oblivion - Meshes.bsa, Oblivion - Textures - Compressed.bsa, Oblivion - Sounds.bsa, Oblivion - Voices1.bsa, Oblivion - Voices2.bsa, Oblivion - Misc.bsa");

// INIT PC1.2.1 0x009DABF0 XB1.2.1 ? PC1.2 0x009DA910 PC1.1 0x0099D190 PC1.0 0x0099AC50 XB1.0 ?.
// DEST PC1.2.1 0x00A17B30 XB1.2.1 ? PC1.2 0x00A17850 PC1.1 0x009EFC60 PC1.0 0x009DE610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04460 XB1.2.1 ? PC1.2 0x00B04460 PC1.1 0x00AEBBC8 PC1.0 0x00AD5D30 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", true);

// GLOBAL PC1.2.1 0x00B338E0 XB1.2.1 0x82AF11D0 PC1.2 0x00B338E0 PC1.1 0x00AEBB08 PC1.0 0x00AD5CB0 XB1.0 ?. Name src: OR PDB
BSSimpleList<Archive*>* ArchiveManager::pArchiveList;

// GLOBAL PC1.2.1 0x00B338E4 XB1.2.1 ? PC1.2 0x00B338E4 PC1.1 0x00AEBB0C PC1.0 0x00AD5CB4 XB1.0 ?. Name src: OR PDB
Archive* ArchiveManager::pLastArchive;

// GLOBAL PC1.2.1 0x00B338E8 XB1.2.1 ? PC1.2 0x00B338E8 PC1.1 0x00AEBB10 PC1.0 0x00AD5CB8 XB1.0 ?. Name src: OR PDB
Archive* ArchiveManager::pMasterArchives[2][9];

// GLOBAL PC1.2.1 0x00B33930 XB1.2.1 ? PC1.2 0x00B33930 PC1.1 0x00AEBB58 PC1.0 0x00AD5D00 XB1.0 ?. Name src: OR PDB
NiTArray<BSHash*>* ArchiveManager::pInvalidateFileNameHashes;

// GLOBAL PC1.2.1 0x00B33934 XB1.2.1 ? PC1.2 0x00B33934 PC1.1 0x00AEBB5C PC1.0 0x00AD5D04 XB1.0 ?. Name src: OR PDB
NiTArray<BSHash*>* ArchiveManager::pInvalidateDirectoryHashes;

// INIT PC1.2.1 0x009DA950 XB1.2.1 ? PC1.2 0x009DA670 PC1.1 0x0099D0B0 PC1.0 0x0099AB70 XB1.0 ?.
// DEST PC1.2.1 0x00A179E0 XB1.2.1 ? PC1.2 0x00A17700 PC1.1 0x009EFBF0 PC1.0 0x009DE5A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B04428 XB1.2.1 ? PC1.2 0x00B04428 PC1.1 0x00AEBBC0 PC1.0 0x00AD5D10 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ArchiveManager::bUseArchives("bUseArchives:Archive", true);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042E8E0 XB1.2.1 0x82142100 PC1.2 0x0042E640 PC1.1 0x0042DBA0 PC1.0 0x0042DC50 XB1.0 ?.
ArchiveFile* ArchiveManager::GetFile(const char* apFileName, UInt32 aiBufferSize,
    ARCHIVE_TYPE aeArchiveType)
{
    const char* relativePath = apFileName;
    UInt32 idirectoryIndex = 0;
    UInt32 ifileIndex = 0;
    relativePath = ArchiveManager::TrimFileName(relativePath);
    if (aeArchiveType == 0xFFFF)
    {
        aeArchiveType = GetArchiveTypeFromFileName(relativePath);
    }

    BSHash directoryHash;
    BSHash filenameHash;
    BSHash::MakeDirAndFile(relativePath, directoryHash, filenameHash);

    Archive* ptempLastArchive = ArchiveManager::pLastArchive;
    if (ptempLastArchive &&
        (static_cast<UInt16>(aeArchiveType) &
            static_cast<UInt16>(ptempLastArchive->iArchiveType)) &&
        ptempLastArchive->FindFile(directoryHash, filenameHash, idirectoryIndex,
            ifileIndex, relativePath))
    {
        return ptempLastArchive->GetFile(idirectoryIndex, ifileIndex, aiBufferSize,
            relativePath);
    }

    for (BSSimpleList<Archive*>* plist = ArchiveManager::pArchiveList;
        plist; plist = plist->m_pkNext)
    {
        Archive* parchive = plist->m_item;
        if (parchive && parchive != ptempLastArchive &&
            (static_cast<UInt16>(aeArchiveType) &
                static_cast<UInt16>(parchive->iArchiveType)) &&
            parchive->FindFile(directoryHash, filenameHash, idirectoryIndex,
                ifileIndex, relativePath))
        {
            ArchiveManager::pLastArchive = parchive;
            return parchive->GetFile(idirectoryIndex, ifileIndex, aiBufferSize,
                relativePath);
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSDirectoryEntry* Archive::GetDirectory(UInt32 aiIndex)
{
    return &pDirectories[aiIndex];
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool Archive::GetHasDirectoryStrings()
{
    return (cArchiveFlags & 0x10) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool Archive::GetSecondary()
{
    return (cArchiveFlags & 0x8) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Archive::IncrementOpenFileCount()
{
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(&iOpenFileCount));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Archive::SetHasDirectoryStrings(bool abSet)
{
    if (abSet) cArchiveFlags |= 0x10;
    else cArchiveFlags &= ~0x10;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Archive::SetHasFileStrings(bool abSet)
{
    if (abSet) cArchiveFlags |= 0x20;
    else cArchiveFlags &= ~0x20;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Archive::SetSecondary(bool abSet)
{
    if (abSet) cArchiveFlags |= 0x8;
    else cArchiveFlags &= ~0x8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 ArchiveManager::GetArchiveFileBufferSize()
{
    return iArchiveFileBufferSize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Archive* ArchiveManager::GetMasterArchive(ARCHIVE_TYPE_INDEX aeTypeIndex, UInt32 aiIndex)
{
    return pMasterArchives[aiIndex][aeTypeIndex];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void ArchiveManager::SetMasterArchive(Archive* apArchive, ARCHIVE_TYPE_INDEX aeTypeIndex, UInt32 aiIndex)
{
    pMasterArchives[aiIndex][aeTypeIndex] = apArchive;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchive::QCompressed()
{
    return ((oFlags.iFlag >> 2) & 1) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchive::QDirStrings()
{
    return (oFlags.iFlag & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchive::QFileStrings()
{
    return ((oFlags.iFlag >> 1) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchive::QRetainDirectoryNames()
{
    return ((oFlags.iFlag >> 3) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchive::QRetainFileNameOffsets()
{
    return ((oFlags.iFlag >> 5) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchive::QRetainFileNames()
{
    return ((oFlags.iFlag >> 4) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchive::QRetainStringsDuringStartup()
{
    UInt8 bits = static_cast<UInt8>(oFlags.iFlag >> 7);
    return bits & 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt16 BSArchiveHeader::CheckArchiveType(ARCHIVE_TYPE aeType)
{
    return iArchiveType & aeType;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSArchiveHeader::CheckTag(UInt32 auiTag)
{
    return iTag == auiTag;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 BSArchiveHeader::Directories()
{
    return iDirectories;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 BSArchiveHeader::DirectoryNamesLength()
{
    return iDirectoryNamesLength;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 BSArchiveHeader::FileNamesLength()
{
    return iFileNamesLength;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSDirectoryEntry::SetFileArrayPointer(BSFileEntry* files)
{
    pFiles = files;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFileEntry::GetCheckedFileFlag()
{
    return (UInt8)(iSize >> 31) & 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFileEntry::GetCompressionFlag()
{
    return ((iSize >> 30) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFileEntry::GetSecondaryArchiveFlag()
{
    return (iOffset >> 31) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042BD70 XB1.2.1 ? PC1.2 0x0042BB10 PC1.1 0x0042B010 PC1.0 0x0042B080 XB1.0 ?.
bool Archive::QLoadStrings()
{
    return ArchiveManager::bInvalidateOlderFiles.uValue.b || ArchiveManager::bCheckRuntimeCollisions.uValue.b
        || QRetainStringsDuringStartup() || QRetainDirectoryStringTable()
        || QRetainFilenameStringTable() || QRetainFilenameOffsetTable();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042C910 XB1.2.1 0x821465F8 PC1.2 0x0042C6B0 PC1.1 0x0042BEA0 PC1.0 0x0042BF10 XB1.0 ?.
void Archive::DecrementOpenFileCount()
{
    InterlockedDecrement(reinterpret_cast<volatile LONG*>(&iOpenFileCount));
    if (cArchiveFlags & ARCHIVE_FLAG_DELETED)
    {
        CriticalSectionEnter("Archive: CheckDelete()");
        if (!iOpenFileCount)
        {
            ArchiveManager::RemoveArchive(this);
            bDeleteThis = true;
        }
        CriticalSectionLeave();
    }
    CheckDelete();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042BC10 XB1.2.1 ? PC1.2 0x0042B9B0 PC1.1 0x0042A290 PC1.0 0x0042A3E0 XB1.0 ?.
SInt32 BSHash::Compare(BSHash* apHash)
{
    if (Hash() < apHash->Hash())
        return -1;
    if (Hash() > apHash->Hash())
        return 1;
    return 0;
}

// Kept out of BSArchive.cpp: retail callers reload this after each call.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042BD30 XB1.2.1 ? PC1.2 0x0042BAD0 PC1.1 0x0042AFD0 PC1.0 0x0042B040 XB1.0 ?.
inline bool Archive::QRetainFilenameStringTable()
{
    return CheckRetain(QRetainFileNames(), ArchiveManager::iRetainFilenameStringTable.uValue.i);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042BD50 XB1.2.1 ? PC1.2 0x0042BAF0 PC1.1 0x0042AFF0 PC1.0 0x0042B060 XB1.0 ?.
inline bool Archive::QRetainFilenameOffsetTable()
{
    return CheckRetain(QRetainFileNameOffsets(), ArchiveManager::iRetainFilenameOffsetTable.uValue.i);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042E800 XB1.2.1 0x82142060 PC1.2 0x0042E560 PC1.1 0x0042CB90 PC1.0 0x0042CC40 XB1.0 ?.
bool ArchiveManager::InvalidateFile(const char* apFileName)
{
    if (!ArchiveManager::pArchiveList)
        return false;
    const char* relativePath = ArchiveManager::TrimFileName(apFileName);

    BSHash directoryHash;
    BSHash filenameHash;
    BSHash::MakeDirAndFile(relativePath, directoryHash, filenameHash);
    for (BSSimpleList<Archive*>* node = ArchiveManager::pArchiveList; node;
        node = node->m_pkNext)
    {
        Archive* archive = node->m_item;
        if (archive && archive->InvalidateFile(directoryHash, filenameHash, 0))
            return true;
    }
    return false;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0042A3D0 PC1.0 0x0042A520 XB1.0 ?.

// FUNCTION PC1.2.1 0x0042BB60 XB1.2.1 0x825A9C00 PC1.2 0x0042B970 PC1.1 0x0042AEA0 PC1.0 0x0042AFE0 XB1.0 ?.
template class NiTArray<BSHash * >;
