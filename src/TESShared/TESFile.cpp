// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFile.cpp).
#include "BSShared/BSAssert.h"
#include <errno.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <malloc.h>
#ifdef VIBLIVION
#include "Port/FindOverlay.h"
#include <mutex>
#include <vector>
#endif
#include "Oblivion/AI/PlayerCharacter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/Magic/MagicSystem.h"
#include <windows.h>
#include "BSShared/BSArchive.h"
#include "Oblivion/Misc/Main.h"

#ifndef __clang__   // folded in LinkFixes.cpp; clang instantiates the primary
template <>
void BSSimpleList<FORM_GROUP*>::AddHead(FORM_GROUP* item);
#endif
#ifdef XENON
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <>
void BSSimpleList<FORM_GROUP*>::AddHead(FORM_GROUP* item)
{
    if (!item)
        return;
    if (m_item)
    {
        BSSimpleList<FORM_GROUP*>* pkTmp = new BSSimpleList<FORM_GROUP*>(m_item);
        pkTmp->m_pkNext = m_pkNext;
        m_pkNext = pkTmp;
        m_item = item;
    }
    else
        m_item = item;
}
#endif

// GLOBAL PC1.2.1 0x00B055CC XB1.2.1 ? PC1.2 0x00B055CC PC1.1 0x00AC71B4 PC1.0 0x00AB1BBC XB1.0 ?. Name src: OR PDB
UInt32 uiTESBufferSize = 10240;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FBB0 XB1.2.1 0x82172A80 PC1.2 0x0044FD90 PC1.1 0x0044A790 PC1.0 0x0044A910 XB1.0 ?.
void TESFile::ChangeBufferSize(SInt32 aiNewSize)
{
#ifdef XENON
    // negative sizes pick a preset, falling back to the next smaller one when the file can't grow
    switch (aiNewSize)
    {
    case -3:
        m_uiBufferAllocSize = 0x1400000;
        if (m_pFile->ChangeBufferSize(m_uiBufferAllocSize))
            return;
    case -2:
        m_uiBufferAllocSize = 0x10000;
        if (m_pFile->ChangeBufferSize(m_uiBufferAllocSize))
            return;
    case -1:
        if (strstr(m_Filename, "esm"))
        {
            if (!_strnicmp(m_Path, "cache:\\", 7))
                m_uiBufferAllocSize = 0x4000;
            else
                m_uiBufferAllocSize = 0x10000;
        }
        else
            m_uiBufferAllocSize = uiTESBufferSize;
        if (m_pFile->ChangeBufferSize(m_uiBufferAllocSize))
            return;
    default:
        m_uiBufferAllocSize = aiNewSize;
        m_pFile->ChangeBufferSize(aiNewSize);
    }
#else
    m_uiBufferAllocSize = uiTESBufferSize;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00738500 XB1.2.1 ? PC1.2 F0x00694900 PC1.1 0x0044A7A0 PC1.0 F0x00772FC0 XB1.0 ?.
bool TESFile::AddAuxBuffer(UInt32 aiMinIndex, UInt32 aiMaxIndex)
{
#ifdef XENON
    // only the Xbox keeps an aux buffer for the form being read
    return m_pFile->AddAuxBuffer(aiMinIndex, aiMaxIndex);
#else
    return true;
#endif
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82172B70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESFile::ReopenFromDisc()
{
    // files inside a content package stay where they are
    if (m_pFile && m_pFile->GetDevice())
    {
        bCached = false;
        bInFileCache = false;
        return;
    }

    char* pName = strstr(m_pFile->pFileName, "\\");
    if (pName)
        pName++;
    char szCachePath[0x110];
    sprintf(szCachePath, "cache:\\%s", pName);
    char szPath[0x110];
    sprintf(szPath, "%s", m_Path + 3);
    sprintf(m_Path, "cache:\\%s", szPath);

    // keep the aux buffer of the form being read across the reopen
    bool bAuxBufferActive = m_pFile->bAuxBufferActive;
    char* pAuxBuffer = m_pFile->m_pAuxBuffer;
    SInt32 iAuxTrueFilePos = m_pFile->iAuxTrueFilePos;
    UInt32 iAuxBufferMinIndex = m_pFile->iAuxBufferMinIndex;
    UInt32 iAuxBufferMaxIndex = m_pFile->iAuxBufferMaxIndex;
    m_pFile->Close();
    m_pFile = new BSFile(szCachePath, NiFile::READ_ONLY, m_uiBufferAllocSize, false, 0);
    m_pFile->bUseAuxBuffer = true;
    if (m_pFile)
        m_pFile->Open(false, false);
    m_pFile->m_pAuxBuffer = pAuxBuffer;
    m_pFile->iAuxTrueFilePos = iAuxTrueFilePos;
    m_pFile->iAuxBufferMinIndex = iAuxBufferMinIndex;
    m_pFile->iAuxBufferMaxIndex = iAuxBufferMaxIndex;
    m_pFile->bAuxBufferActive = bAuxBufferActive;
    bInFileCache = false;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004510E0 XB1.2.1 ? PC1.2 0x004512A0 PC1.1 0x0044BBE0 PC1.0 0x0044BCF0 XB1.0 ?.
#ifndef XENON
template <class T> bool TESFile::GetChunkData(T& apData)
{
    return GetChunkData(&apData, sizeof(T));
}

template bool TESFile::GetChunkData<UInt32>(UInt32& apData);
template bool TESFile::GetChunkData<SInt32>(SInt32& apData);
template bool TESFile::GetChunkData<float>(float& apData);
template bool TESFile::GetChunkData<UInt16>(UInt16& apData);
template bool TESFile::GetChunkData<SInt16>(SInt16& apData);
template bool TESFile::GetChunkData<MagicSystem::EffectID>(MagicSystem::EffectID& apData);
#endif

// FUNCTION PC1.2.1 F0x004510E0 XB1.2.1 ? PC1.2 F0x004512A0 PC1.1 F0x0044BBE0 PC1.0 F0x0044BCF0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x004510E0 XB1.2.1 ? PC1.2 F0x004512A0 PC1.1 F0x0044BBE0 PC1.0 F0x0044BCF0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x004510E0 XB1.2.1 ? PC1.2 F0x004512A0 PC1.1 F0x0044BBE0 PC1.0 F0x0044BCF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004510F0 XB1.2.1 ? PC1.2 0x004512B0 PC1.1 0x0044BBF0 PC1.0 0x0044BD00 XB1.0 ?.
// FUNCTION PC1.2.1 F0x004510F0 XB1.2.1 ? PC1.2 F0x004512B0 PC1.1 F0x0044BBF0 PC1.0 F0x0044BD00 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0044FA70 XB1.2.1 ? PC1.2 0x0044FC50 PC1.1 0x0044A5B0 PC1.0 0x0044A720 XB1.0 ?.
void TESFile::GetLastWriteTime(SYSTEMTIME* ptime)
{
    FILETIME tmptime;
    FileTimeToLocalFileTime(&m_FileInfo.ftLastWriteTime, &tmptime);
    FileTimeToSystemTime(&tmptime, ptime);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FD60 XB1.2.1 ? PC1.2 0x0044FF40 PC1.1 0x0044A5E0 PC1.0 0x0044A750 XB1.0 ?.
TESFile* TESFile::GetIndexFile(UInt32 index)
{
    if (index <= iMasterCount)
    {
        if (!index)
            return this;
        if (!m_pMasterPtrs)
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESFile.cpp", 1116);
            return 0;
        }
        return m_pMasterPtrs[index - 1];
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0044FD90 XB1.2.1 ? PC1.2 0x0044FF70 PC1.1 0x0044A940 PC1.0 0x0044AAB0 XB1.0 ?.
char* TESFile::GetIndexName(UInt32 index)
{
    BSSimpleList<char*>* pList = &listMasters;
    if (!pList->m_item)
        return 0;
    for (UInt32 count = 1; count < index; count++)
    {
        pList = pList->m_pkNext;
        if (!pList)
            return 0;
    }
    return pList->m_item;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FF50 XB1.2.1 ? PC1.2 0x00450130 PC1.1 0x0044AC80 PC1.0 0x0044ADF0 XB1.0 ?.
void TESFile::OpenGroup(FORM* apGroupData)
{
    if (apGroupData)
    {
        FORM_GROUP* entry = new FORM_GROUP;
        m_grouplist.AddHead(entry);
        entry->GroupData = *apGroupData;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FFA0 XB1.2.1 ? PC1.2 0x00450180 PC1.1 0x0044ACD0 PC1.0 0x0044AE40 XB1.0 ?.
void TESFile::CloseGroup()
{
    FORM_GROUP* entry = m_grouplist.m_item;
    if (entry)
    {
        m_grouplist.RemoveHead();
        delete entry;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FAA0 XB1.2.1 ? PC1.2 0x0044FC80 PC1.1 0x0044A620 PC1.0 0x0044A7A0 XB1.0 ?.
bool TESFile::GetMaster()
{
    if (m_Flags & 1)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FAB0 XB1.2.1 ? PC1.2 0x0044FC90 PC1.1 0x0044A630 PC1.0 0x0044A7B0 XB1.0 ?.
bool TESFile::GetOptimizedFile()
{
    if (m_Flags & 0x10)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FAC0 XB1.2.1 ? PC1.2 0x0044FCA0 PC1.1 0x0044A640 PC1.0 0x0044A7C0 XB1.0 ?.
bool TESFile::GetChecked()
{
    if (m_Flags & 4)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FAD0 XB1.2.1 0x8263DA48 PC1.2 0x0044FCB0 PC1.1 0x0044A650 PC1.0 0x0044A7D0 XB1.0 ?.
void TESFile::SetChecked(bool checked)
{
    if (checked)
        m_Flags |= 4;
    else
        m_Flags &= ~0xC;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FAF0 XB1.2.1 ? PC1.2 0x0044FCD0 PC1.1 0x0044A680 PC1.0 0x0044A800 XB1.0 ?.
bool TESFile::GetActive()
{
    if (m_Flags & 8)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FB50 XB1.2.1 ? PC1.2 0x0044FD30 PC1.1 0x0044A6F0 PC1.0 0x0044A870 XB1.0 ?.
UInt8 TESFile::GetCompileIndex()
{
    return cCompileIndex;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FDD0 XB1.2.1 ? PC1.2 0x0044FFB0 PC1.1 0x0044A610 PC1.0 0x0044A790 XB1.0 ?.
UInt32 TESFile::GetMasterCount()
{
    return iMasterCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FB00 XB1.2.1 ? PC1.2 0x0044FCE0 PC1.1 0x0044A690 PC1.0 0x0044A810 XB1.0 ?.
void TESFile::SetActive(bool active)
{
    if (active)
        m_Flags |= 8;
    else
        m_Flags &= ~8;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FB20 XB1.2.1 ? PC1.2 0x0044FD00 PC1.1 0x0044A6C0 PC1.0 0x0044A840 XB1.0 ?.
void TESFile::SetCompileIndex(UInt8 acIndex)
{
    fileHeaderInfo.iNextFormID = (fileHeaderInfo.iNextFormID & 0xFFFFFF) | (acIndex << 24);
    cCompileIndex = acIndex;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FB60 XB1.2.1 0x82172478 PC1.2 0x0044FD40 PC1.1 0x0044A700 PC1.0 0x0044A880 XB1.0 ?.
void TESFile::FreeDecompressedBuffer()
{
    if (pDecompressedFormBuffer)
    {
        g_formHeap.FreeIfNotNull(pDecompressedFormBuffer);
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
}

// Whether warnings are shown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00450250 XB1.2.1 ? PC1.2 0x00450410 PC1.1 0x0044B080 PC1.0 0x0044B240 XB1.0 ?.
void TESFile::EndGroup()
{
    FORM_GROUP* pgroup = m_grouplist.m_item;
    if (!pgroup)
        return;
    BS_ASSERT_LINE(m_pFile, "C:\\Projects\\tes4\\TES Shared\\TESFile.cpp", 2749);
    if (m_pFile)
    {
        m_pFile->Seek(0, NiFile::ms_iSeekEnd);
        UInt32 position = m_pFile->iAuxTrueFilePos;
        if (position == 0xFFFFFFFF)
            position = m_pFile->QTrueFilePos();
        pgroup->GroupData.length = position - pgroup->iGroupOffset;
        m_pFile->Seek(pgroup->iGroupOffset, NiFile::ms_iSeekSet);
        EasyWrite(pgroup, sizeof(FORM));
    }
    CloseGroup();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004504B0 XB1.2.1 0x82172418 PC1.2 0x00450670 PC1.1 0x0044AD20 PC1.0 0x0044AE90 XB1.0 ?.
bool TESFile::IsFileVersionTooHigh()
{
    bool result = false;
    if (fileHeaderInfo.fVersion > 1.0f)
    {
        result = true;
        bool saved = MessageHandler::QDisableWarningMessageBox();
        MessageHandler::SetDisableWarningMessageBox(false);
        char ptempstr[0x104];
        sprintf(ptempstr, "File %s is a higher version than this EXE can load.", m_Filename);
        Warning(ptempstr);
        MessageHandler::SetDisableWarningMessageBox(saved);
    }
    return result;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00450190 XB1.2.1 0x82171E50 PC1.2 0x00450350 PC1.1 0x0044AC20 PC1.0 0x0044AD90 XB1.0 ?.
TES_RETURN_CODE TESFile::EasyWrite(void* ptr, UInt32 count)
{
    if (ptr)
    {
        if (m_pFile->NiBinaryStream::Write(ptr, count) < count)
        {
            errno;
            m_lastError = TES_ERROR_WRITE_FAILURE;
            Warning("Write Error in TES file");
            return m_lastError;
        }
    }
    m_lastError = TES_ERROR_NONE;
    return TES_ERROR_NONE;
}


// Per-thread file copies of a TESFile, keyed by thread ID.
template <> NiTPointerMap<unsigned int, TESFile*>::~NiTPointerMap();
typedef NiTPointerMap<unsigned int, TESFile*> TESFileThreadMap;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESFileThreadMap*& GetThreadSafeFiles(TESFile* apFile)
{
    return apFile->pThreadSafeFileMap;
}

#ifdef VIBLIVION
static std::mutex s_kThreadSafeFileMutex;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00451000 XB1.2.1 0x82172748 PC1.2 0x004511C0 PC1.1 0x0044BC00 PC1.0 0x0044BD10 XB1.0 ?.
void TESFile::ClearThreadSafeFiles()
{
#ifdef VIBLIVION
    std::vector<TESFile*> kFiles;
    {
        std::lock_guard<std::mutex> kLock(s_kThreadSafeFileMutex);
        TESFileThreadMap* pMap = GetThreadSafeFiles(this);
        if (!pMap)
            return;
        void* iter = pMap->GetFirstPos();
        while (iter)
        {
            TESFile* pfile = 0;
            UInt32 iignore;
            pMap->GetNext(iter, iignore, pfile);
            if (pfile)
                kFiles.push_back(pfile);
        }
        pMap->RemoveAll();
        delete pMap;
        GetThreadSafeFiles(this) = 0;
    }
    for (TESFile* pFile : kFiles)
        delete pFile;
#else
    if (!GetThreadSafeFiles(this))
        return;
    void* iter = GetThreadSafeFiles(this)->GetFirstPos();
    while (iter)
    {
        TESFile* pfile = 0;
        UInt32 iignore;
        GetThreadSafeFiles(this)->GetNext(iter, iignore, pfile);
        TESFile* pFile = pfile;
        if (pFile)
            delete pFile;
    }
    GetThreadSafeFiles(this)->RemoveAll();
    delete GetThreadSafeFiles(this);
    GetThreadSafeFiles(this) = 0;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044FBC0 XB1.2.1 0x82170760 PC1.2 0x0044FDA0 PC1.1 0x0044A7B0 PC1.0 0x0044A920 XB1.0 ?.
void TESFile::ClearMasterLists()
{
    while (listMasters.GetItem())
    {
        delete listMasters.GetItem();
        listMasters.RemoveHead();
    }
    while (listMastersData.GetItem())
    {
        delete listMastersData.GetItem();
        listMastersData.RemoveHead();
    }
    iMasterCount = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FC70 XB1.2.1 0x82171030 PC1.2 0x0044FE50 PC1.1 0x0044A860 PC1.0 0x0044A9D0 XB1.0 ?.
bool TESFile::GenIndexTable(BSSimpleList<TESFile*>* pFileList, bool showerror)
{
    UInt32 size = iMasterCount;
    BSSimpleList<char*>* pMList = &listMasters;
    if (m_pMasterPtrs)
        delete m_pMasterPtrs;
    m_pMasterPtrs = 0;
    if (!size)
        return true;
    m_pMasterPtrs = new TESFile*[size];
    bool foundall = true;
    if (pMList)
    {
        TESFile** pfile = m_pMasterPtrs;
        for (; pMList && pMList->GetItem(); pMList = pMList->m_pkNext, pfile++)
        {
            for (BSSimpleList<TESFile*>* pFList = pFileList; pFList; )
            {
                if (!pFList->GetItem())
                    break;
                TESFile* pcheckfile = pFList->m_item;
                const char* master = pMList->m_item;
                const char* candidate = pcheckfile->m_Filename;
                if (!_stricmp(master, candidate))
                {
                    *pfile = pcheckfile;
                    break;
                }
                pFList = pFList->m_pkNext;
                if (!pFList || !pFList->GetItem())
                {
                    *pfile = 0;
                    if (showerror)
                        Warning("Missing Masterfile: %s", pMList->m_item);
                    foundall = false;
                }
            }
        }
    }
    return foundall;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0044FDE0 XB1.2.1 0x82171140 PC1.2 0x0044FFC0 PC1.1 0x0044A970 PC1.0 0x0044AAE0 XB1.0 ?.
bool TESFile::MastersChanged()
{
    BSSimpleList<char*>* pMNList = &listMasters;
    BSSimpleList<_ULARGE_INTEGER*>* pMDList = &listMastersData;
    bool filechanged = false;
    while (pMNList && pMNList->GetItem() && pMDList && pMDList->GetItem())
    {
        char message[MAX_PATH];
        WIN32_FIND_DATAA fdata;
        sprintf(message, "%s", pMNList->GetItem());
        _ULARGE_INTEGER* plargeint = pMDList->GetItem();
#ifdef VIBLIVION
        // A master supplied by a mod folder has to be measured from that folder.
        HANDLE htmp = port::FindFirstFileModA(message, &fdata);
#else
        HANDLE htmp = FindFirstFileA(message, &fdata);
#endif
        if (htmp != INVALID_HANDLE_VALUE)
        {
#ifdef VIBLIVION
            port::FindCloseMod(htmp);
#else
            FindClose(htmp);
#endif
            if (fdata.nFileSizeLow != plargeint->LowPart || fdata.nFileSizeHigh != plargeint->HighPart)
                filechanged = true;
        }
        else if (plargeint->LowPart || plargeint->HighPart)
            filechanged = true;
        pMNList = pMNList->m_pkNext;
        pMDList = pMDList->m_pkNext;
    }
    return filechanged;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004512A0 XB1.2.1 0x82171210 PC1.2 0x00451460 PC1.1 0x0044BE30 PC1.0 0x0044BF40 XB1.0 ?.
void TESFile::TESRewind(bool getform)
{
    if (m_pFile)
        m_pFile->Seek(0, NiFile::ms_iSeekSet);
    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    memset(&m_currentform, 0, sizeof(FORM));
    if (getform)
        GetTESForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0055E000 XB1.2.1 ? PC1.2 F0x004E8670 PC1.1 F0x00469F90 PC1.0 F0x006E0F60 XB1.0 ?.
// FUNCTION PC1.2.1 0x00451F80 XB1.2.1 0x82172888 PC1.2 0x00452140 PC1.1 0x0044C9D0 PC1.0 0x0044CB10 XB1.0 ?.
TESFile* TESFile::GetThreadSafeFileForThread(UInt32 aiThreadID)
{
#ifdef VIBLIVION
    std::lock_guard<std::mutex> kLock(s_kThreadSafeFileMutex);
#endif
    TESFile* pretfile = 0;
    if (GetThreadSafeFiles(this))
    {
        GetThreadSafeFiles(this)->GetAt(aiThreadID, pretfile);
        if (pretfile)
            return pretfile;
    }
    pretfile = new TESFile(m_Path, m_Filename, (NiFile::OpenMode)0);
    pretfile->SetMaster(GetMaster());
    pretfile->SetCompileIndex(cCompileIndex);
    pretfile->GenIndexTable(pDataHandler->GetFileList(), 0);
    TESFile* pRoot = this;
    while (pRoot->pThreadSafeParent)
        pRoot = (TESFile*)pRoot->pThreadSafeParent;
    pretfile->SetThreadSafeParent(pRoot);
    pretfile->OpenTES(pretfile->m_Path, pretfile->m_Filename, (NiFile::OpenMode)0, 0);
    if (!GetThreadSafeFiles(this))
        GetThreadSafeFiles(this) = new TESFileThreadMap(0x25);
    GetThreadSafeFiles(this)->SetAt(aiThreadID, pretfile);
    return pretfile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00450430 XB1.2.1 0x821720B0 PC1.2 0x004505F0 PC1.1 0x0044B270 PC1.0 0x0044B3D0 XB1.0 ?.
void TESFile::CloseAllOpenGroups()
{
    FORM_GROUP* entry;
    for (entry = m_grouplist.m_item; entry; entry = m_grouplist.m_item)
    {
        if (pDataHandler->GetSaveLoad())
        {
            EndGroup();
        }
        else if (entry)
        {
            BSSimpleList<FORM_GROUP*>* pNext = m_grouplist.m_pkNext;
            if (pNext)
            {
                m_grouplist.m_pkNext = pNext->m_pkNext;
                m_grouplist.m_item = pNext->m_item;
                delete pNext;
            }
            else
                m_grouplist.m_item = 0;
            delete entry;
        }
    }
}

// Record type compared alongside GRUP when reading record headers.

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 ReadHeaderBytes(NiBinaryStream* stream, void* buffer, UInt32 bytes)
{
    UInt32 componentSize = 1;
    return stream->BinaryRead(buffer, bytes, &componentSize, 1);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00451DA0 XB1.2.1 0x821703D0 PC1.2 0x00451F60 PC1.1 0x0044C810 PC1.0 0x0044C950 XB1.0 ?.
TESFile::TESFile(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode)
{
    pDecompressedFormBuffer = 0;
    iDecompressedFormBufferSize = 0;
    m_firstCellOffset = 0;
    m_currCellOffset = 0;
    m_pCurrCell = 0;
    pThreadSafeParent = 0;
    pThreadSafeFileMap = 0;
    m_lastError = TES_ERROR_NONE;
    m_filesize = 0;
    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    m_Flags = 0;
    m_pMasterPtrs = 0;
    m_pLockedFile = 0;
    m_pFile = 0;
    iMasterCount = 0;
    cCompileIndex = 0xFF;
    m_currRefOffset = 0;
    m_saveformoffset = 0;
    m_savechunkoffset = 0;
    m_pBuffer = 0;
    m_uiBufferAllocSize = uiTESBufferSize;
    memset(&m_currentform,0,sizeof(FORM));
    memset(&m_FileInfo, 0, sizeof(m_FileInfo));
    memset(&DeletedFormTime,0,sizeof(DeletedFormTime));
    m_actualChunkSize = 0;
    m_currentchunkID = NO_CHUNK;
    memset(&fileHeaderInfo, 0, sizeof(fileHeaderInfo));
    fileHeaderInfo.iNextFormID = 0x800;
    if (OpenTES(ppath, pfilename, accessmode, 0))
    {
        if ((m_FileInfo.nFileSizeHigh || m_FileInfo.nFileSizeLow) && LoadTESInfo())
            Warning("File '%s' is not a valid TES file.", pfilename);
        if (!CloseTES())
            Warning("Could not close file '%s'.", pfilename);
    }
}

// FUNCTION PC1.2.1 0x00450AE0 XB1.2.1 0x82170610 PC1.2 0x00450CA0 PC1.1 0x0044BAA0 PC1.0 0x0044BBB0 XB1.0 ?.
TESFile::~TESFile()
{
    CloseTES();
    for (BSSimpleList<char*>* pMList = &listMasters; pMList; pMList = pMList->m_pkNext)
    {
        if (pMList->m_item)
            delete pMList->m_item;
    }
    listMasters.RemoveAll();
    for (BSSimpleList<_ULARGE_INTEGER*>* pDList = &listMastersData; pDList; pDList = pDList->m_pkNext)
    {
        if (pDList->m_item)
            delete pDList->m_item;
    }
    listMastersData.RemoveAll();
    delete m_pBuffer;
    delete m_pMasterPtrs;
    m_pMasterPtrs = 0;
    ClearThreadSafeFiles();
}

void TESFile::ReleaseFileStream()
{
    delete m_pFile;
    m_pFile = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004507D0 XB1.2.1 0x82170AA0 PC1.2 0x00450990 PC1.1 0x0044B420 PC1.0 0x0044B530 XB1.0 ?.
bool TESFile::CloseTES()
{
    if (pDataHandler && !pDataHandler->GetClearingData())
        return true;
    CloseAllOpenGroups();
    ReleaseFileStream();
    if (pDecompressedFormBuffer)
    {
        g_formHeap.FreeIfNotNull(pDecompressedFormBuffer);
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
    if (m_pLockedFile)
    {
        char szFilename[0x104];
        char szTempname[0x104];
        lstrcpyA(szFilename, m_Path);
        lstrcatA(szFilename, m_Filename);
        lstrcpyA(szTempname, m_Path);
        {
            char* pExt = strchr(m_Filename, '.');
            if (pExt)
            {
                *pExt = 0;
                lstrcatA(szTempname, m_Filename);
                lstrcatA(szTempname, ".tes");
                *pExt = '.';
            }
            else
            {
                lstrcatA(szTempname, m_Filename);
                lstrcatA(szTempname, ".tes");
            }
        }
        if (m_pLockedFile)
            delete m_pLockedFile;
        m_pLockedFile = 0;
        bool saved = MessageHandler::QDisableWarningMessageBox();
        MessageHandler::SetDisableWarningMessageBox(false);
        if (!DeleteFileA(szFilename))
        {
            m_lastError = TES_ERROR_FILE_OPEN;
            Warning("Unable to complete operation due to failure removing previous file.\r\nTemp file remains.");
            MessageHandler::SetDisableWarningMessageBox(saved);
            return false;
        }
        if (rename(szTempname, szFilename))
        {
            m_lastError = TES_ERROR_FILE_OPEN;
            Warning("Unable to complete operation due to failure renaming temp file.\r\nTemp file remains.");
            MessageHandler::SetDisableWarningMessageBox(saved);
            return false;
        }
        MessageHandler::SetDisableWarningMessageBox(saved);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00451310 XB1.2.1 0x82171408 PC1.2 0x004514D0 PC1.1 0x0044BE90 PC1.0 0x0044BFA0 XB1.0 ?.
bool TESFile::GetNextForm()
{
#if OBLIVION_VERSION < OBLIVION_1_1_425
    UInt32 uiOldOffset = m_fileoffset;
#endif
    if (m_currentform.form != formEnumString[2].iFormString && m_currentform.form != formEnumString[68].iFormString)
        m_fileoffset += m_currentform.length + 0x14;
    else
        this->m_fileoffset += 0x14;
    BS_ASSERT_LINE(m_fileoffset > uiOldOffset, "C:\\Projects\\tes4\\TES Shared\\TESFile.cpp", 1553);
    BS_ASSERT_LINE(m_fileoffset > uiOldOffset, "C:\\Projects\\tes4\\TES Shared\\TESFile.cpp", 1555);
    if (this->m_fileoffset >= m_filesize)
    {
        memset(&m_currentform, 0, sizeof(FORM));
        return false;
    }
    m_pFile->Seek(this->m_fileoffset, NiFile::ms_iSeekSet);
    this->m_fileoffset = m_pFile->Tell();
    if (this->m_fileoffset == 0xFFFFFFFF)
    {
#ifndef XENON
        char* lpMsgBuf;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (char*)&lpMsgBuf, 0, 0);
        Warning("SetFilePointer() in NextForm failed with error:\n%s", lpMsgBuf);
        LocalFree(lpMsgBuf);
#endif
        return false;
    }
    m_formoffset = 0;
    m_chunkoffset = 0;
    memset(&m_currentform, 0, sizeof(FORM));
    GetTESForm();
    if (!m_currentform.form)
    {
        Warning("Trying to load a bad form in TESFile::NextForm.\r\nFile = %s\r\nOffset = %d", m_Filename, this->m_fileoffset);
        return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00450080 XB1.2.1 0x82171A38 PC1.2 0x00450260 PC1.1 0x0044AB30 PC1.0 0x0044ACC0 XB1.0 ?.
bool TESFile::ReadFormHeader()
{
    if (!m_pFile)
        return false;
    FORM* header = &m_currentform;
    UInt32 read = ReadHeaderBytes(m_pFile, header, 0x14);
    if (!read)
    {
        memset(header, 0, sizeof(FORM));
        return false;
    }
    UInt32 type = header->form;
    if (type == formEnumString[2].iFormString || type == formEnumString[68].iFormString)
        return true;
    TESFile* pMaster = 0;
    if (m_pMasterPtrs)
        pMaster = GetIndexFile((m_currentform.iFormID >> 24) + 1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0416
    // 1.2.0416 keeps 0xFF (created) form ids out of the default-form check; 1.0-1.2.0214 have no such test.
    bool notGlobal = true;
    if ((m_currentform.iFormID & 0xFF000000) == 0xFF000000)
        notGlobal = false;
#endif
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0: the three id rewrites share one return.
    if (pMaster)
        m_currentform.iFormID = (CHUNK_ID)((pMaster->cCompileIndex << 24) | (m_currentform.iFormID & 0xFFFFFF));
    else if (TESForm::IsDefaultForm(m_currentform.iFormID & 0xFFFFFF))
        ((UInt8*)&m_currentform.iFormID)[3] = 0;
    else
        m_currentform.iFormID = (CHUNK_ID)((cCompileIndex << 24) | (m_currentform.iFormID & 0xFFFFFF));
    return true;
#else
    if (pMaster)
    {
        m_currentform.iFormID = (CHUNK_ID)((pMaster->cCompileIndex << 24) | (m_currentform.iFormID & 0xFFFFFF));
        return true;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0416
    if (notGlobal && TESForm::IsDefaultForm(m_currentform.iFormID & 0xFFFFFF))
#else
    if (TESForm::IsDefaultForm(m_currentform.iFormID & 0xFFFFFF))
#endif
    {
        ((UInt8*)&m_currentform.iFormID)[3] = 0;
        return true;
    }
    m_currentform.iFormID = (CHUNK_ID)((cCompileIndex << 24) | (m_currentform.iFormID & 0xFFFFFF));
    return true;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESFile::IsCurrentFormCompressed()
{
    return m_currentform.form != formEnumString[2].iFormString && (m_currentform.flags & 0x40000);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 TESFile_ReadRaw(NiBinaryStream* apStream, void* apBuffer, UInt32 auiBytes)
{
    unsigned int uiSize = 1;
    return apStream->BinaryRead(apBuffer, auiBytes, &uiSize, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00450C20 XB1.2.1 0x82171808 PC1.2 0x00450DE0 PC1.1 0x0044B5C0 PC1.0 0x0044B6D0 XB1.0 ?.
bool TESFile::GetChunkData(void* pdata, UInt32 maxSize)
{
    if (!m_actualChunkSize)
        return true;
    if (m_chunkoffset > 0)
    {
        if (!IsCurrentFormCompressed())
            m_pFile->Seek(m_fileoffset + m_formoffset + 0x1A, NiFile::ms_iSeekSet);
        m_chunkoffset = 0;
    }
    if (maxSize && m_actualChunkSize > maxSize)
    {
        ((char*)pdata)[maxSize - 1] = 0;
        if (!IsCurrentFormCompressed())
        {
            m_chunkoffset = m_pFile->NiBinaryStream::Read(pdata, maxSize - 1);
            if (m_chunkoffset != maxSize - 1)
            {
#ifndef XENON
                char* lpMsgBuf;
                FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                    0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (char*)&lpMsgBuf, 0, 0);
                Warning("First ReadFile() in GetChunkData failed with error:\n%s", lpMsgBuf);
                LocalFree(lpMsgBuf);
#endif
                return false;
            }
        }
        else
        {
            UInt32 ichunkoffset = m_formoffset + 6;
            if (!pDecompressedFormBuffer)
                DecompressCurrentForm();
            memcpy(pdata, (char*)pDecompressedFormBuffer + ichunkoffset, maxSize - 1);
            m_chunkoffset = maxSize - 1;
        }
        char chunkString[5];
        char formString[5];
        chunkString[0] = (char)m_currentchunkID;
        chunkString[1] = (char)((SInt32)m_currentchunkID >> 8);
        chunkString[2] = (char)((SInt32)m_currentchunkID >> 16);
        chunkString[3] = ((char*)&m_currentchunkID)[3];
        chunkString[4] = 0;
        formString[0] = ((char*)&m_currentform.form)[0];
        formString[1] = ((char*)&m_currentform.form)[1];
        formString[2] = ((char*)&m_currentform.form)[2];
        formString[3] = ((char*)&m_currentform.form)[3];
        formString[4] = 0;
        Warning("Chunk size %d too big in chunk %s_ID in form %s_ID.\r\nMax size is %d, data truncated to \"%s\".\r\n",
            m_actualChunkSize, chunkString, formString, maxSize, pdata);
        return true;
    }
    if (!IsCurrentFormCompressed())
    {
        m_chunkoffset = TESFile_ReadRaw(m_pFile, pdata, m_actualChunkSize);
        if (m_chunkoffset != m_actualChunkSize)
        {
#ifndef XENON
            char* lpMsgBuf;
            FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (char*)&lpMsgBuf, 0, 0);
            Warning("Second ReadFile() in GetChunkData failed with error:\n%s", lpMsgBuf);
            LocalFree(lpMsgBuf);
#endif
            return false;
        }
    }
    else
    {
        UInt32 ichunkoffset = m_formoffset + 6;
        if (!pDecompressedFormBuffer)
            DecompressCurrentForm();
        memcpy(pdata, (char*)pDecompressedFormBuffer + ichunkoffset, m_actualChunkSize);
        m_chunkoffset = m_actualChunkSize;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00450F10 XB1.2.1 0x82171BE0 PC1.2 0x004510D0 PC1.1 0x0044B8C0 PC1.0 0x0044B9D0 XB1.0 ?.
bool TESFile::ReadChunkHeader()
{
    CHUNK tempchunk;
    memset(&tempchunk, 0, sizeof(tempchunk));
    if (!IsCurrentFormCompressed())
    {
        if (!TESFile_ReadRaw(m_pFile, &tempchunk, sizeof(tempchunk)))
        {
            ClearCurrentChunk();
            return false;
        }
    }
    else
    {
        UInt32 ichunkoffset = m_formoffset;
        if (!pDecompressedFormBuffer)
            DecompressCurrentForm();
        char* pbuff = (char*)pDecompressedFormBuffer;
        char* pBuffer = pbuff;
        if (pBuffer && ichunkoffset < iDecompressedFormBufferSize)
        {
            pBuffer += ichunkoffset;
            tempchunk = *(CHUNK*)pBuffer;
        }
        else
        {
            ClearCurrentChunk();
            return false;
        }
    }
    m_currentchunkID = (CHUNK_ID)(tempchunk.chunk);
    m_actualChunkSize = tempchunk.length;
    if (tempchunk.chunk == 'XXXX')
    {
        UInt32 tempint = 0;
        GetChunkData(&tempint, 0);
        NextChunk();
        m_actualChunkSize = tempint;
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00451100 XB1.2.1 ? PC1.2 0x004512C0 PC1.1 0x0044BDE0 PC1.0 0x0044BEF0 XB1.0 ?.
void TESFile::DeleteFileList(BSSimpleList<TESFile*>* apFileList)
{
    while (!apFileList->IsEmpty())
    {
        TESFile* pfile = apFileList->m_item;
        if (pfile)
            delete pfile;
        apFileList->RemoveHead();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004502C0 XB1.2.1 0x821722E0 PC1.2 0x00450480 PC1.1 0x0044B0F0 PC1.0 0x0044B2D0 XB1.0 ?.
void TESFile::StartAndEndGroupsForForm(TESForm* apForm)
{
    if (!apForm || apForm->GetFormType() == TES4_ID)
        return;
    FORM_GROUP* pgroup = 0;
    FORM_GROUP* pstopgroup = 0;
    BSSimpleList<FORM_GROUP*>* pgrouplist = GetGroupList();
    while (pgrouplist)
    {
        pgroup = pgrouplist->m_item;
        if (pgroup && !apForm->BelongsInGroup(&pgroup->GroupData, true, true))
            pstopgroup = pgroup;
        pgrouplist = pgrouplist->m_pkNext;
    }
    if (pstopgroup)
    {
        pgroup = m_grouplist.m_item;
        while (pgroup)
        {
            EndGroup();
            if (pgroup == pstopgroup)
                pgroup = 0;
            else
                pgroup = m_grouplist.m_item;
        }
    }
    pgroup = m_grouplist.m_item;
    while (!pgroup || !apForm->BelongsInGroup(&pgroup->GroupData, false, true))
    {
        FORM groupform;
        apForm->CreateGroupData(&groupform, pgroup);
        if (groupform.form != formEnumString[2].iFormString)
        {
            Warning("Failed to CreateGroupData for %s form '%s' (%08X)",
                TESForm::GetFormTypeString(apForm->GetFormType()), apForm->GetFormEditorID(), apForm->GetFormID());
            return;
        }
        StartGroup(&groupform);
        pgroup = m_grouplist.m_item;
    }
}



// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00450550 XB1.2.1 0x821724C8 PC1.2 0x00450710 PC1.1 0x0044ADB0 PC1.0 0x0044AF20 XB1.0 ?.
void TESFile::DecompressCurrentForm()
{
    BS_ASSERT_LINE(!pDecompressedFormBuffer && !iDecompressedFormBufferSize, "C:\\Projects\\tes4\\TES Shared\\TESFile.cpp", 3154);
    if (!m_currentform.length || !IsCurrentFormCompressed())
        return;
    if (!(UInt8)TESForm::GetFormTypeFromFormString(m_currentform.form))
        return;
    UInt32 allocationSize = m_currentform.length + 1;
    UInt8* compressed = (UInt8*)g_formHeap.AllocateMemory(allocationSize, 1);
    if (!compressed)
        return;
    if (((NiBinaryStream*)m_pFile)->NiBinaryStream::Read(compressed, m_currentform.length) != m_currentform.length)
        Warning("TESFile: Failed to read in buffer data for compressed form.");
    else
    {
        UInt32 decompressedSize = *(UInt32*)compressed;
        compressed[m_currentform.length] = 0;
        pDecompressedFormBuffer = (char*)FormHeapAllocate(decompressedSize);
        iDecompressedFormBufferSize = decompressedSize;
        z_stream zstream;
        zstream.zalloc = (alloc_func)BSArchiveZlibAllocate;
        zstream.zfree = (free_func)BSArchiveZlibFree;
        zstream.opaque = 0;
        zstream.avail_in = 0;
        zstream.next_in = 0;
        if (inflateInit(&zstream) != Z_OK)
        {
            inflateEnd(&zstream);
            Warning("TESFile: Error initializing ZLib inflate stream.");
            FreeDecompressedBuffer();
            return;
        }
        zstream.avail_in = m_currentform.length - 4;
        zstream.next_in = compressed + 4;
        zstream.avail_out = decompressedSize;
        zstream.next_out = (Bytef*)pDecompressedFormBuffer;
        int result = inflate(&zstream, Z_NO_FLUSH);
        if (result == Z_STREAM_ERROR || result == Z_NEED_DICT || result == Z_DATA_ERROR || result == Z_MEM_ERROR)
        {
            inflateEnd(&zstream);
            Warning("TESFile: Error inflating ZLib stream.");
            FreeDecompressedBuffer();
        }
        else if (result != Z_STREAM_END)
        {
            inflateEnd(&zstream);
            Warning("TESFile: Error: ZLib stream did not terminate.");
            FreeDecompressedBuffer();
        }
        else
            inflateEnd(&zstream);
    }
    g_formHeap.FreeIfNotNull(compressed);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004515B0 XB1.2.1 0x82170840 PC1.2 0x00451770 PC1.1 0x0044C100 PC1.0 0x0044C240 XB1.0 ?.
bool TESFile::OpenTES(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode, bool lock)
{
    if (!ppath || !pfilename)
        return false;
    if (lock)
        accessmode = (NiFile::OpenMode)1;
    char szFilename[0x104];
    lstrcpyA(szFilename, ppath);
    lstrcpyA(this->m_Path, ppath);
    lstrcatA(szFilename, pfilename);
    lstrcpyA(this->m_Filename, pfilename);
    if (!m_pFile)
    {
        WIN32_FIND_DATAA findData;
#ifdef VIBLIVION
        HANDLE find = port::FindFirstFileModA(szFilename, &findData);
#else
        HANDLE find = FindFirstFileA(szFilename, &findData);
#endif
        if (find == INVALID_HANDLE_VALUE)
        {
            lstrcpyA(szFilename, this->m_Path);
            char* pExt = strchr(this->m_Filename, '.');
            if (pExt)
            {
                *pExt = 0;
                lstrcatA(szFilename, this->m_Filename);
                lstrcatA(szFilename, ".tes");
                *pExt = '.';
            }
            else
            {
                lstrcatA(szFilename, this->m_Filename);
                lstrcatA(szFilename, ".tes");
            }
            WIN32_FIND_DATAA oldData;
#ifdef VIBLIVION
            find = port::FindFirstFileModA(szFilename, &oldData);
#else
            find = FindFirstFileA(szFilename, &oldData);
#endif
            if (find == INVALID_HANDLE_VALUE)
            {
                m_lastError = TES_ERROR_NO_FILE;
                return false;
            }
            m_lastError = TES_ERROR_FILE_IN_USE;
#ifdef VIBLIVION
            port::FindCloseMod(find);
#else
            FindClose(find);
#endif
            return false;
        }
#ifdef VIBLIVION
        port::FindCloseMod(find);
#else
        FindClose(find);
#endif
        if (memcmp(&m_FileInfo, &findData, sizeof(findData)))
        {
            m_Flags |= 2;
            memcpy(&m_FileInfo, &findData, sizeof(findData));
        }
        m_pFile = new BSFile(szFilename, (NiFile::OpenMode)accessmode, m_uiBufferAllocSize, false);
        if (!m_pFile)
            return false;
        m_pFile->Open(true, false);
        if (!m_pFile->m_bGood)
        {
            switch (errno)
            {
            case ENOENT:
                m_lastError = TES_ERROR_NO_FILE;
                break;
            case EACCES:
                m_lastError = TES_ERROR_FILE_OPEN;
                break;
            }
            return false;
        }
    }
    m_filesize = m_pFile->GetSize();
    TESRewind(accessmode == 0);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LANGUAGE TESFile::GetFileLanguage()
{
    return (LANGUAGE)(m_Flags >> 24);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESFile::SetFileLanguage(LANGUAGE aeLanguage)
{
    m_Flags &= 0xFFFFFF;
    m_Flags |= (UInt32)aeLanguage << 24;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00451A60 XB1.2.1 0x82170C60 PC1.2 0x00451C20 PC1.1 0x0044C510 PC1.0 0x0044C650 XB1.0 ?.
TES_RETURN_CODE TESFile::LoadTESInfo()
{
    ClearMasterLists();
    if (!m_pFile)
    {
        if (!OpenTES(m_Path, m_Filename, (NiFile::OpenMode)0, false))
            return TES_ERROR_NO_FILE;
    }
    else
    {
        TESRewind(true);
    }
    m_filesize = m_pFile->GetSize();
    if (m_currentform.form != formEnumString[1].iFormString)
        return TES_ERROR_INVALID_FILE;
    do
    {
        switch ((SInt32)m_currentchunkID)
        {
        case 'MANC':
        {
            char* author = (char*)_alloca(GetChunkSize());
            GetChunkData(author, 0x200);
            cCreatedBy.Set(author, 0);
            break;
        }
        case 'ATAD':
        {
            _ULARGE_INTEGER* plargeint = (_ULARGE_INTEGER*)FormHeap_Allocate(8);
            GetChunkData(plargeint, 8);
            GetMasterDataList()->Append(plargeint);
            break;
        }
        case 'MANS':
        {
            char* description = (char*)_alloca(GetChunkSize());
            GetChunkData(description, 0x200);
            cSummary.Set(description, 0);
            break;
        }
        case 'RDEH':
            GetChunkData(&fileHeaderInfo, sizeof(fileHeaderInfo));
            if (fileHeaderInfo.iNextFormID <= 0x7FF)
                this->fileHeaderInfo.iNextFormID = 0x800;
            this->fileHeaderInfo.iNextFormID = ((UInt32)cCompileIndex << 24) | (fileHeaderInfo.iNextFormID & 0xFFFFFF);
            break;
        case 'TSAM':
        {
            UInt32 length = GetChunkSize();
            char* master = (char*)FormHeap_Allocate(length);
            GetChunkData(master, 0);
            GetMasterList()->Append(master);
            iMasterCount++;
            break;
        }
        }
    } while (NextChunk());
    if (m_currentform.flags & 1)
        m_Flags |= 1;
    else
        m_Flags &= ~1;
    if (m_currentform.flags & 0x10)
        m_Flags |= 0x10;
    else
        m_Flags &= ~0x10;
    if (m_currentform.flags & 0x80)
        m_Flags |= 0x80;
    else
        m_Flags &= ~0x80;
    SetFileLanguage(GetFileLanguage());
    while (GetTESForm() == TES4_ID)
        NextForm(true);
    UInt8 result = GetTESForm();
    bHasGroups = (result == 2 || result == 0) ? true : false;
    TESRewind(true);
    return TES_ERROR_NONE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00451A40 XB1.2.1 ? PC1.2 0x00451C00 PC1.1 0x0044C4F0 PC1.0 0x0044C630 XB1.0 ?.
bool TESFile::OpenTES(NiFile::OpenMode accessmode, bool lock)
{
    return OpenTES(m_Path, m_Filename, accessmode, lock);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FA50 XB1.2.1 ? PC1.2 0x0044FC30 PC1.1 0x0044A590 PC1.0 0x0044A700 XB1.0 ?.
void TESFile::SetDeletedFormTimeAtLoad(const _FILETIME& aDeletedFormTime)
{
    DeletedFormTime.dwLowDateTime = aDeletedFormTime.dwLowDateTime;
    DeletedFormTime.dwHighDateTime = aDeletedFormTime.dwHighDateTime;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00451160 XB1.2.1 0x821712A8 PC1.2 0x00451320 PC1.1 0x0044BCA0 PC1.0 0x0044BDB0 XB1.0 ?.
void TESFile::TESRewindChunk()
{
    UInt32 currentoffset = m_fileoffset;
    m_formoffset = 0;
    m_chunkoffset = 0;
    currentoffset += 0x14;
    if (!IsCurrentFormCompressed())
        m_pFile->Seek(currentoffset, NiFile::ms_iSeekSet);
    m_currentchunkID = NO_CHUNK;
    m_actualChunkSize = 0;
    ReadChunkHeader();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004518B0 XB1.2.1 0x82171358 PC1.2 0x00451A70 PC1.1 0x0044C360 PC1.0 0x0044C4A0 XB1.0 ?.
bool TESFile::NextForm(bool abSkipIgnored)
{
    if (pDecompressedFormBuffer)
    {
        g_formHeap.FreeIfNotNull(pDecompressedFormBuffer);
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
    bool bresult = GetNextForm();
    while (bresult && abSkipIgnored && m_currentform.form != formEnumString[2].iFormString && m_currentform.form != formEnumString[68].iFormString
        && (m_currentform.flags & 0x1000))
        bresult = GetNextForm();
    return bresult;
}

// Moves to the record at a file offset. The argument is the offset; callers
// store it in TESFile* typed members.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00451460 XB1.2.1 0x82171540 PC1.2 0x00451620 PC1.1 0x0044BFD0 PC1.0 0x0044C110 XB1.0 ?.
bool TESFile::SetOffset(UInt32 newoffset)
{
    FreeDecompressedBuffer();
    m_fileoffset = newoffset;
    if ((UInt32)newoffset >= m_filesize)
    {
        memset(&m_currentform, 0, sizeof(FORM));
        return false;
    }
    m_pFile->Seek((UInt32)newoffset, NiFile::ms_iSeekSet);
    this->m_fileoffset = m_pFile->Tell();
    if (this->m_fileoffset == 0xFFFFFFFF)
    {
#ifndef XENON
        char* lpMsgBuf;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            0, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (char*)&lpMsgBuf, 0, 0);
        Warning("SetFilePointer() in SetOffset failed with error:\n%s", lpMsgBuf);
        LocalFree(lpMsgBuf);
#endif
        return false;
    }
    m_formoffset = 0;
    m_chunkoffset = 0;
    memset(&m_currentform, 0, sizeof(FORM));
    GetTESForm();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004511C0 XB1.2.1 0x82171628 PC1.2 0x00451380 PC1.1 0x0044BD00 PC1.0 0x0044BE10 XB1.0 ?.
ENUM_FORM_ID TESFile::GetTESForm()
{
    if (!m_currentform.form)
    {
        if (!ReadFormHeader())
            return NO_FORM;
        m_currentchunkID = NO_CHUNK;
        m_actualChunkSize = 0;
        ReadChunkHeader();
    }
    return TESForm::GetFormTypeFromFormString(m_currentform.form);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004510B0 XB1.2.1 0x821716A0 PC1.2 0x00451270 PC1.1 0x0044BBB0 PC1.0 0x0044BCC0 XB1.0 ?.
CHUNK_ID TESFile::GetTESChunk()
{
    if (!m_currentchunkID && !ReadChunkHeader())
        return NO_CHUNK;
    return (CHUNK_ID)m_currentchunkID;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0044FEA0 XB1.2.1 0x821716F0 PC1.2 0x00450080 PC1.1 0x0044AA80 PC1.0 0x0044ABF0 XB1.0 ?.
bool TESFile::NextChunk()
{
    UInt32 iformlength = m_currentform.length;
    if (IsCurrentFormCompressed())
    {
        iformlength = iDecompressedFormBufferSize;
        BS_ASSERT_LINE(iformlength, "C:\\Projects\\tes4\\TES Shared\\TESFile.cpp", 1837);
    }
    m_formoffset += m_actualChunkSize + 6;
    if (m_formoffset >= iformlength)
    {
        m_currentchunkID = NO_CHUNK;
        m_actualChunkSize = 0;
        return false;
    }
    UInt32 currentoffset = m_fileoffset + m_formoffset + 0x14;
    if (!IsCurrentFormCompressed())
        m_pFile->Seek(currentoffset, NiFile::ms_iSeekSet);
    m_chunkoffset = 0;
    m_currentchunkID = NO_CHUNK;
    m_actualChunkSize = 0;
    ReadChunkHeader();
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00450980 XB1.2.1 ? PC1.2 0x00450B40 PC1.1 0x0044B9B0 PC1.0 0x0044BAC0 XB1.0 ?.
TES_RETURN_CODE TESFile::StartForm(TESForm* apForm)
{
    StartAndEndGroupsForForm(apForm);
    m_saveform.flags = apForm->GetFormFlags() & 0x30EE0;
    m_saveform.form = formEnumString[apForm->GetFormType()].iFormString;
    m_saveform.iFormID = apForm->GetFormID();
    m_saveform.length = 0;
    m_pFile->Seek(0, NiFile::ms_iSeekEnd);
    m_saveformoffset = m_pFile->Tell();
    m_savechunkoffset = 0;
    return EasyWrite(&m_saveform, 0x14);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00451210 XB1.2.1 0x82171D40 PC1.2 0x004513D0 PC1.1 0x0044BD50 PC1.0 0x0044BE60 XB1.0 ?.
void TESFile::LoadForm(TESForm* apForm)
{
    apForm->cFormType = (UInt8)GetTESForm();
    if (apForm->GetTemporary())
        apForm->SetFormFlags(m_currentform.flags | 0x4000);
    else
        apForm->SetFormFlags(m_currentform.flags);
    apForm->SetFormID(m_currentform.iFormID, true);
    apForm->SetFile(this);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00450A10 XB1.2.1 0x82171DB8 PC1.2 0x00450BD0 PC1.1 0x0044BA40 PC1.0 0x0044BB50 XB1.0 ?.
TES_RETURN_CODE TESFile::AddFormA(TESForm* apForm)
{
    StartAndEndGroupsForForm(apForm);
    m_pFile->Seek(0, NiFile::ms_iSeekEnd);
    UInt32 retVal = EasyWrite(TESForm::pFormBuffer, TESForm::iBufferSize);
    if (TESForm::pFormBuffer && TESForm::iBufferSize)
        fileHeaderInfo.iFormCount++;
    apForm->FreeFormBuffer();
    return (TES_RETURN_CODE)retVal;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004501F0 XB1.2.1 0x82171ED0 PC1.2 0x004503B0 PC1.1 0x0044B020 PC1.0 0x0044B1C0 XB1.0 ?.
void TESFile::StartGroup(FORM* apNewGroupData)
{
    if (apNewGroupData)
    {
        OpenGroup(apNewGroupData);
        BS_ASSERT_LINE(m_pFile, "C:\\Projects\\tes4\\TES Shared\\TESFile.cpp", 2723);
        if (m_pFile)
        {
            FORM_GROUP* pgroup = m_grouplist.m_item;
            m_pFile->Seek(0, NiFile::ms_iSeekEnd);
            pgroup->iGroupOffset = m_pFile->Tell();
            EasyWrite(pgroup, 0x14);
            fileHeaderInfo.iFormCount++;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00451580 XB1.2.1 ? PC1.2 0x00451740 PC1.1 0x0044C0D0 PC1.0 0x0044C210 XB1.0 ?.
bool TESFile::NextGroup()
{
    bool bResult = false;
    if (m_currentform.form == formEnumString[2].iFormString)
    {
        m_currentform.form = 0;
        m_currentform.length -= 0x14;
        bResult = GetNextForm();
    }
    return bResult;
}

// FUNCTION PC1.2.1 0x00450050 XB1.2.1 0x82172D50 PC1.2 0x00450230 PC1.1 0x0044AF90 PC1.0 0x0044B130 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, TESFile * >;

// FUNCTION PC1.2.1 0x00450760 XB1.2.1 ? PC1.2 0x00450920 PC1.1 0x0044B3B0 PC1.0 0x0044B4C0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, TESFile *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x00450AC0 XB1.2.1 0x82172CD8 PC1.2 0x00450C80 PC1.1 0x0044B390 PC1.0 0x0044B4A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00450710 XB1.2.1 ? PC1.2 0x004508D0 PC1.1 0x0044B340 PC1.0 0x0044B450 XB1.0 ?.
template class NiTPointerMap<unsigned int, TESFile * >;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00450A80 XB1.2.1 0x82171FF0 PC1.2 0x00450C40 PC1.1 0x0044AFD0 PC1.0 0x0044B170 XB1.0 ?.
UInt32 TESFile::CloseForm()
{
    ++fileHeaderInfo.iFormCount;
    m_saveform.length = m_savechunkoffset;
    m_pFile->Seek(m_saveformoffset, NiFile::ms_iSeekSet);
    return EasyWrite(&m_saveform, 0x14);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00451920 XB1.2.1 0x82172130 PC1.2 0x00451AE0 PC1.1 0x0044C3D0 PC1.0 0x0044C510 XB1.0 ?.
bool TESFile::FindForm(TESForm* apForm)
{
    bool bretval = false;
    if (apForm && (UInt8)bHasGroups && m_pFile && m_pFile->m_bGood)
    {
        if (apForm->FindInFileFast(this))
            return true;
        TESRewind(true);
        while (m_currentform.form == formEnumString[1].iFormString)
            NextForm(true);
        UInt32 ifileformtype = formEnumString[apForm->GetSavedFormType()].iFormString;
        UInt32 ifileformid = apForm->GetFormID();
        bool bkeeplooking = true;
        while (m_currentform.form && bkeeplooking)
        {
            if (m_currentform.form == formEnumString[2].iFormString)
            {
                if (apForm->BelongsInGroup(&m_currentform, true, 0))
                    NextForm(true);
                else
                    NextGroup();
            }
            else if (m_currentform.form == ifileformtype && m_currentform.iFormID == ifileformid)
            {
                bkeeplooking = false;
                bretval = true;
            }
            else
                NextForm(true);
        }
    }
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004520F0 XB1.2.1 0x821726A0 PC1.2 0x004522B0 PC1.1 0x0044CB40 PC1.0 0x0044CC80 XB1.0 ?.
TESFile* TESFile::GetThreadSafeFile()
{
    TESFile* pmainfile = this;
    while (pmainfile->GetThreadSafeParent())
        pmainfile = pmainfile->GetThreadSafeParent();
    if (pmainfile && GetCurrentThreadId() == appMain->GetThread())
        return pmainfile;
    return pmainfile->GetThreadSafeFileForThread(GetCurrentThreadId());
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0044FB90 XB1.2.1 ? PC1.2 0x0044FD70 PC1.1 0x0044A730 PC1.0 0x0044A8B0 XB1.0 ?.
TESFile* TESFile::GetThreadSafeParent()
{
    TESFile* pretfile = (TESFile*)pThreadSafeParent;
    while (pretfile && pretfile->pThreadSafeParent)
        pretfile = (TESFile*)pretfile->pThreadSafeParent;
    return pretfile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044FFF0 XB1.2.1 ? PC1.2 0x004501D0 PC1.1 0x0044A750 PC1.0 0x0044A8D0 XB1.0 ?.
void TESFile::SetFile(BSFile* apFile)
{
    m_pFile = apFile;
    if (apFile)
    {
        UInt32 uiPosition = apFile->iAuxTrueFilePos;
        if (uiPosition == 0xFFFFFFFF)
            uiPosition = apFile->QTrueFilePos();
        m_fileoffset = uiPosition;
        m_filesize = apFile->GetSize();
    }
}

class TESFile;
class TESObjectREFR;
class ChangeData;
struct LoadFormHeader;
struct ExpiredCellData;
template <class T> class NiTSimpleList;

// FUNCTION PC1.2.1 0x00450030 XB1.2.1 0x82172748 PC1.2 0x00450210 PC1.1 0x0044AF70 PC1.0 0x0044B110 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, TESFile* >::~NiTMapBase();


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESFile::SetThreadSafeParent(TESFile* apFile)
{
    pThreadSafeParent = apFile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESFile::ClearCurrentChunk()
{
    m_currentchunkID = NO_CHUNK;
    m_actualChunkSize = NO_CHUNK;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<FORM_GROUP*>* TESFile::GetGroupList()
{
    return &m_grouplist;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<_ULARGE_INTEGER*>* TESFile::GetMasterDataList()
{
    return &listMastersData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<char*>* TESFile::GetMasterList()
{
    return &listMasters;
}
