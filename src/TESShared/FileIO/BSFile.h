// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/BSFile.h).
#ifndef GAMEBRYO_BSFILE_H
#define GAMEBRYO_BSFILE_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <io.h>
#include "Port/Win32.h"
#ifdef VIBLIVION
#include "Port/Platform.h"
#endif
#ifdef XENON
struct _XCONTENT_DATA;
#endif

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
template <class T> class BSStringT;

// Type location src: OR PDB.
// CLASS BSFile. Name src: EXE
class BSFile : public NiFile
{
    friend LRESULT CALLBACK MMIOReadBSFileProc(LPSTR lpmmioinfo, UINT uMsg, LPARAM lParam1, LPARAM lParam2);
    friend bool BSArchiveFileFinder_GetFileTime(const char* path, FILETIME* fileTime, UInt32 typeMask);
    friend class ArchiveFile;
    friend class TESSaveLoadGame;
#ifdef XENON
    friend struct SoundStreamState;
    friend class TESFile;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Exist();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTrueFilePos(UInt32 auiPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BC00 XB1.2.1 0x82146470 PC1.2 0x0042B9A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Tell() const { return iAuxTrueFilePos != static_cast<UInt32>(-1) ? iAuxTrueFilePos : this->iTrueFilePos; }
    // Writes out the buffered data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Flush() { return NiFile::Flush(); }
protected:
    // FUNCTION PC1.2.1 0x00430140 XB1.2.1 ? PC1.2 0x0042FEA0 PC1.1 0x0042E700 PC1.0 0x0042E7D0 XB1.0 ?.
    BSFile();
public:
#ifdef XENON
    // Xbox: optional content package the path is opened from.
    BSFile(const char* path, OpenMode mode = READ_ONLY, UInt32 bufferSize = 0x8000, bool openImmediately = false, _XCONTENT_DATA* apContentData = 0);
#else
    BSFile(const char* path, OpenMode mode = READ_ONLY, UInt32 bufferSize = 0x8000, bool openImmediately = false);
#endif
    // FUNCTION PC1.2.1 0x00430670 XB1.2.1 0x82146DB8 PC1.2 0x004303D0 PC1.1 0x0042EC60 PC1.0 0x0042ED30 XB1.0 ?.
    virtual ~BSFile();
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual operator bool() const;
#ifdef XENON
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821481C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual _XCONTENT_DATA* GetDevice() { return m_pDevice; }
#endif
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004307F0 XB1.2.1 0x82147A30 PC1.2 0x00430550 PC1.1 0x0042ED80 PC1.0 0x0042EE50 XB1.0 ?.
    virtual void SetEndianSwap(bool swap) throw();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FF80 XB1.2.1 0x821470D0 PC1.2 0x0042FCE0 PC1.1 0x0042E940 PC1.0 0x0042EA10 XB1.0 ?.
    virtual void Seek(SInt32 offset, SInt32 origin);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00430010 XB1.2.1 0x82147360 PC1.2 0x0042FD70 PC1.1 0x0042EA40 PC1.0 0x0042EB10 XB1.0 ?.
    virtual UInt32 GetFileSize() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00430BA0 XB1.2.1 0x82147E10 PC1.2 0x004308E0 PC1.1 0x0042F380 PC1.0 0x0042F450 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FE80 XB1.2.1 0x82146E18 PC1.2 0x0042FBE0 PC1.1 0x0042E840 PC1.0 0x0042E910 XB1.0 ?.
    virtual bool Open(bool text, bool createIfMissing);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00430240 XB1.2.1 0x82147260 PC1.2 0x0042FFA0 PC1.1 0x0042E9D0 PC1.0 0x0042EAA0 XB1.0 ?.
    virtual UInt32 GetSize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00430AB0 XB1.2.1 0x821473A8 PC1.2 0x004307F0 PC1.1 0x0042F2A0 PC1.0 0x0042F370 XB1.0 ?.
    virtual UInt32 Read(BSStringT<wchar_t>& arString, UInt32 aiMaxLength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00430700 XB1.2.1 0x821474E0 PC1.2 0x00430460 PC1.1 0x0042F1C0 PC1.0 0x0042F290 XB1.0 ?.
    virtual UInt32 Read(BSStringT<char>& arString, UInt32 aiMaxLength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004308E0 XB1.2.1 0x82147FE8 PC1.2 0x00430640 PC1.1 0x0042EE70 PC1.0 0x0042EF40 XB1.0 ?.
    virtual UInt32 GetLine(char* pBuffer, UInt32 uiMaxBytes, UInt16 cMark);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00430820 XB1.2.1 0x82147BC8 PC1.2 0x00430580 PC1.1 0x0042EDB0 PC1.0 0x0042EE80 XB1.0 ?.
    virtual UInt32 Write(const BSStringT<wchar_t>& arString);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00430880 XB1.2.1 0x82147C50 PC1.2 0x004305E0 PC1.1 0x0042EE10 PC1.0 0x0042EEE0 XB1.0 ?.
    virtual UInt32 Write(const BSStringT<char>& arString);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004300D0 XB1.2.1 0x82147CE0 PC1.2 0x0042FE30 PC1.1 0x0042EB70 PC1.0 0x0042EC40 XB1.0 ?.
    virtual bool Exists();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004302B0 XB1.2.1 0x82147620 PC1.2 0x00430010 PC1.1 0x0042ECF0 PC1.0 0x0042EDC0 XB1.0 ?.
    virtual UInt32 ReadF(void* apBuffer, UInt32 aiBytes);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00430030 XB1.2.1 0x821479F8 PC1.2 0x0042FD90 PC1.1 0x0042EA60 PC1.0 0x0042EB30 XB1.0 ?.
    virtual UInt32 WriteF(const void* source, UInt32 bytes);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004303F0 XB1.2.1 0x82148248 PC1.2 0x00430150 PC1.1 0x0042EBD0 PC1.0 0x0042ECA0 XB1.0 ?.
    bool ChangeBufferSize(UInt32 aiNewSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004301A0 XB1.2.1 ? PC1.2 0x0042FF00 PC1.1 0x0042E760 PC1.0 0x0042E830 XB1.0 ?.
    _SYSTEMTIME GetLastSaveTime();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004303B0 XB1.2.1 0x82148090 PC1.2 0x00430110 PC1.1 0x0042EB90 PC1.0 0x0042EC60 XB1.0 ?.
    void Close();
#ifdef XENON
    // Copies the content package the file is opened from.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821481D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetDevice(_XCONTENT_DATA Device);
    // Copies the content package the file is opened from, or an empty one.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    _XCONTENT_DATA CopyDevice()
    {
        if (m_pDevice)
            return *m_pDevice;
        _XCONTENT_DATA kDevice;
        memset(&kDevice, 0, sizeof(kDevice));
        return kDevice;
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HANDLE Handle() { return m_hFile; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82147D20 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool AddAuxBuffer(UInt32 aiMinIndex, UInt32 aiMaxIndex);
#endif

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00430050 XB1.2.1 ? PC1.2 0x0042FDB0 PC1.1 0x0042EA80 PC1.0 0x0042EB50 XB1.0 ?.
    static UInt32 ReadNoSwap(NiBinaryStream*, void*, UInt32, UInt32*, UInt32);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00430070 XB1.2.1 ? PC1.2 0x0042FDD0 PC1.1 0x0042EAA0 PC1.0 0x0042EB70 XB1.0 ?.
    static UInt32 WriteNoSwap(NiBinaryStream*, const void*, UInt32, UInt32*, UInt32);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00430090 XB1.2.1 0x82147A98 PC1.2 0x0042FDF0 PC1.1 0x0042EAC0 PC1.0 0x0042EB90 XB1.0 ?.
    static UInt32 RdSwap(NiBinaryStream* apThis, void* apBuffer, UInt32 aiBytes, UInt32* apComponentSizes, UInt32 aiNumComponents);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00430350 XB1.2.1 0x82147B10 PC1.2 0x004300B0 PC1.1 0x0042EB00 PC1.0 0x0042EBD0 XB1.0 ?.
    static UInt32 WrSwap(NiBinaryStream* apThis, const void* apBuffer, UInt32 aiBytes, UInt32* apComponentSizes, UInt32 aiNumComponents);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTruePosition(UInt32 auiPosition) { iTrueFilePos = auiPosition; iCurrentFilePos = auiPosition; }

    bool bUseAuxBuffer;             // 28. Name src: OR PDB
    bool bAuxBufferActive;              // 29. Xbox: the aux buffer may serve reads. Name src: inferred
    UInt8 pad2A[2];                     // 2A. Name src: inferred
    char* m_pAuxBuffer;                 // 2C. Name src: OR PDB
    SInt32 iAuxTrueFilePos;             // 30. Name src: OR PDB
    UInt32 iAuxBufferMinIndex;                   // 34. Name src: OR PDB
    UInt32 iAuxBufferMaxIndex;                   // 38. Name src: OR PDB
protected:
    char pFileName[0x104];               // 3C. Name src: OR PDB
    SInt32 iResult;                  // 140. Name src: OR PDB
    UInt32 iIOSize;                  // 144. Name src: OR PDB
    UInt32 iTrueFilePos;            // 148. Name src: OR PDB
    UInt32 iCurrentFilePos;                  // 14C. Name src: OR PDB
    UInt32 iFileSize;                // 150. Name src: OR PDB
#ifdef XENON
    _XCONTENT_DATA* m_pDevice;      // 1AC (Xbox offsets: NiFile is 0x80 there). Name src: FNV PDB
#endif
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QTrueFilePos() const { return iTrueFilePos; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* FileName() { return pFileName; }
};

// GLOBAL PC1.2.1 0x00B045D0 XB1.2.1 ? PC1.2 0x00B045D0 PC1.1 0x00AC61A0 PC1.0 0x00AB0BA8 XB1.0 ?. Name src: OR PDB
extern UInt32 uiTESStandardBufferSize;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool BSFile::Exist()
{
#ifdef VIBLIVION
    // A loose file may live inside a mod folder, which the raw access would miss on Windows.
    return port::AccessReadFile(pFileName, 0) != -1;
#else
    return _access(pFileName, 0) != -1;
#endif
}

#endif
