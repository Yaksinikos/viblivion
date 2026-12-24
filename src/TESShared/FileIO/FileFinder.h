// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/FileFinder.h).
#ifndef TESSHARED_FILEFINDER_H
#define TESSHARED_FILEFINDER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Types.h"

class BSFile;
template <class T> class BSSimpleList;

// Type location src: OR PDB.
// CLASS FileFinder. Name src: EXE
class FileFinder
{
public:
    // GLOBAL PC1.2.1 0x00B33A04 XB1.2.1 0x82AF1228 PC1.2 0x00B33A04 PC1.1 0x00AEBE0C PC1.0 0x00AD5E04 XB1.0 ?. Name src: OR PDB
    static FileFinder* pFinder;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void AddPath(const char* apPath);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Close();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum LOOKIN_FLAGS
    {
        SKIP_NONE = 0,
        SKIP_ARCHIVE = 1,
        SKIP_CWD = 2,
        SKIP_PATHS = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FILE_LOCATION
    {
        NOTFOUND = 0,
        HARDDRIVE = 1,
        ARCHIVE = 2,
    };
    FileFinder();
    ~FileFinder();
    // NiFile create hook that searches the archives.
    static NiFile* GetFile(const char* apName, NiFile::OpenMode aeMode, UInt32 aiSize);
    static bool AccessFile(const char* apName, NiFile::OpenMode aeMode);
    static FileFinder::FILE_LOCATION Locate(const char* apName, char* apFilePath, UInt32 aiFlags, UInt32 aiArchiveType);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00431C10 XB1.2.1 0x82148E10 PC1.2 0x004319C0 PC1.1 0x00432000 PC1.0 0x004320B0 XB1.0 ?.
    virtual void GetViewerStrings(NiTArray<char*>* pStringsA);                    // 00
    // Resolves a file name, copying the found path to apOutPath. Name src: inferred
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    virtual FileFinder::FILE_LOCATION Exist(const char* apName, char* apFilePath, UInt32 aiFlags, UInt32 aiArchiveType); // 01
#else
    // 1.0/1.1 have no archive-type filter: Exist takes the flags only and searches with the two-argument LookForFile.
    virtual FileFinder::FILE_LOCATION Exist(const char* apName, char* apFilePath, UInt32 aiFlags); // 01
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FileFinder::FILE_LOCATION Exist(const char* apName, char* apFilePath, UInt32 aiFlags, UInt32 aiArchiveType) { return Exist(apName, apFilePath, aiFlags); }
#endif
    // Adds a search path, appending a backslash when missing. Name src: inferred
    virtual void _AddPath(const char* apPath);                                     // 02
protected:
    // LookForFile for every archive type. Name src: OR PDB
    virtual FileFinder::FILE_LOCATION LookForFile(char* apFilePath, UInt32 aiFlags);                    // 04
    // Looks a normalized path up in the archives, the working directory and the search paths.
    virtual FileFinder::FILE_LOCATION LookForFile(char* apPath, UInt32 auiLookIn, UInt32 auiArchiveType); // 03

public:
    UInt32 NumPaths();
    const char* Path(UInt32 auiIndex);
    // Frees a search path and drops its slot.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void _RemovePath(UInt32 auiIndex)
    {
        operator delete((void*)PathA.GetAt(auiIndex));
        PathA.RemoveAtAndFill(auiIndex);
    }

protected:
    NiTArray<const char*> PathA;         // 04. Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 only: the background file loader, created at startup; dropped in 1.2.
    class BSFileLoader* pFileLoader;           // 14. Name src: inferred
#endif
public:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // The finder's file loader, or 0 without a finder.
    static BSFileLoader* GetFinderFileLoader();
    // Declared so the pre-1.2 callers compile; not linked. Name src: inferred
    static void CreateFileLoader();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFileLoader* GetFileLoader() const { return pFileLoader; }
#endif
    static NiFile* GetFile(const char* apName, NiFile::OpenMode aeMode, UInt32 aiSize, UInt32 aiArchiveType);
    // Loads a file and casts it to a BSFile.
    static BSFile* GetBSFile(const char* apName, NiFile::OpenMode aeMode, UInt32 aiSize, UInt32 aiArchiveType);
    static BSFile* GetBSFile(const char* apName, NiFile::OpenMode aeMode, UInt32 aiSize);
    // Builds the list of files matching a path, loose and in the archives.
    static BSSimpleList<const char*>* BuildFileList(const char* apSearchName, const char* apBaseFilename, UInt32 aiArchiveType,
        BSSimpleList<const char*>* apFileList);
    // Name src: OR PDB
    static BSSimpleList<const char*>* BuildFileList(const char*, const char*);
    // Adds one file to a file list when it exists loose or in the archives.
    static BSSimpleList<const char*>* BuildSingleFileList(const char* apSearchName, const char* apBaseFilename,
        UInt32 aiArchiveType, BSSimpleList<const char*>* apFileList);
    // Name src: OR PDB
    static BSSimpleList<const char*>* BuildSingleFileList(const char*, const char*, BSSimpleList<const char*>*);
};

#ifdef VIBLIVION
// Whether a name lies loose under Data, from the list built on the first ask: zero when it does not, nonzero when it
// does, -1 when the list does not cover it and the file system has to be asked. Defined in FileFinder.cpp.
int LooseFileExists(const char* apPath);
#endif

bool BSArchiveFileFinder_GetFileTime(const char* path, FILETIME* fileTime, UInt32 typeMask);

#endif
