// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenManager.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/Lighting30ShaderProperty.h"
#include "BSShared/BSArchive.h"
#include "BSShared/NiObjectGarbage.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TES.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESTexture.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/FaceGen/BSFaceGenKeyframe.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/GlobalFunc.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/BipedAnim.h"
#include "TESShared/FileIO/BSFileLoader.h"
#include "TESShared/TESNPC.h"
#endif
#ifdef VIBLIVION
#include "RenderThread.h"
#endif

// Specializations defined below, declared before first use (clang).
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator+(const FR2MatrixVTC<float>& arOther) const;
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator-(const FR2MatrixVTC<float>& arOther) const;
template <> FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator=(const FR2MatrixVTC<float>& arSrc);
template <> FR2MatrixVTC<float>::FR2MatrixVTC(const FR2MatrixVTC<float>& arOther);
template <> float FR2MatrixVTC<float>::lengthSqr() const;

// GLOBAL PC1.2.1 0x00B39B84 XB1.2.1 ? PC1.2 0x00B39B84 PC1.1 0x00AF9104 PC1.0 0x00AE0104 XB1.0 ?. Name src: OR PDB
NiCamera* BSFaceGenManager::pWorldCamera;


// Sets the data budget of a type and trims the cached data to it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSFaceGenModelMap::SetMaxDataSize(DataType aDataType, UInt32 auiSize)
{
    uiMaxDataSize[aDataType] = auiSize;
    VerifyData(0);
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009F8CB0 XB1.2.1 ? PC1.2 0x009F89D0 PC1.1 0x009C4CC0 PC1.0 0x009B66A0 XB1.0 ?.
// DEST PC1.2.1 0x00A234C0 XB1.2.1 ? PC1.2 0x00A231E0 PC1.1 0x009F89A0 PC1.0 0x009E7320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120FC XB1.2.1 ? PC1.2 0x00B120FC PC1.1 0x00AF9280 PC1.0 0x00AE0280 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDebugFaceGenMultithreading("bDebugFaceGenMultithreading:Debug", false);
// INIT PC1.2.1 0x009F8D10 XB1.2.1 ? PC1.2 0x009F8A30 PC1.1 0x009C4CE0 PC1.0 0x009B66C0 XB1.0 ?.
// DEST PC1.2.1 0x00A234F0 XB1.2.1 ? PC1.2 0x00A23210 PC1.1 0x009F89B0 PC1.0 0x009E7330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12104 XB1.2.1 ? PC1.2 0x00B12104 PC1.1 0x00AF915C PC1.0 0x00AE015C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDebugFaceGenCriticalSection("bDebugFaceGenCriticalSection:Debug", false);
// INIT PC1.2.1 0x009F8950 XB1.2.1 ? PC1.2 0x009F8670 PC1.1 0x009C4B80 PC1.0 0x009B6560 XB1.0 ?.
// DEST PC1.2.1 0x00A23310 XB1.2.1 ? PC1.2 0x00A23030 PC1.1 0x009F8900 PC1.0 0x009E7280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120B4 XB1.2.1 0x82A74594 PC1.2 0x00B120B4 PC1.1 0x00AF9178 PC1.0 0x00AE0178 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::bUseFaceGenHeads("bUseFaceGenHeads:General", true);
// INIT PC1.2.1 0x009F89B0 XB1.2.1 ? PC1.2 0x009F86D0 PC1.1 0x009C4BA0 PC1.0 0x009B6580 XB1.0 ?.
// DEST PC1.2.1 0x00A23340 XB1.2.1 ? PC1.2 0x00A23060 PC1.1 0x009F8910 PC1.0 0x009E7290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120BC XB1.2.1 ? PC1.2 0x00B120BC PC1.1 0x00AF9170 PC1.0 0x00AE0170 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::bFixNormals("bFixFaceNormals:General", false);
// INIT PC1.2.1 0x009F8A10 XB1.2.1 ? PC1.2 0x009F8730 PC1.1 0x009C4BC0 PC1.0 0x009B65A0 XB1.0 ?.
// DEST PC1.2.1 0x00A23370 XB1.2.1 ? PC1.2 0x00A23090 PC1.1 0x009F8920 PC1.0 0x009E72A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120C4 XB1.2.1 ? PC1.2 0x00B120C4 PC1.1 0x00AF9148 PC1.0 0x00AE0148 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::bUseFaceGenLOD("bUseFaceGenLOD:LOD", false);
// INIT PC1.2.1 0x009F8A70 XB1.2.1 ? PC1.2 0x009F8790 PC1.1 0x009C4BE0 PC1.0 0x009B65C0 XB1.0 ?.
// DEST PC1.2.1 0x00A233A0 XB1.2.1 ? PC1.2 0x00A230C0 PC1.1 0x009F8930 PC1.0 0x009E72B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120CC XB1.2.1 ? PC1.2 0x00B120CC PC1.1 0x00AF9394 PC1.0 0x00AE0394 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::fLodDistance("fLodDistance:LOD", 5e+02f);
// INIT PC1.2.1 0x009F8AD0 XB1.2.1 ? PC1.2 0x009F87F0 PC1.1 0x009C4C00 PC1.0 0x009B65E0 XB1.0 ?.
// DEST PC1.2.1 0x00A233D0 XB1.2.1 ? PC1.2 0x00A230F0 PC1.1 0x009F8940 PC1.0 0x009E72C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120D4 XB1.2.1 ? PC1.2 0x00B120D4 PC1.1 0x00AF939C PC1.0 0x00AE039C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::fTalkingDistance("fTalkingDistance:LOD", 2e+03f);
// INIT PC1.2.1 0x009F8B30 XB1.2.1 ? PC1.2 0x009F8850 PC1.1 0x009C4C20 PC1.0 0x009B6600 XB1.0 ?.
// DEST PC1.2.1 0x00A23400 XB1.2.1 ? PC1.2 0x00A23120 PC1.1 0x009F8950 PC1.0 0x009E72D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120DC XB1.2.1 ? PC1.2 0x00B120DC PC1.1 0x00AF910C PC1.0 0x00AE010C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::bUseMultiThreadedFaceGen("bUseMultiThreadedFaceGen:BackgroundLoad", true);
// INIT PC1.2.1 0x009F8B90 XB1.2.1 ? PC1.2 0x009F88B0 PC1.1 0x009C4C40 PC1.0 0x009B6620 XB1.0 ?.
// DEST PC1.2.1 0x00A23430 XB1.2.1 ? PC1.2 0x00A23150 PC1.1 0x009F8960 PC1.0 0x009E72E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120E4 XB1.2.1 ? PC1.2 0x00B120E4 PC1.1 0x00AF9188 PC1.0 0x00AE0188 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::bUseEyeEnvMapping("bUseEyeEnvMapping:General", true);
// INIT PC1.2.1 0x009F8BF0 XB1.2.1 ? PC1.2 0x009F8910 PC1.1 0x009C4C80 PC1.0 0x009B6660 XB1.0 ?.
// DEST PC1.2.1 0x00A23460 XB1.2.1 ? PC1.2 0x00A23180 PC1.1 0x009F8980 PC1.0 0x009E7300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120EC XB1.2.1 ? PC1.2 0x00B120EC PC1.1 0x00AF9154 PC1.0 0x00AE0154 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::uiMaxEGMDataSize("uiFaceGenMaxEGMDataSize:General", (SInt32)0x04000000);
// INIT PC1.2.1 0x009F8C50 XB1.2.1 ? PC1.2 0x009F8970 PC1.1 0x009C4CA0 PC1.0 0x009B6680 XB1.0 ?.
// DEST PC1.2.1 0x00A23490 XB1.2.1 ? PC1.2 0x00A231B0 PC1.1 0x009F8990 PC1.0 0x009E7310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B120F4 XB1.2.1 ? PC1.2 0x00B120F4 PC1.1 0x00AF911C PC1.0 0x00AE011C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::uiMaxEGTDataSize("uiFaceGenMaxEGTDataSize:General", (SInt32)0x04000000);

// INIT PC1.2.1 0x009F8910 XB1.2.1 ? PC1.2 0x009F8630 PC1.1 0x009C4B60 PC1.0 0x009B6540 XB1.0 ?.
// DEST PC1.2.1 0x00A232F0 XB1.2.1 ? PC1.2 0x00A23010 PC1.1 0x009F88D0 PC1.0 0x009E7250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39C00 XB1.2.1 ? PC1.2 0x00B39C00 PC1.1 0x00AF9200 PC1.0 0x00AE0200 XB1.0 ?. Name src: OR PDB
NiCriticalSection BSFaceGenModelMap::AccessCrit;

// FUNCTION PC1.2.1 0x005512F0 XB1.2.1 0x822ABC20 PC1.2 0x00551670 PC1.1 0x00544280 PC1.0 0x00544950 XB1.0 ?.

// FUNCTION PC1.2.1 0x005504D0 XB1.2.1 ? PC1.2 0x00550760 PC1.1 0x005442A0 PC1.0 0x00544970 XB1.0 ?.

// FUNCTION PC1.2.1 0x00551E80 XB1.2.1 ? PC1.2 0x005522B0 PC1.1 0x00545AA0 PC1.0 0x005460C0 XB1.0 ?.
BSFaceGenModelMap::BSFaceGenModelMap()
    : Map(37, true)
{
    uiMaxDataSize[0] = 0x10000000;
    uiMaxDataSize[1] = 0x10000000;
}

// Adds a model to the map under a path, stamped with the current time (or, with no model, removes the path).
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00551450 XB1.2.1 0x822A48B8 PC1.2 0x00551880 PC1.1 0x00545470 PC1.0 0x00545A90 XB1.0 ?.
void BSFaceGenModelMap::SetAt(const char* apcKey, BSFaceGenModel* apModel)
{
    BSFaceGenModelMap::AccessCrit.Lock();
    NiPointer<Entry> spentry;
    if (!apModel)
    {
        Map.RemoveAt(apcKey);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 return still holding the lock
        BSFaceGenModelMap::AccessCrit.Unlock();
#endif
        return;
    }
    spentry = new Entry;
    spentry->spModel = apModel;
    spentry->uiTime = GetTickCount();
    Map.SetAt(apcKey, spentry);
    VerifyData(spentry);
    BSFaceGenModelMap::AccessCrit.Unlock();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005515B0 XB1.2.1 0x822A4A38 PC1.2 0x005519E0 PC1.1 0x005455E0 PC1.0 0x00545C00 XB1.0 ?.
bool BSFaceGenModelMap::GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel)
{
    BSFaceGenModelMap::AccessCrit.Lock();
    NiPointer<Entry> spentry;
    bool bres = false;
    if (Map.GetAt(apcKey, spentry))
    {
        Entry* pEntry = spentry;
        pEntry->uiTime = GetTickCount();
        aspModel = pEntry->spModel;
        VerifyData(pEntry);
        aspModel->LoadEGMData();
        aspModel->LoadEGTData();
        bres = true;
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
    return bres;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005516B0 XB1.2.1 0x822A4BD8 PC1.2 0x00551AE0 PC1.1 0x005456D0 PC1.0 0x00545CF0 XB1.0 ?.
bool BSFaceGenModelMap::LoadEGMData(BSFaceGenModel* apModel)
{
    NiPointer<Entry> spentry;
    if (!apModel || !apModel->GetEGMFilename() || !strlen(apModel->GetEGMFilename()))
        return false;
    bool bResult = false;
    BSFaceGenModelMap::AccessCrit.Lock();
    if (Map.GetAt(apModel->GetEGMFilename(), spentry)
        || Map.GetAt(apModel->GetEGTFilename(), spentry))
    {
        Entry* pEntry = spentry;
        pEntry->uiTime = GetTickCount();
        VerifyData(pEntry);
        pEntry->spModel->LoadEGMData();
        bResult = true;
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
    return bResult;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005517F0 XB1.2.1 0x822A4D30 PC1.2 0x00551C20 PC1.1 0x00545820 PC1.0 0x00545E40 XB1.0 ?.
bool BSFaceGenModelMap::LoadEGTData(BSFaceGenModel* apModel)
{
    NiPointer<Entry> spentry;
    if (!apModel || !apModel->GetEGTFilename() || !strlen(apModel->GetEGTFilename()))
        return false;
    bool bResult = false;
    BSFaceGenModelMap::AccessCrit.Lock();
    if (Map.GetAt(apModel->GetEGTFilename(), spentry)
        || Map.GetAt(apModel->GetEGMFilename(), spentry))
    {
        Entry* pEntry = spentry;
        pEntry->uiTime = GetTickCount();
        VerifyData(pEntry);
        pEntry->spModel->LoadEGTData();
        bResult = true;
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054F840 XB1.2.1 0x822A4B58 PC1.2 0x0054FAD0 PC1.1 0x00542FD0 PC1.0 0x005436A0 XB1.0 ?.
void BSFaceGenModelMap::RemoveAll()
{
    BSFaceGenModelMap::AccessCrit.Lock();
    Map.RemoveAll();
    BSFaceGenModelMap::AccessCrit.Unlock();
}

// FUNCTION PC1.2.1 0x005513A0 XB1.2.1 ? PC1.2 0x005517D0 PC1.1 0x00544D30 PC1.0 0x00545350 XB1.0 ?.
BSFaceGenModelMap::~BSFaceGenModelMap()
{
    RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054F890 XB1.2.1 0x822A4E88 PC1.2 0x0054FB20 PC1.1 0x00544360 PC1.0 0x00544A30 XB1.0 ?.
UInt32 BSFaceGenModelMap::GetTotalDataSize(DataType aDataType)
{
    NiPointer<Entry> spentry;
    UInt32 size = 0;
    BSFaceGenModelMap::AccessCrit.Lock();
    NiTMapIterator iter = Map.GetFirstPos();
    while (iter)
    {
        const char* pkey;
        Map.GetNext(iter, pkey, spentry);
        switch (aDataType)
        {
        case DATA_TYPE_EGM:
            size += spentry->spModel->GetEGMDataSize();
            break;
        case DATA_TYPE_EGT:
            size += spentry->spModel->GetEGTDataSize();
            break;
        }
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
    return size;
}

// FUNCTION PC1.2.1 0x00551D20 XB1.2.1 0x822A4840 PC1.2 0x00552150 PC1.1 0x00545450 PC1.0 0x00545A70 XB1.0 ?.

// FUNCTION PC1.2.1 0x0054F810 XB1.2.1 0x822AB208 PC1.2 0x0054FAA0 PC1.1 0x00544200 PC1.0 0x005448D0 XB1.0 ?.
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00543E10 PC1.0 0x005444E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0054F7F0 XB1.2.1 ? PC1.2 0x0054FA80 PC1.1 0x00543DF0 PC1.0 0x005444C0 XB1.0 ?.
template class NiTMapBase<DFALL<NiPointer<BSFaceGenModelMap::Entry> >,char const *,NiPointer<BSFaceGenModelMap::Entry> >;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00551320 XB1.2.1 0x822AB170 PC1.2 0x00551750 PC1.1 0x00544B60 PC1.0 0x00545230 XB1.0 ?.
// FUNCTION PC1.2.1 0x00551CB0 XB1.2.1 0x822AB108 PC1.2 0x005520E0 PC1.1 0x005453D0 PC1.0 0x005459F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00550670 XB1.2.1 0x822AB270 PC1.2 0x005509F0 PC1.1 0x00544240 PC1.0 0x00544910 XB1.0 ?.
// FUNCTION PC1.2.1 0x005505B0 XB1.2.1 0x822AB330 PC1.2 0x00550840 PC1.1 0x00543FF0 PC1.0 0x005446C0 XB1.0 ?.
template class NiTMap<char const *,NiPointer<BSFaceGenModelMap::Entry> >;

// FUNCTION PC1.2.1 0x00550620 XB1.2.1 0x822AB398 PC1.2 0x005508B0 PC1.1 0x00544060 PC1.0 0x00544730 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTMap<char const *,NiPointer<BSFaceGenModelMap::Entry> >, NiPointer<BSFaceGenModelMap::Entry> >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < this->m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiPointer<BSFaceGenModelMap::Entry> >* pkItem = this->m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiPointer<BSFaceGenModelMap::Entry> >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x00550690 XB1.2.1 0x822AB2D0 PC1.2 0x00550A10 PC1.1 0x00544260 PC1.0 0x00544930 XB1.0 ?.
template class NiTStringTemplateMap<NiTMap<char const *,NiPointer<BSFaceGenModelMap::Entry> >,NiPointer<BSFaceGenModelMap::Entry> >;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054FE20 XB1.2.1 0x822A6250 PC1.2 0x005500B0 PC1.1 0x00543020 PC1.0 0x005436F0 XB1.0 ?.
void BSFaceGenManager::ClearModelCache()
{
    if (BSFaceGenManager::pInstance && BSFaceGenManager::pInstance->pModelMap)
    {
        BSFaceGenManager::pInstance->pModelMap->RemoveAll();
        delete BSFaceGenManager::pInstance->pModelMap;
        BSFaceGenManager::pInstance->pModelMap = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005508A0 XB1.2.1 0x822A6B80 PC1.2 0x00550C20 PC1.1 0x00543170 PC1.0 0x00543840 XB1.0 ?.
BSFaceGenBaseMorphExtraData* BSFaceGenManager::GetFaceGenBaseMorphExtraData(NiTriBasedGeom* apGeom)
{
    if (!apGeom)
        return 0;
    UInt32 iextraCount = apGeom->GetExtraDataSize();
    if (!iextraCount)
        return 0;
    for (UInt32 iextra = 0; iextra < iextraCount; iextra++)
    {
        NiExtraData* pExtra = apGeom->GetExtraDataAt((UInt16)iextra);
        if (pExtra)
        {
            BSFaceGenBaseMorphExtraData* pmorph = (BSFaceGenBaseMorphExtraData*)NiObject::DynamicCast(&BSFaceGenBaseMorphExtraData::ms_RTTI, pExtra);
            if (pmorph)
                return pmorph;
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005508F0 XB1.2.1 0x822A6C00 PC1.2 0x00550C70 PC1.1 0x005431C0 PC1.0 0x00543890 XB1.0 ?.
void BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(NiTriBasedGeom* apGeom, NiGeometryDataIteratorNiPoint3& arIterator)
{
    BSFaceGenBaseMorphExtraData* pmorphBase = GetFaceGenBaseMorphExtraData(apGeom);
    if (!pmorphBase || !arIterator.m_pvCurrentPosition)
        return;
    NiGeometryDataIteratorNiPoint3 iter = arIterator;
    UInt32 i = 0;
    NiPoint3* psrc = pmorphBase->GetVertices();
    for (; i < apGeom->GetModelData()->GetVertexCount(); i++)
    {
        *(NiPoint3*)iter.m_pvCurrentPosition = psrc[i];
        iter.m_pvCurrentPosition = (char*)iter.m_pvCurrentPosition + iter.m_iStride;
    }
    if ((apGeom->GetModelData())->GetVertices())
        (apGeom->GetModelData())->MarkAsChanged(1);
#ifdef VIBLIVION
    FaceGenHoldChanged(apGeom->GetModelData());   // the morphs after this write the same vertices this frame
#endif
}

#ifdef VIBLIVION
static NiGeometryData* s_apFaceChanged[256];   // about 6 per head; when full, main waits for the render thread
static UInt32 s_uiFaceChanged;
void FaceGenHoldChanged(NiGeometryData* apData)
{
    if (!apData || !apData->GetVertices() || apData->GetConsistency() != NiGeometryData::MUTABLE)
        return;   // retail marks none without vertices; VOLATILE is repacked every draw anyway
    if (!RenderThreadBusyOnMain())
    {
        apData->MarkAsChanged(NiGeometryData::VERTEX_MASK);   // a draw that ended after the write may have cleared it
        return;
    }
    for (UInt32 i = 0; i < s_uiFaceChanged; i++)
    {
        if (s_apFaceChanged[i] == apData)
            return;
    }
    if (s_uiFaceChanged == sizeof(s_apFaceChanged) / sizeof(s_apFaceChanged[0]))
    {
        RenderThreadTouch(RT_TOUCH_GENERAL);   // the sync marks the held ones
        apData->MarkAsChanged(NiGeometryData::VERTEX_MASK);
        return;
    }
    apData->IncRefCount();   // a head freed before the sync
    s_apFaceChanged[s_uiFaceChanged++] = apData;
}
void FaceGenApplyChanged()
{
    UInt32 uiCount = s_uiFaceChanged;
    s_uiFaceChanged = 0;
    for (UInt32 i = 0; i < uiCount; i++)
    {
        s_apFaceChanged[i]->MarkAsChanged(NiGeometryData::VERTEX_MASK);
        s_apFaceChanged[i]->DecRefCount();
    }
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054FF60 XB1.2.1 0x822A6ED8 PC1.2 0x005501F0 PC1.1 0x00544820 PC1.0 0x00544EF0 XB1.0 ?.
const char* BSFaceGenManager::GetAsNIFFile(BSStringT<char>& aOutFilename, const char* apModel)
{
    char porigFilename[260];
    char pfinalFilename[260];
    if (!apModel)
        return 0;
    strcpy(porigFilename, apModel);
    char* pextension = strrchr(porigFilename, '.');
    if (!pextension)
        return 0;
    *pextension = 0;
    sprintf(pfinalFilename, "%s.nif", porigFilename);
    aOutFilename.Set(pfinalFilename, 0);
    return aOutFilename.m_data;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004783A0 XB1.2.1 0x821A7698 PC1.2 0x004781C0 PC1.1 0x00470FB0 PC1.0 0x00471050 XB1.0 ?.
NiTexture* BSFaceGenManager::GetDefaultDetailModulationTexture()
{
    return BSFaceGenManager::pInstance ? BSFaceGenManager::pInstance->spDefaultDetailMod : NiPointer<NiTexture>();
}

bool fanReadCtlFile(const std::string& fname, UInt32& basisKeyGeo, UInt32& basisKeyTex, UInt32 basisSize[][2],
    FanLinCtlGrpS& linCtl, FanGenCtlsGrpC& genCtl);

// FUNCTION PC1.2.1 0x00553140 XB1.2.1 0x822A55E0 PC1.2 0x005535B0 PC1.1 0x00546D10 PC1.0 0x00547320 XB1.0 ?.
BSFaceGenManager::BSFaceGenManager()
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    : BackgroundLoader(true, 0, 1, 0, 1)
#endif
{
    bool bFailed = !fanReadCtlFile(std::string("FaceGen\\si.ctl"), FgData.egmKey, FgData.egtKey, iBasisSize,
        LinCtrls, GenCtrls);
    if (bFailed)
    {
        bFailed = !fanReadCtlFile(std::string("FaceGen\\si.ctl"), FgData.egmKey, FgData.egtKey, iBasisSize,
            LinCtrls, GenCtrls);
        if (bFailed)
            Warning("Unable to load CTL file");
    }
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
        {
            std::vector<FanLinCtlS>& rEntries = LinCtrls.grp[i][j];
            FR2MatrixVTC<float>& rCoords = FgData.coord[i][j];
            if (rEntries.size())
            {
                FanLinCtlS* pctl = &rEntries[0];
                if (pctl)
                    rCoords.resize(pctl->ctl.numCols(), pctl->ctl.numRows());
            }
            else
                rCoords.resize(0, 0);
        }
    }
    pModelMap = 0;
    NiAlphaProperty* pAlpha = new NiAlphaProperty;
    spHairTeethAlphaProp = pAlpha;
    spHairTeethAlphaProp->SetAlphaTesting(true);
    spHairTeethAlphaProp->SetTestMode(NiAlphaProperty::TEST_GREATER);
    spHairTeethAlphaProp->SetTestRef(100);
    {
        NiPixelData* pData = new NiPixelData(32, 32, NiPixelFormat::RGB24, 1, 1);
        UInt8* pPixel = pData->GetPixels();
        for (UInt32 y = 0; y < 32; y++)
        {
            for (UInt32 x = 0; x < 32; x++)
            {
                pPixel[(y * 32 + x) * 3 + 0] = 0x80;
                pPixel[(y * 32 + x) * 3 + 1] = 0x80;
                pPixel[(y * 32 + x) * 3 + 2] = 0x80;
            }
        }
        pData->MarkAsChanged();
        spDefaultBaseMod = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
    }
    {
        NiPixelData* pData = new NiPixelData(32, 32, NiPixelFormat::RGB24, 1, 1);
        UInt8* pPixel = pData->GetPixels();
        for (UInt32 y = 0; y < 32; y++)
        {
            for (UInt32 x = 0; x < 32; x++)
            {
                pPixel[(y * 32 + x) * 3 + 0] = 0x40;
                pPixel[(y * 32 + x) * 3 + 1] = 0x40;
                pPixel[(y * 32 + x) * 3 + 2] = 0x40;
            }
        }
        pData->MarkAsChanged();
        spDefaultDetailMod = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
    }
}

// Implicit destructor of the LinCtrls member, called by the ctor/dtor unwind.
// FUNCTION PC1.2.1 0x00552FF0 XB1.2.1 ? PC1.2 0x00553460 PC1.1 0x00546BC0 PC1.0 0x005471D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00553000 XB1.2.1 ? PC1.2 0x00553470 PC1.1 0x00546BD0 PC1.0 0x005471E0 XB1.0 ?.
BSFaceGenManager::~BSFaceGenManager()
{
    BSFaceGenManager::ClearModelCache();
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00547130 PC1.0 0x00547740 XB1.0 ? BSFaceGenManager::`scalar deleting destructor'.

// Deletes the manager instance.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005535D0 XB1.2.1 ? PC1.2 0x00553A40 PC1.1 0x00542B90 PC1.0 0x00543260 XB1.0 ?.
void BSFaceGenManager::DestroySystem()
{
    if (BSFaceGenManager::pInstance)
    {
        delete BSFaceGenManager::pInstance;
        BSFaceGenManager::pInstance = NULL;
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0054F6C0 XB1.2.1 0x82159B90 PC1.2 0x0054F800 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054FE70 XB1.2.1 ? PC1.2 0x00550100 PC1.1 0x00544760 PC1.0 0x00544E30 XB1.0 ?.
void BSFaceGenManager::UnloadAllCachedEGMAndEGTData()
{
    if (BSFaceGenManager::pInstance && BSFaceGenManager::pInstance->pModelMap)
    {
        BSFaceGenManager::pInstance->pModelMap->UnloadAllEGMAndEGTData();
    }
}

// GLOBAL PC1.2.1 0x00B39D80 XB1.2.1 0x82AF396C PC1.2 0x00B39D80 PC1.1 0x00AF93B0 PC1.0 0x00AE03B0 XB1.0 ?. Name src: inferred
bool g_bPrecacheFaceGenGeometry;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00551140 XB1.2.1 0x822AA1E0 PC1.2 0x005514C0 PC1.1 0x00543C80 PC1.0 0x00544350 XB1.0 ?.
void BSFaceGenManager::PrecacheGeometry(NiObject* apObject, UInt32 auiIndex)
{
    if (!g_bPrecacheFaceGenGeometry || !apObject)
        return;
    NiGeometry* pGeometry = apObject->IsTriBasedGeom();
    BSShaderManager::SDInfo* pValue = BSShaderManager::GetSDInfo(auiIndex);
    if (pValue && pGeometry && pGeometry->GetModelData() && !pGeometry->GetSkinInstance())
    {
        pGeometry->GetModelData()->SetConsistency(NiGeometryData::STATIC);
        pGeometry->GetModelData()->SetCompressFlags(0x1F);
        NiRenderer::GetRenderer()->PrecacheGeometry(pGeometry, 0, 0, (NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pValue->spShaderDecl);
        ((NiDX9Renderer*)NiRenderer::GetRenderer())->PerformPrecache();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00551A00 XB1.2.1 0x822A70E8 PC1.2 0x00551E30 PC1.1 0x00544EB0 PC1.0 0x005454D0 XB1.0 ?.
const char* BSFaceGenManager::GetAsNearestDetailDDSFile(BSStringT<char>& aOutFilename, SEX aeSex, UInt8 acAge, const char* apModel)
{
    char porigFilename[260];
    char cSex = 'M';
    SInt32 iAge = acAge;
    if (!apModel || iAge > 100 || aeSex >= SEX_COUNT)
        return 0;
    strcpy(porigFilename, apModel);
    char* pExt = strrchr(porigFilename, '.');
    if (!pExt)
        return 0;
    *pExt = 0;
    if (aeSex == SEX_FEMALE)
        cSex = 'F';
    aOutFilename.SPrintF("Textures\\%s%c%d.dds", porigFilename, cSex, iAge);
    const char* pName = aOutFilename.m_data;
    if (FileFinder::pFinder && FileFinder::pFinder->Exist(pName, 0, 0, 0xFFFFFFFF))
        return aOutFilename.m_data;
    iAge = iAge / 10 * 10;
    do
    {
        aOutFilename.SPrintF("Textures\\%s%c%d.dds", porigFilename, cSex, iAge);
        pName = aOutFilename.m_data;
        if (FileFinder::pFinder && FileFinder::pFinder->Exist(pName, 0, 0, 0xFFFFFFFF))
            return aOutFilename.m_data;
        iAge -= 10;
    } while (iAge >= 0);
    aOutFilename.Set("", 0);
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00553550 XB1.2.1 0x822A5D18 PC1.2 0x005539C0 PC1.1 0x00547150 PC1.0 0x00547760 XB1.0 ?.
void BSFaceGenManager::InitializeSystem()
{
    if (!BSFaceGenManager::pInstance)
    {
        BSFaceGenManager::pInstance = new BSFaceGenManager;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (GetUseMultiThreading())
            GetInstance()->BackgroundLoadActivate("FaceGen", 3);
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00553600 XB1.2.1 ? PC1.2 0x00553A70 PC1.1 0x005471F0 PC1.0 0x00547800 XB1.0 ?.
BSFaceGenManager* BSFaceGenManager::GetInstance()
{
    if (!BSFaceGenManager::pInstance)
        InitializeSystem();
    return BSFaceGenManager::pInstance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00551930 XB1.2.1 ? PC1.2 0x00551D60 PC1.1 0x00545970 PC1.0 0x00545F90 XB1.0 ?.
bool BSFaceGenManager::LoadEGMData(BSFaceGenModel* apModel)
{
    if (!BSFaceGenManager::pInstance)
        return false;
    if (!BSFaceGenManager::pInstance->pModelMap)
        return false;
    return BSFaceGenManager::pInstance->pModelMap->LoadEGMData(apModel);
}

// The EGT twin of LoadEGMData.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00551960 XB1.2.1 ? PC1.2 0x00551D90 PC1.1 0x005459A0 PC1.0 0x00545FC0 XB1.0 ?.
bool BSFaceGenManager::LoadEGTData(BSFaceGenModel* apModel)
{
    if (!BSFaceGenManager::pInstance)
        return false;
    if (!BSFaceGenManager::pInstance->pModelMap)
        return false;
    return BSFaceGenManager::pInstance->pModelMap->LoadEGTData(apModel);
}

// First value of a morph record times a coordinate table, or 0 without tables.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005538F0 XB1.2.1 0x822A6358 PC1.2 0x00553D60 PC1.1 0x00547480 PC1.0 0x00547A90 XB1.0 ?.
float BSFaceGenManager::GetFaceCoordValue(const FaceGenData* apCoord, FanTypeE aeFanType, FanSymmE aeFanSymm, UInt32 aiCtrlID)
{
    float fcurrpos = 0.0f;
    if (apCoord)
    {
                if (aiCtrlID < GetInstance()->LinCtrls.grp[aeFanType][aeFanSymm].size())
        {
                        fcurrpos = (GetInstance()->LinCtrls.grp[aeFanType][aeFanSymm][aiCtrlID].ctl * (*apCoord)[aeFanType][aeFanSymm]).GetValues()[0];
        }
    }
    return fcurrpos;
}

// Sets a morph of a coordinate table to a value: adds the morph's basis, scaled by the change, to the table.
// The counterpart of GetFaceCoordValue.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005539E0 XB1.2.1 0x822A6480 PC1.2 0x00553E50 PC1.1 0x00547560 PC1.0 0x00547B70 XB1.0 ?.
void BSFaceGenManager::SetFaceCoordValue(FaceGenData* apCoord, FanTypeE aeFanType, FanSymmE aeFanSymm, UInt32 aiCtrlID, float afValue)
{
    if (!apCoord)
        return;
        if (aiCtrlID < GetInstance()->LinCtrls.grp[aeFanType][aeFanSymm].size())
    {
        float fcurrpos = BSFaceGenManager::GetFaceCoordValue(apCoord, aeFanType, aeFanSymm, aiCtrlID);
        float fdelta = afValue - fcurrpos;
                (*apCoord)[aeFanType][aeFanSymm] += GetInstance()->LinCtrls.grp[aeFanType][aeFanSymm][aiCtrlID].ctl.transpose().operator*(fdelta);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00553B30 XB1.2.1 0x822A65B8 PC1.2 0x00553FA0 PC1.1 0x005476A0 PC1.0 0x00547CB0 XB1.0 ?.
CPP_INLINE float BSFaceGenManager::GetFaceCoordAttribute(const FaceGenData* apCoord, FanAttribE aeFanAttribute, FanTypeE aeFanType)
{
    if (!BSFaceGenManager::pInstance)
        BSFaceGenManager::InitializeSystem();
    return BSFaceGenManager::pInstance->GenCtrls.getAttribute(FANRACE_ALL, aeFanAttribute, aeFanType, *apCoord);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSFaceGenManager::SetFaceCoordAttributes(FaceGenData* data, FanTypeE control, float* apValues)
{
    if (!BSFaceGenManager::pInstance)
        BSFaceGenManager::InitializeSystem();
    BSFaceGenManager::pInstance->GenCtrls.setAttributes(FANRACE_ALL, control, apValues, *data);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00555A00 XB1.2.1 ? PC1.2 0x00555E70 PC1.1 0x0054A600 PC1.0 0x0054AC10 XB1.0 ?.
void BSFaceGenManager::SetFaceCoordAttribute(FaceGenData* apCoord, FanAttribE aeFanAttribute, FanTypeE aeFanType, float afValue)
{
    float values[2];
    for (SInt32 i = 0; i < 2; i++)
    {
        if (i == aeFanAttribute)
            values[i] = afValue;
        else
            values[i] = GetFaceCoordAttribute(apCoord, (FanAttribE)i, aeFanType);
    }
    SetFaceCoordAttributes(apCoord, aeFanType, values);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00553B70 XB1.2.1 0x822A6608 PC1.2 0x00553FE0 PC1.1 0x005476E0 PC1.0 0x00547CF0 XB1.0 ?.
void BSFaceGenManager::RandomizeFaceGenetic(float afVariation, FaceGenData* apBaseFaceCoord, FaceGenData* apOutCoord)
{
    if (apOutCoord && apBaseFaceCoord)
    {
        if (!BSFaceGenManager::pInstance)
            BSFaceGenManager::InitializeSystem();
        BSFaceGenManager::pInstance->GenCtrls.geneticRandom(afVariation, *apBaseFaceCoord, *apOutCoord);
    }
}

// The original returns the string data; callers here take it as the string. Null on failure.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054FEB0 XB1.2.1 0x822A6E28 PC1.2 0x00550140 PC1.1 0x00544780 PC1.0 0x00544E50 XB1.0 ?.
const char* BSFaceGenManager::GetAsEGMFile(BSStringT<char>& aOutFilename, const char* apModel)
{
    char porigFilename[260];
    char pfinalFilename[260];
    if (!apModel)
        return 0;
    strcpy(porigFilename, apModel);
    char* pextension = strrchr(porigFilename, '.');
    if (!pextension)
        return 0;
    *pextension = 0;
    sprintf(pfinalFilename, "%s.egm", porigFilename);
    aOutFilename.Set(pfinalFilename, 0);
    return aOutFilename.m_data;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00550010 XB1.2.1 0x822A6F88 PC1.2 0x005502A0 PC1.1 0x005448C0 PC1.0 0x00544F90 XB1.0 ?.
const char* BSFaceGenManager::GetAsTRIFile(BSStringT<char>& aOutFilename, const char* apModel)
{
    char porigFilename[260];
    char pfinalFilename[260];
    if (!apModel)
        return 0;
    strcpy(porigFilename, apModel);
    char* pextension = strrchr(porigFilename, '.');
    if (!pextension)
        return 0;
    *pextension = 0;
    sprintf(pfinalFilename, "%s.tri", porigFilename);
    aOutFilename.Set(pfinalFilename, 0);
    return aOutFilename.m_data;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005500C0 XB1.2.1 0x822A7038 PC1.2 0x00550350 PC1.1 0x00544960 PC1.0 0x00545030 XB1.0 ?.
const char* BSFaceGenManager::GetAsEGTFile(BSStringT<char>& aOutFilename, const char* apModel)
{
    char porigFilename[260];
    char pfinalFilename[260];
    if (!apModel)
        return 0;
    strcpy(porigFilename, apModel);
    char* pextension = strrchr(porigFilename, '.');
    if (!pextension)
        return 0;
    *pextension = 0;
    sprintf(pfinalFilename, "%s.egt", porigFilename);
    aOutFilename.Set(pfinalFilename, 0);
    return aOutFilename.m_data;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00550170 XB1.2.1 0x822ABB98 PC1.2 0x00550400 PC1.1 0x00544A00 PC1.0 0x005450D0 XB1.0 ?.
const char* BSFaceGenManager::GetAsNIFFileHighLOD(BSStringT<char>& aOutFilename, const char* apModel)
{
    char porigFilename[260];
    char pfinalFilename[260];
    if (!apModel)
        return 0;
    strcpy(porigFilename, apModel);
    char* pSep = strrchr(porigFilename, '_');
    if (!pSep)
        return apModel;
    *pSep = 0;
    sprintf(pfinalFilename, "%s.nif", porigFilename);
    aOutFilename.Set(pfinalFilename, 0);
    return aOutFilename.m_data;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00551B40 XB1.2.1 0x822A7270 PC1.2 0x00551F70 PC1.1 0x00545000 PC1.0 0x00545620 XB1.0 ?.
const char* BSFaceGenManager::GetAsNIFFileLowLOD(BSStringT<char>& aOutFilename, const char* apModel)
{
    BSStringT<char> pcheckFilename;
    char porigFilename[260];
    char pfinalFilename[260];
    if (!apModel)
        return 0;
    strcpy(porigFilename, apModel);
    char* pexists = strchr(porigFilename, '_');
    if (pexists)
    {
        aOutFilename.Set(porigFilename, 0);
        return apModel;
    }
    char* pextension = strrchr(porigFilename, '.');
    if (!pextension)
        return apModel;
    *pextension = 0;
    sprintf(pfinalFilename, "%s_50.NIF", porigFilename);
    aOutFilename.Set(pfinalFilename, 0);
    pcheckFilename.SPrintF("Meshes\\%s", aOutFilename.String());
    FileFinder::FILE_LOCATION eLocation = FileFinder::NOTFOUND;
    if (FileFinder::pFinder)
        eLocation = FileFinder::pFinder->Exist(pcheckFilename.m_data, 0, 0, 0xFFFFFFFF);
    if (eLocation == FileFinder::NOTFOUND)
        return 0;
    return aOutFilename.m_data;
}

// Instantiated here: NiTMapBase<...BSFaceGenModelMap::Entry>::GetNext.

// Guards the unload passes over the model map.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: delete lock
// INIT PC1.2.1 0x009F8930 XB1.2.1 ? PC1.2 0x009F8650 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A232D0 XB1.2.1 ? PC1.2 0x00A22FF0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39C80 XB1.2.1 ? PC1.2 0x00B39C80 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
BSCriticalSection BSFaceGenModelMap::DeleteCrit;
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x0054F9C0 XB1.2.1 0x822A4FB0 PC1.2 0x0054FC50 PC1.1 0x00544480 PC1.0 0x00544B50 XB1.0 ?.
void BSFaceGenModelMap::UnloadAllEGMAndEGTData()
{
    NiPointer<Entry> spentry;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: the unload pass runs under the delete lock.
    if (!BSFaceGenModelMap::DeleteCrit.TryEnter("BSFaceGenModelMap::UnloadAllEGMAndEGTData()"))
        return;
#endif
    BSFaceGenModelMap::AccessCrit.Lock();
    NiTMapIterator iter = Map.GetFirstPos();
    while (iter)
    {
        const char* pkey;
        Map.GetNext(iter, pkey, spentry);
        if (spentry && spentry->spModel)
        {
            spentry->spModel->UnloadEGMData();
            spentry->spModel->UnloadEGTData();
        }
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    BSFaceGenModelMap::DeleteCrit.Leave();
#endif
}

// Name src: OR PDB.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// FUNCTION PC1.2.1 0x0054FB00 XB1.2.1 0x822A50E8 PC1.2 0x0054FD90 PC1.1 - PC1.0 - XB1.0 ?.
void BSFaceGenModelMap::UnloadAllMeshData()
{
    NiPointer<Entry> spentry;
    if (!BSFaceGenModelMap::DeleteCrit.TryEnter("BSFaceGenModelMap::UnloadAllEGMAndEGTData()"))
        return;
    BSFaceGenModelMap::AccessCrit.Lock();
    NiTMapIterator iter = Map.GetFirstPos();
    while (iter)
    {
        const char* pKey;
        Map.GetNext(iter, pKey, spentry);
        if (spentry && spentry->spModel)
            spentry->spModel->UnloadMeshData();
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
    BSFaceGenModelMap::DeleteCrit.Leave();
}
#endif

// Unloads the data of one type from the least recently used model that has some, other than apKeep.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0054FC30 XB1.2.1 0x822A5410 PC1.2 0x0054FEC0 PC1.1 0x005445A0 PC1.0 0x00544C70 XB1.0 ?.
void BSFaceGenModelMap::FreeLRUData(DataType aDataType, Entry* aspNewEntry)
{
    const char* pKey = 0;
    const char* pLRUKey = 0;
    NiPointer<Entry> spentry;
    NiPointer<Entry> spLRU;
    UInt32 curTime = GetTickCount();
    BSFaceGenModelMap::AccessCrit.Lock();
    NiTMapIterator iter = Map.GetFirstPos();
    while (iter)
    {
        Map.GetNext(iter, pKey, spentry);
        if (spentry == aspNewEntry)
            continue;
        UInt32 dataSize;
        switch (aDataType)
        {
        case DATA_TYPE_EGM:
            dataSize = spentry->spModel->GetEGMDataSize();
            break;
        case DATA_TYPE_EGT:
            dataSize = spentry->spModel->GetEGTDataSize();
            break;
        default:
            dataSize = 0;
            break;
        }
        if (!dataSize)
            continue;
        if (!spLRU)
        {
            spLRU = spentry;
            pLRUKey = pKey;
        }
        else if (curTime - spentry->uiTime > curTime - spLRU->uiTime)
        {
            spLRU = spentry;
            pLRUKey = pKey;
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: unload under the delete lock
    if (spLRU && BSFaceGenModelMap::DeleteCrit.TryEnter("BSFaceGenModelMap::FreeLRUData()"))
#else
    if (spLRU)
#endif
    {
        switch (aDataType)
        {
        case DATA_TYPE_EGM:
            spLRU->spModel->UnloadEGMData();
            break;
        case DATA_TYPE_EGT:
            spLRU->spModel->UnloadEGTData();
            break;
        }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        BSFaceGenModelMap::DeleteCrit.Leave();
#endif
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
}


// Drops the cached body textures of an NPC from the texture palette.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00550240 XB1.2.1 0x822AA2C0 PC1.2 0x005504D0 PC1.1 0x00543D10 PC1.0 0x005443E0 XB1.0 ?.
void BSFaceGenManager::ClearBodyTexturesFromPalette(UInt32 aiID)
{
    char modTextureName[0x40];
    sprintf(modTextureName, "%08X", aiID);
    strcpy(modTextureName + 8, "ModUpperBodyFemale");
    spTexturePalette->RemoveTexture(modTextureName);
    strcpy(modTextureName + 8, "ModUpperBodyMale");
    spTexturePalette->RemoveTexture(modTextureName);
    strcpy(modTextureName + 8, "ModBody");
    spTexturePalette->RemoveTexture(modTextureName);
}


// Returns the default face coordinates.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005538D0 XB1.2.1 ? PC1.2 0x00553D40 PC1.1 0x00547460 PC1.0 0x00547A70 XB1.0 ?.
FaceGenData* BSFaceGenManager::GetFaceGenCoord()
{
    if (!BSFaceGenManager::pInstance)
        BSFaceGenManager::InitializeSystem();
    return &BSFaceGenManager::pInstance->FgData.coord;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005506B0 XB1.2.1 0x822A5258 PC1.2 0x00550A30 PC1.1 0x00544DD0 PC1.0 0x005453F0 XB1.0 ?.
void BSFaceGenModelMap::VerifyData(Entry* aspNewEntry)
{
    UInt32 size = 0;
    BSFaceGenModelMap::AccessCrit.Lock();
    for (UInt32 cnt = 0; cnt < NUM_DATA_TYPES; cnt++)
    {
        if (aspNewEntry)
        {
            switch (cnt)
            {
            case DATA_TYPE_EGM:
                if (aspNewEntry->spModel->GetEGMDataSize() > 0)
                    continue;
                size = aspNewEntry->spModel->GetEstimatedEGMDataSize();
                break;
            case DATA_TYPE_EGT:
                if (aspNewEntry->spModel->GetEGTDataSize() > 0)
                    continue;
                size = aspNewEntry->spModel->GetEstimatedEGTDataSize();
                break;
            default:
                size = 0;
                break;
            }
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 compare against the first total
        UInt32 totalSizePrev = GetTotalDataSize((DataType)cnt);
        UInt32 totalSize = totalSizePrev;
        while (totalSize + size > GetMaxDataSize((DataType)cnt))
        {
            FreeLRUData((DataType)cnt, aspNewEntry);
            totalSize = GetTotalDataSize((DataType)cnt);
            if (totalSize == totalSizePrev)
                break;
        }
#else
        UInt32 totalSize = GetTotalDataSize((DataType)cnt);
        while (totalSize + size > GetMaxDataSize((DataType)cnt))
        {
            UInt32 totalSizePrev = totalSize;
            FreeLRUData((DataType)cnt, aspNewEntry);
            totalSize = GetTotalDataSize((DataType)cnt);
            if (totalSize == totalSizePrev)
                break;
        }
#endif
    }
    BSFaceGenModelMap::AccessCrit.Unlock();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054FE90 XB1.2.1 ? PC1.2 0x00550120 PC1.1 F0x00544760 PC1.0 F0x00544E30 XB1.0 ?.
void BSFaceGenManager::UnloadAllCachedModelMeshData()
{
    if (BSFaceGenManager::pInstance && BSFaceGenManager::pInstance->pModelMap)
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: 1.0/1.1 drop the EGM/EGT data instead
        BSFaceGenManager::pInstance->pModelMap->UnloadAllMeshData();
#else
        BSFaceGenManager::pInstance->pModelMap->UnloadAllEGMAndEGTData();
#endif
}

// FUNCTION PC1.2.1 0x00551310 XB1.2.1 ? PC1.2 0x00551690 PC1.1 0x00544BB0 PC1.0 0x00545280 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00553620 XB1.2.1 0x822A5EF0 PC1.2 0x00553A90 PC1.1 0x00547210 PC1.0 0x00547820 XB1.0 ?.
BSFaceGenModel* BSFaceGenManager::GetFaceGenModel(const char* apEGMFilename, const char* apNIFFilename, const char* apTRIFilename, const char* apEGTFilename, bool abAllowCreate, bool abIsHair)
{
    NiPointer<BSFaceGenModel> spnewModel;
    if (!apEGMFilename && !apEGTFilename)
        return 0;
    if (!GetInstance()->pModelMap)
    {
        BSFaceGenModelMap* pMap = new BSFaceGenModelMap;
        GetInstance()->pModelMap = pMap;
        GetInstance()->pModelMap->SetMaxDataSize(BSFaceGenModelMap::DATA_TYPE_EGM, BSFaceGenManager::uiMaxEGMDataSize);
        GetInstance()->pModelMap->SetMaxDataSize(BSFaceGenModelMap::DATA_TYPE_EGT, BSFaceGenManager::uiMaxEGTDataSize);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (apEGMFilename)
    {
        if (GetInstance()->pModelMap->GetAt(apEGMFilename, spnewModel))
            return spnewModel;
    }
    else if (apEGTFilename && GetInstance()->pModelMap->GetAt(apEGTFilename, spnewModel))
        return spnewModel;
#else
    if (apEGMFilename)
    {
        if (GetInstance()->pModelMap->GetAt(apEGMFilename, spnewModel))
        {
            BSFaceGenModel* pModel = spnewModel;
            if (!pModel->MeshDataExists())
                pModel->LoadModel(apEGMFilename, apNIFFilename, apTRIFilename, apEGTFilename, abIsHair);
            return pModel;
        }
    }
    else if (apEGTFilename)
    {
        if (GetInstance()->pModelMap->GetAt(apEGTFilename, spnewModel))
        {
            BSFaceGenModel* pModel = spnewModel;
            if (!pModel->MeshDataExists())
                pModel->LoadModel(apEGMFilename, apNIFFilename, apTRIFilename, apEGTFilename, abIsHair);
            return pModel;
        }
    }
#endif
    if (abAllowCreate)
    {
        spnewModel = new BSFaceGenModel;
        if (spnewModel->LoadModel(apEGMFilename, apNIFFilename, apTRIFilename, apEGTFilename, abIsHair))
            GetInstance()->pModelMap->SetAt(apEGMFilename ? apEGMFilename : apEGTFilename, spnewModel);
        else
            spnewModel = 0;
    }
    return spnewModel;
}

class NiTexture;


// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSFaceGenManager::PrecacheFaceGeometry(NiAVObject* apObj, UInt32 aiShaderIndex)
{
    BSShaderManager::PrepareObject(apObj, aiShaderIndex, 1, 1);
}

// Applies the NPC's age, base and normal textures and the shader levels to each head part of a face node, then
// the eye and hair settings.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005551C0 XB1.2.1 0x822A9478 PC1.2 0x00555630 PC1.1 0x00548D80 PC1.0 0x00549390 XB1.0 ?.
void BSFaceGenManager::PrepareHeadForShaders(BSFaceGenNiNode* apNode, FaceGenNpcData& arNpcData)
{
    UInt32 ipart = 0;
    // The first three paths are never used.
    BSStringT<char> fileFIM;
    BSStringT<char> fileEGM;
    BSStringT<char> fileTRI;
    BSStringT<char> fileDetail;
    BSStringT<char> fileNormal;
    NiPointer<NiTexture> sptexNormal;
    NiPointer<NiTexture> sptexBaseMod;
    NiPointer<NiTexture> sptexDetailMod;
    FaceGenNpcData* apData = &arNpcData;
    if (!apNode || !apData)
        return;
    float fAge = BSFaceGenManager::GetFaceCoordAttribute(&apData->FaceCoord, FANATT_AGE, FANTYPE_GEO);
    SInt8 cAge = (SInt8)floor((double)fAge);
    for (UInt32 i = 0; i < 9; i++)
    {
        fileDetail.Set("", 0);
        if (i == 2)
        {
            if (!apData->eSex)
                continue;
            ipart = 0xE;
        }
        else if (i == 1)
        {
            if (apData->eSex == 1)
                continue;
            ipart = 0xE;
        }
        else
        {
            if (i == 7 || i == 8)
                continue;
            ipart = 1;
            if (i == 0)
                ipart = 0xE;
        }
        if (!apData->pModel.m_pBase[i] || !apData->pTexture.m_pBase[i])
            continue;
        NiAVObject* pPart = apNode->GetObjectByName(apData->pHeadPartNodeName.m_pBase[i]);
        if (!pPart)
            continue;
        NiTriBasedGeom* pgeom = pPart->IsTriBasedGeom();
        if (!pgeom)
            continue;
        BSFaceGenModel* pmodelFG = BSFaceGenManager::GetFaceGenModel(pgeom);
        if (!pmodelFG)
            continue;
        PrecacheFaceGeometry(pPart, ipart);
        BSShaderPPLightingProperty* pshaderpropLighting = (BSShaderPPLightingProperty*)pPart->GetProperty(NiProperty::SHADE);
        if (!pshaderpropLighting || pshaderpropLighting->GetShaderPropertyType() < 5 || pshaderpropLighting->GetShaderPropertyType() > 10)
            continue;
        if (apData->spTexBaseMod.m_usSize && apData->bFaceGenTexturing)
            sptexBaseMod = apData->spTexBaseMod.m_pBase[i];
        bool bAged = false;
        if (i == 0 && cAge >= 0)
        {
            const char* pName = apData->pTexture.m_pBase[0]->TextureName.m_data;
            if (BSFaceGenManager::GetAsNearestDetailDDSFile(fileDetail, apData->eSex, cAge, pName ? pName : ""))
            {
                if (!apData->spTexBaseMod.m_usSize || !apData->spTexBaseMod.m_pBase[0])
                    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                        // 1.2 change: mesh texturing is done under the face gen model map lock.
                        BSFaceGenModelMap::AccessCrit.Lock();
#endif
                        pmodelFG->ApplyCoordinateTexturingToMesh((FaceGenData*)apData, sptexBaseMod, 0);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                        BSFaceGenModelMap::AccessCrit.Unlock();
#endif
                    }
                sptexDetailMod = tes->CreateTextureImage(fileDetail.m_data, false, false);
                TESTexture::GetAsNormalFile(fileNormal, fileDetail.m_data);
                bAged = true;
            }
        }
        if (!bAged)
        {
            if (!apData->spTexBaseMod.m_usSize || !apData->spTexBaseMod.m_pBase[i])
                {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                    // 1.2 change: mesh texturing is done under the face gen model map lock.
                    BSFaceGenModelMap::AccessCrit.Lock();
#endif
                    pmodelFG->ApplyCoordinateTexturingToMesh((FaceGenData*)apData, sptexBaseMod, 0);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                    BSFaceGenModelMap::AccessCrit.Unlock();
#endif
                }
            apData->pTexture.m_pBase[i]->GetAsNormalFile(fileNormal);
        }
        if (fileNormal.m_data)
            sptexNormal = tes->CreateTextureImage(fileNormal.m_data, true, false);
        if (sptexNormal)
        {
            pshaderpropLighting->SetNormalTexture(0, sptexNormal);
            NiPixelFormat::Format eFormat = sptexNormal->GetPixelFormat()->GetFormat();
            pshaderpropLighting->SetFlag(1, eFormat == NiPixelFormat::FORMAT_DXT3 || eFormat == NiPixelFormat::FORMAT_DXT5
                || eFormat == NiPixelFormat::FORMAT_RGBA);
        }
        else if (!pshaderpropLighting->GetNormalTexture(0))
            pshaderpropLighting->SetNormalTexture(0, (NiTexture*)g_spShaderFlatNormalTexture);
        if (apData->bFaceGenTexturing && ipart == 0xE)
        {
            pshaderpropLighting->SetDiffuseTexture(1, sptexBaseMod);
            pshaderpropLighting->SetNormalTexture(1, sptexDetailMod ? sptexDetailMod
                : NiPointer<NiTexture>(BSFaceGenManager::GetDefaultDetailModulationTexture()));
            pshaderpropLighting->ulFlags |= BSShaderPPLightingProperty::PPLSP_FLAG_FACEGENBLEND;
            pshaderpropLighting->iLastRenderPassState = 0;
            NiAVObject* pobj = (NiAVObject*)pPart;
            NiMaterialProperty* pMaterial = (NiMaterialProperty*)pobj->GetProperty(NiProperty::MATERIAL);
            if (pMaterial)
            {
                float fShine = pMaterial->GetShineness();
                if (fShine < 1.0f)
                {
                    pMaterial->m_fShine = 4.0f;
                    pMaterial->m_uiRevID++;
                }
            }
        }
        sptexBaseMod = sptexDetailMod = 0;
        sptexNormal = 0;
        BSFaceGenManager::PrecacheGeometry(pPart, ipart);
    }
    NiAVObject* pLeft = apNode->GetObjectByName("FaceGenEyeLeft");
    if (pLeft)
    {
        NiTexturingProperty* ptexprop = (NiTexturingProperty*)pLeft->GetProperty(NiProperty::TEXTURING);
        if (ptexprop && BSFaceGenManager::GetUseEyeEnvMapping())
            ptexprop->SetApplyMode(NiTexturingProperty::APPLY_REPLACE_AND_ALPHA);
        PrecacheFaceGeometry(pLeft, 1);
        PrecacheGeometry(pLeft, ipart);
    }
    NiAVObject* pRight = apNode->GetObjectByName("FaceGenEyeRight");
    if (pRight)
    {
        NiTexturingProperty* ptexprop = (NiTexturingProperty*)pRight->GetProperty(NiProperty::TEXTURING);
        if (ptexprop && BSFaceGenManager::GetUseEyeEnvMapping())
            ptexprop->SetApplyMode(NiTexturingProperty::APPLY_REPLACE_AND_ALPHA);
        PrecacheFaceGeometry(pRight, 1);
        PrecacheGeometry(pRight, ipart);
    }
    NiAVObject* pHair = apNode->GetObjectByName("FaceGenHair");
    if (pHair)
    {
        BSShaderManager::PrepareObject(pHair, 1, 1, 1);
        BSShaderProperty* pHairShader = (BSShaderProperty*)pHair->GetProperty(NiProperty::SHADE);
        if (pHairShader && pHairShader->GetShaderPropertyType() == 5)
            {
                NiColorA* pfColor = &static_cast<BSShaderPPLightingProperty*>(pHairShader)->pHairTintColor;
                pfColor->r = GetRValue(apData->iHairColor) / 255.0f;
                pfColor->g = GetGValue(apData->iHairColor) / 255.0f;
                pfColor->b = GetBValue(apData->iHairColor) / 255.0f;
                pfColor->a = 1.0f;
            }
        else if (pHairShader && pHairShader->GetShaderPropertyType() == 0xA)
            {
                NiColorA* pfColor = &static_cast<Lighting30ShaderProperty*>(pHairShader)->kHairTintColor;
                pfColor->r = GetRValue(apData->iHairColor) / 255.0f;
                pfColor->g = GetGValue(apData->iHairColor) / 255.0f;
                pfColor->b = GetBValue(apData->iHairColor) / 255.0f;
                pfColor->a = 1.0f;
            }
    }
    apNode->UpdateProperties();
    apNode->Update(0.0f, false);
}

// Welds the normals along the seam of two head part meshes.
// Loads, morphs and textures the hair of a head and attaches it to the biped or skinned face node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00554260 XB1.2.1 0x822A8510 PC1.2 0x005546D0 PC1.1 0x00547DE0 PC1.0 0x005483F0 XB1.0 ?.
void BSFaceGenManager::AttachHairToHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned, FaceGenNpcData& aNpcData, bool abForceNoSkinning)
{
    BSStringT<char> filename;
    BSStringT<char> fileEGM;
    BSStringT<char> fileTRI;
    BSStringT<char> fileEGT;
    BSStringT<char> fileFIM;
    NiPointer<NiSourceTexture> sptexBase;
    NiPointer<NiTriBasedGeom> spshape;
    NiMatrix3 matrot;
    matrot.MakeYRotation(-1.5707964f);
    if (aNpcData.pHair)
    {
        filename.SPrintF("Meshes\\%s", aNpcData.pHair->GetModel());
        const char* pPath = filename.m_data;
        const char* pTRI = BSFaceGenManager::GetAsTRIFile(fileTRI, pPath);
        const char* pEGM = BSFaceGenManager::GetAsEGMFile(fileEGM, pPath);
        BSFaceGenModel* pmodelFG = BSFaceGenManager::GetFaceGenModel(pEGM, pPath, pTRI, 0, true, true);
        if (pmodelFG)
            pmodelFG->ApplyCoordinateToNewMesh(&aNpcData.FaceCoord, spshape);
        if (spshape)
        {
            spshape->SetName("FaceGenHair");
            BSFaceGenManager::ApplyHairMorph(spshape, aNpcData.fHairLength);
            const char* pDDS = aNpcData.pHair->GetTextureName();
            filename.SPrintF("Textures\\%s", pDDS);
            sptexBase = tes->CreateTextureImage(filename.m_data, false, false);
            if (sptexBase)
            {
                NiTexturingProperty* ptexprop = new NiTexturingProperty();
                ptexprop->SetBaseTexture(sptexBase);
                ptexprop->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
                ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
                if (spshape->GetProperty(NiProperty::TEXTURING))
                    spshape->RemoveProperty((UInt32)6);
                spshape->AttachProperty(ptexprop);
            }
            if (!spshape->GetProperty(NiProperty::ALPHA))
                spshape->AttachProperty(BSFaceGenManager::GetHairTeethAlphaProperty());
            if (spshape->GetSkinInstance())
            {
                if (abForceNoSkinning)
                {
                    spshape->SetSkinInstance(0);
                    spshape->SetTranslate(NiPoint3::ZERO);
                    spshape->SetRotate(matrot);
                    apOutNodeBiped->AttachChild(spshape, false);
                }
                else
                    apOutNodeSkinned->AttachChild(spshape, false);
            }
            else
            {
                spshape->SetRotate(matrot);
                apOutNodeBiped->AttachChild(spshape, false);
            }
            spshape = 0;
        }
        sptexBase = 0;
    }
}

template <> bool NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<BSFaceGenModelMap::Entry> >::GetAt(const char* key, NiPointer<BSFaceGenModelMap::Entry>& value) const;
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<BSFaceGenModelMap::Entry> >::SetAt(const char* key, NiPointer<BSFaceGenModelMap::Entry> value);
template <> bool NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<BSFaceGenModelMap::Entry> >::RemoveAt(const char* key);
// Loads and morphs every head part of an NPC and attaches it to the biped or skinned face node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00555A80 XB1.2.1 0x822A7B70 PC1.2 0x00555EF0 PC1.1 0x0054A680 PC1.0 0x0054AC90 XB1.0 ?.
bool BSFaceGenManager::CreateFaceGenHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned,
    FaceGenNpcData& arNpcData, bool abForceNoSkinning)
{
    NiPointer<NiSourceTexture> sptexBase;
    NiPointer<NiTriBasedGeom> spshape;
    NiGeometry* pshapeHead = 0;
    NiGeometry* pshapeEars = 0;
    BSStringT<char> fileFIM;
    BSStringT<char> fileTRI;
    BSStringT<char> fileEGM;
    BSStringT<char> fileLowLOD;
    BSStringT<char> fileEGT;
    BSStringT<char> filename;
    NiMatrix3 matrot;
    matrot.MakeYRotation(-1.5707964f);
    for (UInt32 ipart = 0; ipart < 9; ipart++)
    {
        if (ipart == 2 && arNpcData.eSex == 0)
            continue;
        if (ipart == 1 && arNpcData.eSex == 1)
            continue;
        if (!arNpcData.pModel.m_usSize || !arNpcData.pModel.m_pBase[ipart])
            continue;
        TESModel* pPartModel = arNpcData.pModel.m_pBase[ipart];
        if (!pPartModel->cModel.Length())
            continue;
        if (!arNpcData.pTexture.m_usSize || !arNpcData.pTexture.m_pBase[ipart])
            continue;
        TESTexture* pPartTexture = arNpcData.pTexture.m_pBase[ipart];
        if (!pPartTexture->GetTextureNameLength())
            continue;
        fileFIM.SPrintF("Meshes\\%s", pPartModel->GetModel());
        if (!arNpcData.eLod && !ipart)
        {
            const char* pLOD = GetAsNIFFileLowLOD(fileLowLOD, fileFIM.m_data);
            if (FileFinder::Locate(pLOD, 0, 0, -1))
                GetAsNIFFileLowLOD(fileFIM, fileFIM.m_data);
        }
        const char* pPath = fileFIM.m_data;
        BSFaceGenModel* pmodelFG;
        switch (ipart)
        {
        case 0:
        case 1:
        case 2:
            pmodelFG = GetFaceGenModel(GetAsEGMFile(fileEGM, pPath), pPath, GetAsTRIFile(fileTRI, pPath),
                GetAsEGTFile(fileEGT, pPath), true, false);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        {
            const char* pTRI = GetAsTRIFile(fileTRI, pPath);
            const char* pEGM = GetAsEGMFile(fileEGM, pPath);
            pmodelFG = GetFaceGenModel(pEGM, pPath, pTRI, 0, true, false);
            break;
        }
        default:
            pmodelFG = 0;
            break;
        }
        if (!pmodelFG)
            continue;
        if (!pmodelFG->ApplyCoordinateToNewMesh(&arNpcData.FaceCoord, spshape) || !spshape)
            continue;
        spshape->SetName(arNpcData.pHeadPartNodeName.m_pBase[ipart]);
        if (ipart == 0)
            pshapeHead = spshape;
        else if (ipart == 1 || ipart == 2)
            pshapeEars = spshape;
        filename.SPrintF("Textures\\%s", pPartTexture->GetTextureName());
        sptexBase = tes->CreateTextureImage(filename.m_data, false, false);
        if (sptexBase)
        {
            NiTexturingProperty* ptexprop = new NiTexturingProperty();
            ptexprop->SetBaseTexture(sptexBase);
            if (spshape->GetProperty(NiProperty::TEXTURING))
                spshape->RemoveProperty((UInt32)6);
            spshape->AttachProperty(ptexprop);
        }
        if (ipart == 5 || ipart == 4)
        {
            if (spshape->GetProperty(NiProperty::ALPHA))
                spshape->RemoveProperty((UInt32)0);
            spshape->AttachProperty(GetHairTeethAlphaProperty());
        }
        if (ipart == 0 || ipart == 1 || ipart == 2)
        {
            NiProperty* pprop = spshape->GetProperty(NiProperty::MATERIAL);
            if (pprop)
                pprop->SetName("skin");
            else
            {
                NiMaterialProperty* pmatprop = new NiMaterialProperty();
                pmatprop->SetName("skin");
                spshape->AttachProperty(pmatprop);
            }
        }
        if (spshape->GetSkinInstance())
        {
            if (abForceNoSkinning)
            {
                spshape->SetSkinInstance(0);
                spshape->SetTranslate(NiPoint3::ZERO);
                spshape->SetRotate(matrot);
                apOutNodeBiped->AttachChild(spshape, false);
            }
            else
                apOutNodeSkinned->AttachChild(spshape, false);
        }
        else
        {
            spshape->SetRotate(matrot);
            apOutNodeBiped->AttachChild(spshape, false);
        }
        sptexBase = 0;
        spshape = 0;
    }
    if (BSFaceGenManager::bFixNormals.uValue.b && pshapeHead && pshapeEars)
        FixNormals(pshapeHead, pshapeEars, 0.1f, 0, false);
    if (arNpcData.pHair)
        BSFaceGenManager::AttachHairToHead(apOutNodeBiped, apOutNodeSkinned, arNpcData, abForceNoSkinning);
    if (arNpcData.pLeftEye && arNpcData.pRightEye)
        BSFaceGenManager::AttachEyesToHead(apOutNodeBiped, apOutNodeSkinned, arNpcData, abForceNoSkinning);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004A1AB0 XB1.2.1 ? PC1.2 F0x0054F9A0 PC1.1 F0x008617F0 PC1.0 F0x0049A050 XB1.0 ?.
// FUNCTION PC1.2.1 F0x004A1B10 XB1.2.1 ? PC1.2 F0x0054F880 PC1.1 F0x00499DA0 PC1.0 F0x00499E20 XB1.0 ?.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x004524C0 XB1.2.1 ? PC1.2 F0x004EF2C0 PC1.1 F0x0066C120 PC1.0 F0x006E2F60 XB1.0 ?.
// Loads, morphs and textures both eyes of a head and attaches them to the biped or skinned face node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005547F0 XB1.2.1 0x822A8A60 PC1.2 0x00554C60 PC1.1 0x00548360 PC1.0 0x00548970 XB1.0 ?.
void BSFaceGenManager::AttachEyesToHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned, FaceGenNpcData& aNpcData, bool abForceNoSkinning)
{
    BSStringT<char> filename;
    BSStringT<char> fileEGM;
    BSStringT<char> fileTRI;
    BSStringT<char> fileEGT;
    BSStringT<char> fileFIM;
    NiPointer<NiSourceTexture> sptexBase;
    NiPointer<NiTriBasedGeom> spshape;
    NiMatrix3 matrot;
    matrot.MakeYRotation(-1.5707964f);
    if (aNpcData.pLeftEye)
    {
        filename.SPrintF("Meshes\\%s", aNpcData.pLeftEye->GetModel());
        const char* pPath = filename.m_data;
        const char* pTRI = BSFaceGenManager::GetAsTRIFile(fileTRI, pPath);
        const char* pEGM = BSFaceGenManager::GetAsEGMFile(fileEGM, pPath);
        BSFaceGenModel* pmodelFG = BSFaceGenManager::GetFaceGenModel(pEGM, pPath, pTRI, 0, true, false);
        if (pmodelFG)
            pmodelFG->ApplyCoordinateToNewMesh(&aNpcData.FaceCoord, spshape);
        if (spshape)
        {
            spshape->SetName("FaceGenEyeLeft");
            if (aNpcData.pEyes)
            {
                const char* pDDS = aNpcData.pEyes->GetTextureName();
                filename.SPrintF("Textures\\%s", pDDS);
                sptexBase = tes->CreateTextureImage(filename.m_data, false, false);
            }
            else
                sptexBase = tes->CreateTextureImage("Textures\\Characters\\Eyes\\EyeDefault.dds", false, false);
            if (sptexBase)
            {
                NiTexturingProperty* ptexprop = new NiTexturingProperty();
                ptexprop->SetBaseTexture(sptexBase);
                ptexprop->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
                ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
                if (spshape->GetProperty(NiProperty::TEXTURING))
                    spshape->RemoveProperty((UInt32)6);
                spshape->AttachProperty(ptexprop);
            }
            if (spshape->GetSkinInstance())
            {
                if (abForceNoSkinning)
                {
                    spshape->SetSkinInstance(0);
                    spshape->SetTranslate(NiPoint3::ZERO);
                    spshape->SetRotate(matrot);
                    apOutNodeBiped->AttachChild(spshape, false);
                }
                else
                    apOutNodeSkinned->AttachChild(spshape, false);
            }
            else
            {
                spshape->SetRotate(matrot);
                apOutNodeBiped->AttachChild(spshape, false);
            }
            spshape = 0;
        }
        sptexBase = 0;
    }
    if (aNpcData.pRightEye)
    {
        filename.SPrintF("Meshes\\%s", aNpcData.pRightEye->GetModel());
        const char* pPath = filename.m_data;
        const char* pTRI = BSFaceGenManager::GetAsTRIFile(fileTRI, pPath);
        const char* pEGM = BSFaceGenManager::GetAsEGMFile(fileEGM, pPath);
        BSFaceGenModel* pmodelFG = BSFaceGenManager::GetFaceGenModel(pEGM, pPath, pTRI, 0, true, false);
        if (pmodelFG)
            pmodelFG->ApplyCoordinateToNewMesh(&aNpcData.FaceCoord, spshape);
        if (spshape)
        {
            spshape->SetName("FaceGenEyeRight");
            if (aNpcData.pEyes)
            {
                const char* pDDS = aNpcData.pEyes->GetTextureName();
                filename.SPrintF("Textures\\%s", pDDS);
                sptexBase = tes->CreateTextureImage(filename.m_data, false, false);
            }
            else
                sptexBase = tes->CreateTextureImage("Textures\\Characters\\Eyes\\EyeDefault.dds", false, false);
            if (sptexBase)
            {
                NiTexturingProperty* ptexprop = new NiTexturingProperty();
                ptexprop->SetBaseTexture(sptexBase);
                ptexprop->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
                ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
                if (spshape->GetProperty(NiProperty::TEXTURING))
                    spshape->RemoveProperty((UInt32)6);
                spshape->AttachProperty(ptexprop);
            }
            if (spshape->GetSkinInstance())
            {
                if (abForceNoSkinning)
                {
                    spshape->SetSkinInstance(0);
                    spshape->SetTranslate(NiPoint3::ZERO);
                    spshape->SetRotate(matrot);
                    apOutNodeBiped->AttachChild(spshape, false);
                }
                else
                    apOutNodeSkinned->AttachChild(spshape, false);
            }
            else
            {
                spshape->SetRotate(matrot);
                apOutNodeBiped->AttachChild(spshape, false);
            }
            spshape = 0;
        }
        sptexBase = 0;
    }
}

// GLOBAL PC1.2.1 0x00B12028 XB1.2.1 ? PC1.2 0x00B12028 PC1.1 0x00AD2C70 PC1.0 0x00ABD670 XB1.0 ?. Name src: OR PDB
const char* BSFaceGenManager::pFaceGenModifierText[17] = { "BlinkLeft", "BlinkRight", "BrowDownLeft", "BrowDownRight", "BrowInLeft", "BrowInRight", "BrowUpLeft", "BrowUpRight", "LookDown", "LookLeft", "LookRight", "LookUp", "SquintLeft", "SquintRight", "HeadPitch", "HeadRoll", "HeadYaw" };

// GLOBAL PC1.2.1 0x00B1206C XB1.2.1 ? PC1.2 0x00B1206C PC1.1 0x00AD2CFC PC1.0 0x00ABD6FC XB1.0 ?. Name src: OR PDB
bool BSFaceGenManager::bEmotions = true;

// GLOBAL PC1.2.1 0x00B12070 XB1.2.1 ? PC1.2 0x00B12070 PC1.1 0x00AD2CB8 PC1.0 0x00ABD6B8 XB1.0 ?. Name src: OR PDB
const char* BSFaceGenManager::pFaceGenPhonemeText[16] = { "Aah", "BigAah", "BMP", "ChJSh", "DST", "Eee", "Eh", "FV", "I", "K", "N", "Oh", "OohQ", "R", "Th", "W" };

// GLOBAL PC1.2.1 0x00B120B0 XB1.2.1 ? PC1.2 0x00B120B0 PC1.1 0x000000B4 PC1.0 0x000000B4 XB1.0 ?. Name src: OR PDB
BS_FACEGEN_LOD BSFaceGenManager::iForcedLod = BS_FACEGEN_LOD_NONE;

// GLOBAL PC1.2.1 0x00B39B80 XB1.2.1 0x82AF1518 PC1.2 0x00B39B80 PC1.1 0x00AF9100 PC1.0 0x00AE0100 XB1.0 ?. Name src: OR PDB
BSFaceGenManager* BSFaceGenManager::pInstance;



// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005507E0 XB1.2.1 0x822A6A40 PC1.2 0x00550B60 PC1.1 0x005430B0 PC1.0 0x00543780 XB1.0 ?.
BSFaceGenModel* BSFaceGenManager::GetFaceGenModel(NiTriBasedGeom* apGeom)
{
    BSFaceGenModelExtraData* pextra = BSFaceGenManager::GetFaceGenModelExtraData(apGeom);
    if (pextra)
        return pextra->GetModel();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00552880 XB1.2.1 0x822A62C8 PC1.2 0x00552CF0 PC1.1 0x00546520 PC1.0 0x00546B30 XB1.0 ?.
void BSFaceGenManager::InitFaceGenCoord(FaceGenData* apCoord)
{
    if (!apCoord)
        return;
    FR2MatrixVTC<float>* pCoords = &(*apCoord)[0][0];
    pCoords[0].nrows = 50;
    pCoords[0].ncols = 1;
    pCoords[0].data.resize(50, 0.0f);
    pCoords[1].nrows = 30;
    pCoords[1].ncols = 1;
    pCoords[1].data.resize(30, 0.0f);
    pCoords[2].nrows = 50;
    pCoords[2].ncols = 1;
    pCoords[2].data.resize(50, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00551990 XB1.2.1 0x822A66C0 PC1.2 0x00551DC0 PC1.1 0x00545B10 PC1.0 0x00546130 XB1.0 ?.
bool BSFaceGenManager::CompareFaceGenCoord(const FaceGenData* apCoord1, FaceGenData* apCoord2)
{
    if (!apCoord1 && !apCoord2)
        return true;
    if (!apCoord1 || !apCoord2)
        return false;
    for (SInt32 i = 0; i < 2; i++)
    {
        for (SInt32 j = 0; j < 2; j++)
        {
            if ((*apCoord1)[i][j] != (*apCoord2)[i][j])
                return true;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005528F0 XB1.2.1 0x822A6750 PC1.2 0x00552D60 PC1.1 0x00546580 PC1.0 0x00546B90 XB1.0 ?.
void BSFaceGenManager::CopyFaceGenCoord(const FaceGenData* apCopyFromCoord, FaceGenData* apCopyToCoord)
{
    if (!apCopyFromCoord || !apCopyToCoord)
        return;
    const FaceGenData* from = apCopyFromCoord;
    FaceGenData* to = apCopyToCoord;
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
        {
            const FR2MatrixVTC<float>* s = &(*from)[i][j];
            if (s->nrows && s->ncols)
            {
                UInt32 stride = s->ncols;
                UInt32 count = s->nrows;
                (*to)[i][j].nrows = count;
                UInt32 size = count * stride;
                (*to)[i][j].ncols = stride;
                (*to)[i][j].data.resize(size, 0.0f);
                (*to)[i][j] = (*from)[i][j];
            }
            else
            {
                (*to)[i][j].nrows = 0;
                (*to)[i][j].ncols = 0;
                (*to)[i][j].data.resize(0, 0.0f);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00550790 XB1.2.1 ? PC1.2 0x00550B10 PC1.1 0x00543060 PC1.0 0x00543730 XB1.0 ?.
BSFaceGenModelExtraData* BSFaceGenManager::GetFaceGenModelExtraData(NiTriBasedGeom* apGeom)
{
    if (!apGeom)
        return 0;
    UInt32 iextraCount = apGeom->GetExtraDataSize();
    if (!iextraCount)
        return 0;
    for (UInt32 iextra = 0; iextra < iextraCount; iextra++)
    {
        NiExtraData* extra = apGeom->GetExtraDataAt(iextra);
        if (extra)
        {
            BSFaceGenModelExtraData* pmorph = (BSFaceGenModelExtraData*)NiObject::DynamicCast(&BSFaceGenModelExtraData::ms_RTTI, extra);
            if (pmorph)
                return pmorph;
        }
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00550800 XB1.2.1 0x822A6AC0 PC1.2 0x00550B80 PC1.1 0x005430D0 PC1.0 0x005437A0 XB1.0 ?.
BSFaceGenMorphDataHead* BSFaceGenManager::GetFaceGenMorphDataHead(NiTriBasedGeom* apGeom)
{
    BSFaceGenModelExtraData* pExtra = BSFaceGenManager::GetFaceGenModelExtraData(apGeom);
    BSFaceGenMorphData* pmorph = (pExtra && pExtra->GetModel()) ? pExtra->GetModel()->GetMorph() : 0;
    if (!pmorph)
        return 0;
    return (BSFaceGenMorphDataHead*)BSFaceGenMorphData::DynamicCast(&BSFaceGenMorphDataHead::ms_RTTI, pmorph);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00550850 XB1.2.1 ? PC1.2 0x00550BD0 PC1.1 0x00543120 PC1.0 0x005437F0 XB1.0 ?.
BSFaceGenMorphDataHair* BSFaceGenManager::GetFaceGenMorphDataHair(NiTriBasedGeom* apGeom)
{
    BSFaceGenModelExtraData* pExtra = BSFaceGenManager::GetFaceGenModelExtraData(apGeom);
    BSFaceGenMorphData* pmorph = (pExtra && pExtra->GetModel()) ? pExtra->GetModel()->GetMorph() : 0;
    if (!pmorph)
        return 0;
    return (BSFaceGenMorphDataHair*)BSFaceGenMorphData::DynamicCast(&BSFaceGenMorphDataHair::ms_RTTI, pmorph);
}

// Switches the head between the hi- and lo-res models.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00553BB0 XB1.2.1 0x822A73C8 PC1.2 0x00554020 PC1.1 0x00547720 PC1.0 0x00547D30 XB1.0 ?.
void BSFaceGenManager::ReplaceFaceMeshLOD(BSFaceGenNiNode* apNode, SInt32 aDetail)
{
    for (SInt32 i = 0; i < apNode->GetArrayCount(); i++)
    {
        NiAVObject* pchild = apNode->GetAt(i);
        if (!pchild || strcmp(pchild->GetName(), "FaceGenFace"))
            continue;
        NiTriBasedGeom* ptri = (NiTriBasedGeom*)pchild;
        BSFaceGenModelExtraData* pExtra = BSFaceGenManager::GetFaceGenModelExtraData(pchild->IsTriBasedGeom());
        BSFaceGenModel* poldmodelFG = pExtra ? pExtra->GetModel() : 0;
        NiPointer<NiTriBasedGeom> spshape;
        BSStringT<char> filename;
        BSStringT<char> lodfname;
        BSStringT<char> fileEGM, fileTRI, fileEGT;
        BSStringT<char> fileFIM;
        FaceGenData facecoord;
        BSFaceGenManager::CopyFaceGenCoord(BSFaceGenManager::GetFaceGenCoord(), &facecoord);
        const char* pPath = poldmodelFG->GetEGMFilename();
        BSFaceGenManager::GetAsNIFFile(filename, pPath);
        if (aDetail == 0)
            BSFaceGenManager::GetAsNIFFileLowLOD(lodfname, filename.m_data);
        else if (aDetail == 1)
            BSFaceGenManager::GetAsNIFFileHighLOD(lodfname, filename.m_data);
        else
            return;
        if (!lodfname.m_data || !FileFinder::pFinder || !FileFinder::pFinder->Exist(lodfname.m_data, 0, 0, -1))
            return;
        pPath = lodfname.m_data;
        NiPointer<BSFaceGenModel> pmodelFG = BSFaceGenManager::GetFaceGenModel(
            BSFaceGenManager::GetAsEGMFile(fileEGM, pPath), pPath,
            BSFaceGenManager::GetAsTRIFile(fileTRI, pPath), BSFaceGenManager::GetAsEGTFile(fileEGT, pPath), true, 0);
        if (!pmodelFG->ApplyCoordinateToNewMesh(&facecoord, spshape) || !spshape)
            return;
        spshape->SetName("FaceGenFace");
        spshape->SetTranslate(ptri->GetTranslate());
        spshape->SetRotate(ptri->GetRotate());
        spshape->SetScale(ptri->GetScale());
        if (BSShaderManager::b30Shaders)
            BSShaderManager::PrepareObject(spshape, 0x1A, 1, 1);
        else
            BSShaderManager::PrepareObject(spshape, 0xE, 1, 1);
        // The shader property is copied over from the old face, keeping the new one's texture.
        NiProperty* pshaderProp = spshape->GetProperty(NiProperty::SHADE);
        NiProperty* poldshaderProp = ptri->GetProperty(NiProperty::SHADE);
        NiCloningProcess proc;
        BSShaderPPLightingProperty* pshaderPropLighting = (BSShaderPPLightingProperty*)poldshaderProp->Clone(proc);
        pshaderPropLighting->StoreExtraDataPointers(((BSShaderPPLightingProperty*)pshaderProp)->GetExtraDataPointers());
        spshape->DetachProperty(pshaderProp);
        spshape->AttachProperty(pshaderPropLighting);
        spshape->SetShader(ptri->GetShader());
        NiGeometryData* pGeomData = spshape->GetModelData();
        UInt16 usVertices = pGeomData->GetActiveVertexCount();
        if (pGeomData->LockPackedVertexData(true))
        {
            NiGeometryDataIteratorNiPoint3 iter;
            pGeomData->GetVerticesIterator(iter);
            if (iter.m_pvCurrentPosition)
                BSFaceGenManager::ComputeModelBound(&pGeomData->GetBound(), &iter, usVertices);
        }
        NiMaterialProperty* pmatprop = (NiMaterialProperty*)spshape->GetProperty(NiProperty::MATERIAL);
        if (pmatprop && pmatprop->GetShineness() < 1.0f)
            pmatprop->SetShineness(4.0f);
        apNode->SetAt(i, spshape);
        spshape->UpdateProperties();
        spshape->UpdateEffects();
        apNode->FixSkinInstances(apNode->GetParent(), false);
        if (aDetail == 0)
            apNode->SetUsingLoResHead(true);
        else if (aDetail == 1)
            apNode->SetUsingLoResHead(false);
    }
}

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00552C10 XB1.2.1 0x822A6930 PC1.2 0x00553080 PC1.1 0x00546880 PC1.0 0x00546E90 XB1.0 ?.
void BSFaceGenManager::OffsetFaceGenCoord(FaceGenData* apCopyCoordOld, FaceGenData* apCopyCoordNew, FaceGenData* apCopyToCoord)
{
    if (!apCopyCoordOld || !apCopyCoordNew || !apCopyToCoord)
        return;
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
        {
            FR2MatrixVTC<float>& rFrom = (*apCopyCoordOld)[i][j];
            FR2MatrixVTC<float>& rOut = (*apCopyToCoord)[i][j];
            if (rFrom.nrows && rFrom.ncols)
            {
                rOut.resize(rFrom.nrows, rFrom.ncols);
                rOut = (*apCopyCoordNew)[i][j] - rFrom;
            }
            else
            {
                rOut.resize(0, 0);
            }
        }
    }
}

// FUNCTION PC1.2.1 0x00552860 XB1.2.1 ? PC1.2 0x00552CD0 PC1.1 0x00546040 PC1.0 0x00546650 XB1.0 ?.

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00552990 XB1.2.1 0x822A6818 PC1.2 0x00552E00 PC1.1 0x00546670 PC1.0 0x00546C80 XB1.0 ?.
void BSFaceGenManager::MergeFaceGenCoord(FaceGenData* apCopyFromCoord1, FaceGenData* apCopyFromCoord2, FaceGenData* apCopyToCoord, UInt32 abNoTextureMerge, float afClampVal)
{
    if (!apCopyToCoord)
        return;
    if (!apCopyFromCoord1)
    {
        if (!apCopyFromCoord2)
            return;
        BSFaceGenManager::CopyFaceGenCoord(apCopyFromCoord2, apCopyToCoord);
        return;
    }
    if (!apCopyFromCoord2)
    {
        BSFaceGenManager::CopyFaceGenCoord(apCopyFromCoord1, apCopyToCoord);
        return;
    }
    for (SInt32 etype = 0; etype < 2; etype++)
    {
        for (SInt32 esymm = 0; esymm < 2; esymm++)
        {
            FR2MatrixVTC<float>& rDst = (*apCopyToCoord)[etype][esymm];
            FR2MatrixVTC<float>& rBase = (*apCopyFromCoord1)[etype][esymm];
            if (!rBase.nrows || !rBase.ncols)
            {
                rDst.resize(0, 0);
                continue;
            }
            rDst.resize(rBase.numRows(), rBase.numCols());
            if (etype == 1 && (UInt8)abNoTextureMerge)
            {
                (*apCopyToCoord)[1][esymm] = (*apCopyFromCoord1)[1][esymm];
                if (afClampVal > 0.0f)
                {
                    UInt32 uiCount = (*apCopyToCoord)[1][esymm].nrows;
                    float fLength = sqrtf((*apCopyToCoord)[1][esymm].lengthSqr() / (float)uiCount);
                    if (fLength > afClampVal)
                        (*apCopyToCoord)[1][esymm] *= afClampVal / fLength;
                }
            }
            else
            {
                (*apCopyToCoord)[etype][esymm] = (*apCopyFromCoord1)[etype][esymm] + (*apCopyFromCoord2)[etype][esymm];
                if (afClampVal > 0.0f)
                {
                    UInt32 uiCount = rDst.nrows;
                    float fLength = sqrtf(rDst.lengthSqr() / (float)uiCount);
                    if (fLength > afClampVal)
                        rDst *= afClampVal / fLength;
                }
            }
        }
    }
}

// FUNCTION PC1.2.1 0x00551370 XB1.2.1 0x822AB468 PC1.2 0x005517A0 PC1.1 0x00544C70 PC1.0 0x00545290 XB1.0 ?.

void fr2Assert(const char* file, int line);

// FUNCTION PC1.2.1 0x00552240 XB1.2.1 0x822AB010 PC1.2 0x005526B0 PC1.1 0x00545F10 PC1.0 0x00546560 XB1.0 ?.
template <> FR2MatrixVTC<float>::FR2MatrixVTC(UInt32 auiCount, UInt32 auiStride) : nrows(auiCount), ncols(auiStride)
{
    data.resize(ncols * nrows, 0.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005523C0 XB1.2.1 0x822AA698 PC1.2 0x00552830 PC1.1 0x00546100 PC1.0 0x00546710 XB1.0 ?.
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator*(const FR2MatrixVTC<float>& m) const
{
    if (ncols != m.nrows)
        fr2Assert("e:\\networkprojectspc\\oblivionse\\sdk\\facegen\\matrixVT.hpp", OBLIVION_SRC_LINE(0x10D, 0x10A, 0x10A));
    FR2MatrixVTC<float> newMat(nrows, m.ncols);
    for (UInt32 ii = 0; ii < nrows; ii++)
    {
        for (UInt32 jj = 0; jj < m.ncols; jj++)
        {
            newMat[ii][jj] = 0.0f;
            for (UInt32 kk = 0; kk < ncols; kk++)
                newMat[ii][jj] += (*this)[ii][kk] * m[kk][jj];
        }
    }
    return newMat;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00552730 XB1.2.1 0x822AAD08 PC1.2 0x00552BA0 PC1.1 0x005463B0 PC1.0 0x005469C0 XB1.0 ?.
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::transpose() const
{
    FR2MatrixVTC<float> kResult(ncols, nrows);
    for (UInt32 i = 0; i < nrows; i++)
        for (UInt32 j = 0; j < ncols; j++)
            kResult[j][i] = (*this)[i][j];
    return kResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00551D40 XB1.2.1 ? PC1.2 0x00552170 PC1.1 0x00544AC0 PC1.0 0x00545190 XB1.0 ?.
template <> FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator*=(float afScale)
{
    for (std::vector<float, FaceGenAlloc<float> >::iterator it = data.begin(); it != data.end(); ++it)
        *it *= afScale;
    return *this;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00551DA0 XB1.2.1 0x822AABA0 PC1.2 0x005521D0 PC1.1 0x00544AF0 PC1.0 0x005451C0 XB1.0 ?.
template <> FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator+=(const FR2MatrixVTC<float>& m)
{
    if (nrows != m.nrows || ncols != m.ncols)
        fr2Assert("e:\\networkprojectspc\\oblivionse\\sdk\\facegen\\matrixVT.hpp", OBLIVION_SRC_LINE(0x249, 0x246, 0x246));
    std::vector<float, FaceGenAlloc<float> >::iterator it = data.begin();
    std::vector<float, FaceGenAlloc<float> >::iterator src = ((FR2MatrixVTC<float>&)m).data.begin();
    for (; it != data.end() && src != m.data.end(); ++it, ++src)
    {
        float& rDst = *it;
        float fSrc = *src;
        rDst = fSrc + rDst;
    }
    return *this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00552310 XB1.2.1 ? PC1.2 0x00552780 PC1.1 0x00546060 PC1.0 0x00546670 XB1.0 ?.
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator*(float afScale) const
{
    FR2MatrixVTC<float> kResult(nrows, ncols);
    std::vector<float, FaceGenAlloc<float> >::const_iterator it = data.begin();
    std::vector<float, FaceGenAlloc<float> >::iterator dst = kResult.data.begin();
    for (; it != data.end(); it++, dst++)
        *dst = *it * afScale;
    return kResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00552530 XB1.2.1 0x822AA858 PC1.2 0x005529A0 PC1.1 0x00546230 PC1.0 0x00546840 XB1.0 ?.
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator+(const FR2MatrixVTC<float>& arOther) const
{
    if (nrows != arOther.nrows || ncols != arOther.ncols)
        fr2Assert("e:\\networkprojectspc\\oblivionse\\sdk\\facegen\\matrixVT.hpp", OBLIVION_SRC_LINE(0x167, 0x164, 0x164));
    FR2MatrixVTC<float> kResult(nrows, ncols);
    std::vector<float, FaceGenAlloc<float> >::iterator dst = kResult.data.begin();
    std::vector<float, FaceGenAlloc<float> >::const_iterator it = data.begin();
    std::vector<float, FaceGenAlloc<float> >::const_iterator src = arOther.data.begin();
    for (; it != data.end(); it++, src++, dst++)
        *dst = *it + *src;
    return kResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00552630 XB1.2.1 0x822AA9B8 PC1.2 0x00552AA0 PC1.1 0x005462F0 PC1.0 0x00546900 XB1.0 ?.
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator-(const FR2MatrixVTC<float>& arOther) const
{
    if (nrows != arOther.nrows || ncols != arOther.ncols)
        fr2Assert("e:\\networkprojectspc\\oblivionse\\sdk\\facegen\\matrixVT.hpp", OBLIVION_SRC_LINE(0x1c4, 0x1c1, 0x1c1));
    FR2MatrixVTC<float> kResult(nrows, ncols);
    std::vector<float, FaceGenAlloc<float> >::iterator dst = kResult.data.begin();
    std::vector<float, FaceGenAlloc<float> >::const_iterator it = data.begin();
    std::vector<float, FaceGenAlloc<float> >::const_iterator src = arOther.data.begin();
    for (; it != data.end(); ++it, ++src, ++dst)
        *dst = *it - *src;
    return kResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005520E0 XB1.2.1 0x822AA4D8 PC1.2 0x00552550 PC1.1 0x00545E10 PC1.0 0x00546460 XB1.0 ?.
template <> FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator=(const FR2MatrixVTC<float>& arSrc)
{
    if (this != &arSrc)
    {
        nrows = arSrc.nrows;
        ncols = arSrc.ncols;
        data.resize(nrows * ncols, 0.0f);
        memcpy(&data[0], ((FR2MatrixVTC<float>&)arSrc).GetValues(), nrows * ncols * sizeof(float));
    }
    return *this;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00550980 XB1.2.1 0x822A6D10 PC1.2 0x00550D00 PC1.1 0x00543250 PC1.0 0x00543920 XB1.0 ?.
void BSFaceGenManager::ApplyHairMorph(NiTriBasedGeom* apGeom, float afModifierValue)
{
    if (!apGeom || afModifierValue < 0.0f)
        return;
    BSFaceGenMorphDataHair* pmorphHair = BSFaceGenManager::GetFaceGenMorphDataHair(apGeom);
    if (!pmorphHair)
        return;
    if (!apGeom->GetModelData()->LockPackedVertexData(true))
        return;
    NiGeometryDataIteratorNiPoint3 iter(0, 0, 0, false);
    apGeom->GetModelData()->GetVerticesIterator(iter);
    BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(apGeom, iter);
    if (iter.m_pvCurrentPosition)
        pmorphHair->ApplyMorph(iter, apGeom->GetModelData()->GetVertexCount(), afModifierValue);
    apGeom->GetModelData()->UnlockPackedVertexData();
}

// FUNCTION PC1.2.1 0x00552160 XB1.2.1 0x822AAF10 PC1.2 0x005525D0 PC1.1 0x00545E60 PC1.0 0x005464B0 XB1.0 ?.
template <> FR2MatrixVTC<float>::FR2MatrixVTC(const FR2MatrixVTC<float>& arOther) : nrows(arOther.nrows), ncols(arOther.ncols)
{
    data.resize(nrows * ncols, 0.0f);
    if (data.size() && arOther.data.size())
    {
        memcpy(&data[0], &arOther.data[0], nrows * ncols * sizeof(float));
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x005522B0 XB1.2.1 0x822AB070 PC1.2 0x00552720 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template void std::_Destroy_range<FanLinCtlS, std::allocator<FanLinCtlS> >(FanLinCtlS*, FanLinCtlS*, std::allocator<FanLinCtlS>&, std::_Nonscalar_ptr_iterator_tag);
#endif

// FUNCTION PC1.2.1 0x00551FE0 XB1.2.1 ? PC1.2 0x00552440 PC1.1 0x00545D00 PC1.0 0x00546350 XB1.0 ?.

// FUNCTION PC1.2.1 0x00551FD0 XB1.2.1 ? PC1.2 0x00552430 PC1.1 0x00545CF0 PC1.0 0x00546340 XB1.0 ?.

// FUNCTION PC1.2.1 0x00551F40 XB1.2.1 ? PC1.2 0x00552370 PC1.1 0x00545C60 PC1.0 0x00546280 XB1.0 ?.

// FUNCTION PC1.2.1 0x005527D0 XB1.2.1 ? PC1.2 0x00552C40 PC1.1 0x00545F70 PC1.0 0x005465C0 XB1.0 ?.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00543620 PC1.0 0x00543CF0 XB1.0 ?.
bool BSFaceGenManager::HasQueuedHeads()
{
    return kFaceGenQueue.GetSize() != 0;
}
#endif

// Fits a bounding sphere around the points of a vertex stream: the center is the middle of their box and the
// radius reaches the farthest point; no points give a zero sphere.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00550A30 XB1.2.1 ? PC1.2 0x00550DB0 PC1.1 0x00543630 PC1.0 0x00543D00 XB1.0 ?.
void BSFaceGenManager::ComputeModelBound(NiBound* apBound, NiGeometryDataIteratorNiPoint3* apStream, SInt32 aiCount)
{
    if (aiCount <= 0)
    {
        apBound->m_kCenter = NiPoint3::ZERO;
        apBound->m_fRadius = 0.0f;
        return;
    }
    NiPoint3 kMin = *(NiPoint3*)apStream->m_pvCurrentPosition;
    NiPoint3 kMax = *(NiPoint3*)apStream->m_pvCurrentPosition;
    NiGeometryDataIteratorNiPoint3 iter1 = *apStream;
    UInt8* pPoint = (UInt8*)iter1.m_pvCurrentPosition;
    int iStride = iter1.m_iStride;
    NiPoint3 kCurrent;
    for (SInt32 i = 1; i < aiCount; i++)
    {
        kCurrent = *(NiPoint3*)pPoint;
        if (kMin.x > kCurrent.x)
            kMin.x = kCurrent.x;
        if (kMin.y > kCurrent.y)
            kMin.y = kCurrent.y;
        if (kMin.z > kCurrent.z)
            kMin.z = kCurrent.z;
        if (kMax.x < kCurrent.x)
            kMax.x = kCurrent.x;
        if (kMax.y < kCurrent.y)
            kMax.y = kCurrent.y;
        if (kMax.z < kCurrent.z)
            kMax.z = kCurrent.z;
        pPoint += iStride;
    }
    NiPoint3 kSum = kMin + kMax;
    NiPoint3 kCenter;
    kCenter.x = kSum.x * 0.5;
    kCenter.y = kSum.y * 0.5;
    kCenter.z = kSum.z * 0.5;
    float fRadiusSqr = 0.0f;
    NiGeometryDataIteratorNiPoint3 iter2 = *apStream;
    pPoint = (UInt8*)iter2.m_pvCurrentPosition;
    for (SInt32 i = 0; i < aiCount; i++)
    {
        kCurrent = *(NiPoint3*)pPoint;
        NiPoint3 diff;
        diff = kCurrent - kCenter;
        float fLengthSqr = diff.SqrLength();
        if (fLengthSqr > fRadiusSqr)
            fRadiusSqr = fLengthSqr;
        pPoint += iter2.m_iStride;
    }
    apBound->m_kCenter = kCenter;
    apBound->m_fRadius = sqrt(fRadiusSqr);
}


// FUNCTION PC1.2.1 0x00552850 XB1.2.1 ? PC1.2 0x00552CC0 PC1.1 0x00546000 PC1.0 0x00472300 XB1.0 ?.

// FUNCTION PC1.2.1 0x00551EF0 XB1.2.1 ? PC1.2 0x00552320 PC1.1 0x00545BF0 PC1.0 0x00546210 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00552090 XB1.2.1 ? PC1.2 0x005524F0 PC1.1 0x00545DA0 PC1.0 0x005463F0 XB1.0 ?.
#ifndef VIBLIVION
template void std::allocator<FanLinCtlS>::destroy(FanLinCtlS*);
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005511D0 XB1.2.1 0x822AAE10 PC1.2 0x00551550 PC1.1 0x005459D0 PC1.0 0x00545FF0 XB1.0 ?.
template <> float FR2MatrixVTC<float>::lengthSqr() const
{
    float tot = 0.0f;
    for (UInt32 i = 0; i < nrows; i++)
    {
        for (UInt32 j = 0; j < ncols; j++)
        {
            float fValue = (*this)[i][j];
            float fSqr = fValue * fValue;
            tot += fSqr;
        }
    }
    return tot;
}

// FUNCTION PC1.2.1 0x00552D90 XB1.2.1 0x822AB6F8 PC1.2 0x00553200 PC1.1 0x00546470 PC1.0 0x00546A80 XB1.0 ?.
FanGenCtlsGrpC::FanGenCtlsGrpC() : initialized(false)
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0054F6A0 XB1.2.1 0x82597020 PC1.2 0x0054F7E0 PC1.1 0x00542DC0 PC1.0 0x00543490 XB1.0 ?.
#ifndef VIBLIVION
template size_t std::vector<FanLinCtlS>::size() const;
#endif

// FUNCTION PC1.2.1 0x00552E50 XB1.2.1 0x822A5BC0 PC1.2 0x005532C0 PC1.1 0x00546A20 PC1.0 0x00547030 XB1.0 ?.
#ifndef VIBLIVION
template std::vector<FanLinCtlS>::~vector();
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00552D60 XB1.2.1 ? PC1.2 0x005531D0 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x00552E90 XB1.2.1 ? PC1.2 0x00553300 PC1.1 0x00546A70 PC1.0 0x00547080 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FanFgResidualS, FaceGenAlloc<FanFgResidualS> >;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00550330 XB1.2.1 0x822AA408 PC1.2 0x005505C0 PC1.1 - PC1.0 - XB1.0 ?.
template <> bool FR2MatrixVTC<float>::operator==(const FR2MatrixVTC<float>& arOther) const
{
    if (arOther.nrows != nrows || arOther.ncols != ncols)
        return false;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (!nrows || !ncols)
        return true;
#endif
    return memcmp(&data[0], &arOther.data[0], nrows * ncols * sizeof(float)) == 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00550430 XB1.2.1 ? PC1.2 0x005506C0 PC1.1 0x00542E20 PC1.0 0x00543540 XB1.0 ?.
void BSShaderPPLightingProperty::StoreExtraDataPointers(TangentSpaceData* aspTangentSpaceData)
{
    spTangentSpaceData = aspTangentSpaceData;
}

// Defined in Oblivion/Interface/Menus/LoadingMenu.cpp, SpeedTree and MagicCaster.cpp.
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00552D40 XB1.2.1 ? PC1.2 0x005531B0 PC1.1 0x005469F0 PC1.0 0x00547000 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FanLinCtlS>::_Destroy(FanLinCtlS*, FanLinCtlS*);
#endif

// INIT PC1.2.1 0x009F8D70 XB1.2.1 ? PC1.2 0x009F8A90 PC1.1 0x009C4D00 PC1.0 0x009B66E0 XB1.0 ?.
// DEST PC1.2.1 0x00A23520 XB1.2.1 ? PC1.2 0x00A23240 PC1.1 0x009F89C0 PC1.0 0x009E7340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1210C XB1.2.1 ? PC1.2 0x00B1210C PC1.1 0x00AF9168 PC1.0 0x00AE0168 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenManager::bLoadBackgroundFaceGen("bLoadBackgroundFaceGen:BackgroundLoad", false);



// GLOBAL PC1.2.1 0x00B11FE0 XB1.2.1 ? PC1.2 0x00B11FE0 PC1.1 0x00AD2C28 PC1.0 0x00ABD628 XB1.0 ?. Name src: OR PDB
const char* BSFaceGenManager::pFaceGenMorphTypeText[4] = { "Phoneme", "Expression", "Modifier", "Custom" };

// Index of the first keyframe type whose name differs from the given one, or -1.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054F440 XB1.2.1 ? PC1.2 0x0054F580 PC1.1 0x00542BB0 PC1.0 0x00543280 XB1.0 ?.
BS_FACEGEN_MORPH_TYPE BSFaceGenManager::GetFaceGenMorphTypeFromText(const char* apText)
{
    if (apText)
    {
        for (UInt32 imorph = 0; imorph < BS_FG_MORPH_COUNT; ++imorph)
        {
            if (BSFaceGenManager::pFaceGenMorphTypeText[imorph] && _stricmp(BSFaceGenManager::pFaceGenMorphTypeText[imorph], apText))
                return (BS_FACEGEN_MORPH_TYPE)imorph;
        }
        return BS_FG_MORPH_NONE;
    }
    return BS_FG_MORPH_NONE;
}

// GLOBAL PC1.2.1 0x00B11FF0 XB1.2.1 ? PC1.2 0x00B11FF0 PC1.1 0x00AD2C38 PC1.0 0x00ABD638 XB1.0 ?. Name src: OR PDB
const char* BSFaceGenManager::pFaceGenExpressionText[13] = { "Anger", "Fear", "Happy", "Sad", "Surprise", "DispAnger1", "DispAnger2", "DispAnger3", "DispAnger4", "DispHappy1", "DispHappy2", "DispHappy3", "DispHappy4" };

// GLOBAL PC1.2.1 0x00B12024 XB1.2.1 ? PC1.2 0x00B12024 PC1.1 0x00AD2CF8 PC1.0 0x00ABD6F8 XB1.0 ?. Name src: OR PDB
const char* BSFaceGenManager::pFaceGenCustomMorphText[1] = { "VampireMorph" };

// Finds a keyframe name in the expression, modifier, phoneme and custom tables. Returns its index
// and stores the table type (0 phoneme, 1 expression, 2 modifier, 3 custom), or -1.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054F490 XB1.2.1 0x822A5D90 PC1.2 0x0054F5D0 PC1.1 0x00542BF0 PC1.0 0x005432C0 XB1.0 ?.
SInt32 BSFaceGenManager::GetFaceGenAnimationFromText(const char* apText, BS_FACEGEN_MORPH_TYPE& aeOutWhich)
{
    aeOutWhich = BS_FG_MORPH_NONE;
    if (!apText)
        return -1;
    for (UInt32 iwhich = 0; iwhich < 13; ++iwhich)
    {
        const char* pText = BSFaceGenManager::GetFaceGenExpressionText((BS_FACEGEN_EXPRESSION)iwhich);
        if (pText && !_stricmp(pText, apText))
        {
            aeOutWhich = BS_FG_MORPH_EXPRESSION;
            return iwhich;
        }
    }
    for (UInt32 iwhich = 0; iwhich < 17; ++iwhich)
    {
        const char* pText = BSFaceGenManager::GetFaceGenModifierText((BS_FACEGEN_MODIFIER)iwhich);
        if (pText && !_stricmp(pText, apText))
        {
            aeOutWhich = BS_FG_MORPH_MODIFIER;
            return iwhich;
        }
    }
    for (UInt32 iwhich = 0; iwhich < 16; ++iwhich)
    {
        const char* pText = BSFaceGenManager::GetFaceGenPhonemeText((BS_FACEGEN_PHONEME)iwhich);
        if (pText && !_stricmp(pText, apText))
        {
            aeOutWhich = BS_FG_MORPH_PHONEME;
            return iwhich;
        }
    }
    for (UInt32 iwhich = 0; iwhich < 1; ++iwhich)
    {
        const char* pText = BSFaceGenManager::pFaceGenCustomMorphText[iwhich];
        if (pText && !_stricmp(pText, apText))
        {
            aeOutWhich = BS_FG_MORPH_CUSTOM;
            return iwhich;
        }
    }
    return -1;
}

// Maps a value of 1-6 to an index, -1 otherwise.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054F590 XB1.2.1 ? PC1.2 0x0054F6D0 PC1.1 0x00542CD0 PC1.0 0x005433A0 XB1.0 ?.
BS_FACEGEN_EXPRESSION BSFaceGenManager::GetExpressionFromEmotion(DIALOGUE_EMOTION aeWhich)
{
    switch (aeWhich)
    {
    case DE_ANGER:
    case DE_DISGUST:
        return BS_FG_EXPRESSION_ANGER;
    case DE_FEAR:
        return BS_FG_EXPRESSION_FEAR;
    case DE_HAPPY:
        return BS_FG_EXPRESSION_HAPPY;
    case DE_SAD:
        return BS_FG_EXPRESSION_SAD;
    case DE_SURPRISE:
        return BS_FG_EXPRESSION_SURPRISE;
    }
    return BS_FG_EXPRESSION_NONE;
}

// GLOBAL PC1.2.1 0x00A3D360 XB1.2.1 0x82090000 PC1.2 0x00A3D458 PC1.1 0x00A15A30 PC1.0 0x00A04BD8 XB1.0 ?. Name src: inferred
extern const double g_dMinusOne;

// Splits b - a into its negative and positive parts.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0054F5E0 XB1.2.1 ? PC1.2 0x0054F720 PC1.1 0x00542D20 PC1.0 0x005433F0 XB1.0 ?.
void BSFaceGenManager::FixExclusiveValues(float afNeg, float afPos, float& afOutNeg, float& afOutPos)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    float fval = afNeg * g_dMinusOne + afPos;
#else
    // 1.2 change: the sign flip multiplied by a float literal, not the double global.
    float fval = (float)(afNeg * -1.0f) + afPos;
#endif
    if (fval >= 0.0f)
    {
        afOutNeg = 0.0f;
        afOutPos = fval;
    }
    else
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        afOutNeg = g_dMinusOne * fval;
#else
        // 1.2 change: the sign flip multiplied by a float literal, not the double global.
        afOutNeg = (float)(fval * -1.0f);
#endif
        afOutPos = 0.0f;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054F630 XB1.2.1 ? PC1.2 0x0054F770 PC1.1 0x00542D70 PC1.0 0x00543440 XB1.0 ?.
void BSFaceGenManager::ResetQuantityArray(float* apQuantities, UInt32 aiNumQuantities, bool abForceZero)
{
    if (!apQuantities || !aiNumQuantities)
        return;
    if (abForceZero)
        memset(apQuantities, 0, aiNumQuantities * sizeof(float));
    else
    {
        const UInt32 invalid = 0x7F7FFFFF;
        UInt32* values = reinterpret_cast<UInt32*>(apQuantities);
        for (UInt32 i = 0; i < aiNumQuantities; ++i)
            values[i] = invalid;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054F670 XB1.2.1 ? PC1.2 0x0054F7B0 PC1.1 0x00542DA0 PC1.0 0x00543470 XB1.0 ?.
void BSFaceGenManager::SetToZero(float* apQuantities, UInt32 aiNumQuantities)
{
    if (apQuantities && aiNumQuantities)
        memset(apQuantities, 0, aiNumQuantities * sizeof(float));
}


// INIT PC1.2.1 0x009F8DD0 XB1.2.1 ? PC1.2 0x009F8AF0 PC1.1 0x009C4D20 PC1.0 0x009B6700 XB1.0 ?.
// DEST PC1.2.1 0x00A23300 XB1.2.1 ? PC1.2 0x00A23020 PC1.1 0x009F88E0 PC1.0 0x009E7260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39B88 XB1.2.1 ? PC1.2 0x00B39B88 PC1.1 0x00AD2D04 PC1.0 0x00ABD704 XB1.0 ?. Name src: OR PDB
NiSemaphore BSFaceGenManager::LoadingSema(1);

// INIT PC1.2.1 0x009F8E10 XB1.2.1 ? PC1.2 0x009F8B30 PC1.1 0x009C4D50 PC1.0 0x009B6730 XB1.0 ?.
// DEST PC1.2.1 0x00A232E0 XB1.2.1 ? PC1.2 0x00A23000 PC1.1 0x009F88F0 PC1.0 0x009E7270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39D00 XB1.2.1 ? PC1.2 0x00B39D00 PC1.1 0x00AF9300 PC1.0 0x00AE0300 XB1.0 ?. Name src: OR PDB
BSCriticalSection BSFaceGenManager::QueueCritical;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF9134 PC1.0 0x00AE0134 XB1.0 ?. Name src: inferred
NiTPointerList<QueueNode*> kFaceGenQueue;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00544310 PC1.0 0x005449E0 XB1.0 ?.
QueueNode::QueueNode()
{
    Reset();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00543300 PC1.0 0x005439D0 XB1.0 ?.
QueueNode::~QueueNode()
{
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00542EC0 PC1.0 0x00543590 XB1.0 ?.
void QueueNode::Reset()
{
    pRef = 0;
    pBipedAnim = 0;
    bDone = false;
    bAttached = false;
    bDelete = false;
    bHelmet = false;
    spFaceNodeBiped = 0;
    spFaceNodeSkinned = 0;
    ucPriority = 0;
    spHelmetNode = 0;
    spHelmetModel = 0;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005433D0 PC1.0 0x00543AA0 XB1.0 ?.
void BSFaceGenManager::LoadQueuedHead(QueueNode* apNode)
{
    TESObjectREFR* pRef = apNode->pRef;
    if (!pRef)
        return;
    if (apNode->bHelmet)
    {
        if (bDebugFaceGenMultithreading.uValue.b)
            SendProgramFlowMessage("Loading Helmet in the background thread : %s", pRef->GetFormEditorID());
        if (apNode->pBipedAnim)
        {
            BSFaceGenModel* pModel = 0;
            NiNode* pNode = 0;
            apNode->pBipedAnim->LoadHelmetParts(pModel, pNode);
            apNode->spHelmetModel = pModel;
            apNode->spHelmetNode = pNode;
        }
        if (bDebugFaceGenMultithreading.uValue.b)
            SendProgramFlowMessage("Finished loading Helmet in the background thread");
    }
    else
    {
        TESNPC* pNPC = dynamic_cast<TESNPC*>(pRef->GetObjectReference());
        if (bDebugFaceGenMultithreading.uValue.b)
            SendProgramFlowMessage("Loading Head in the background thread : %s", pRef->GetFormEditorID());
        BSFaceGenNiNode* pBipedNode = 0;
        BSFaceGenNiNode* pSkinnedNode = 0;
        pNPC->InitHead(pBipedNode, pSkinnedNode);
        apNode->spFaceNodeBiped = pBipedNode;
        apNode->spFaceNodeSkinned = pSkinnedNode;
        if (bDebugFaceGenMultithreading.uValue.b)
            SendProgramFlowMessage("Finished loading Head in the background thread : %s", pRef->GetFormEditorID());
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00543500 PC1.0 0x00543BD0 XB1.0 ?.
void BSFaceGenManager::AttachQueuedHead(QueueNode* apNode)
{
    TESObjectREFR* pRef = apNode->pRef;
    if (bDebugFaceGenMultithreading.uValue.b)
        SendProgramFlowMessage("Attaching Head %s to Body", pRef->GetFormEditorID());
    BipedAnim* pBipedAnim = apNode->pBipedAnim;
    if (apNode->bHelmet)
    {
        pBipedAnim->AttachHelmet(apNode->spHelmetModel, apNode->spHelmetNode);
        return;
    }
    TESNPC* pNPC = (TESNPC*)pRef->GetObjectReference();
    pNPC->AttachHead(pRef, pBipedAnim, apNode->spFaceNodeBiped, apNode->spFaceNodeSkinned);
    if (pNPC->GetActorValue(ActorValue::VAMPIRISM))
    {
        pNPC->SetVampirismEffect((float)pNPC->GetActorValue(ActorValue::VAMPIRISM));
        if (((Actor*)pRef)->GetCurrentAIProcess())
            ((Actor*)pRef)->GetCurrentAIProcess()->Set3DUpdateFlag(1);
    }
    if (pRef != pPlayer)
    {
        SetReferenceIDOnScenegraph(apNode->spFaceNodeBiped, pRef->GetFormID());
        if (apNode->spFaceNodeSkinned)
            SetReferenceIDOnScenegraph(apNode->spFaceNodeSkinned, pRef->GetFormID());
    }
    if (apNode->spFaceNodeSkinned)
        apNode->spFaceNodeSkinned->UpdateNodeBound();
    apNode->spFaceNodeSkinned->pActor = (Actor*)pRef;
    apNode->spFaceNodeBiped->pActor = (Actor*)pRef;
    if (pRef != pPlayer || pPlayer->Is3rdPerson())
        pRef->m_spData3D->SetAppCulled(false);
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005495A0 PC1.0 0x00549BB0 XB1.0 ?.
bool BSFaceGenManager::AlreadyQueued(TESObjectREFR* apRef, bool abHelmet)
{
    GetInstance()->QueueCritical.Enter("AlreadyQueued");
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("ENTER CRITICAL SECTION : AlreadyQueued");
    NiTListIterator kPos;
    for (kPos = kFaceGenQueue.GetHeadPos(); kPos; kPos = kFaceGenQueue.GetNextPos(kPos))
    {
        QueueNode* pNode = kFaceGenQueue.Get(kPos);
        if (abHelmet == pNode->bHelmet && apRef == pNode->pRef)
        {
            GetInstance()->QueueCritical.Leave();
            if (bDebugFaceGenCriticalSection.uValue.b)
                SendProgramFlowMessage("LEAVE CRITICAL SECTION : AlreadyQueued");
            return true;
        }
    }
    GetInstance()->QueueCritical.Leave();
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("LEAVE CRITICAL SECTION : AlreadyQueued");
    return false;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00549660 PC1.0 0x00549C70 XB1.0 ?.
bool BSFaceGenManager::ChangePriorityIfAlreadyQueued(TESObjectREFR* apRef, UInt8 aucPriority, bool abHelmet)
{
    GetInstance()->QueueCritical.Enter("ChangePriorityIfAlreadyQueued");
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("ENTER CRITICAL SECTION : ChangePriorityIfAlreadyQueued");
    bool bFound = false;
    for (SInt32 i = 2; i; --i)
    {
        NiTListIterator kPos = kFaceGenQueue.GetHeadPos();
        QueueNode* pNode = 0;
        while (kPos)
        {
            pNode = kFaceGenQueue.Get(kPos);
            if (apRef == pNode->pRef)
                break;
            kPos = kFaceGenQueue.GetNextPos(kPos);
        }
        if (!kPos)
            continue;
        if (abHelmet == pNode->bHelmet)
            bFound = true;
        if (pNode->ucPriority == aucPriority)
            continue;
        if (pNode->ucPriority < aucPriority)
        {
            NiTListIterator kNext = kFaceGenQueue.GetNextPos(kPos);
            kFaceGenQueue.RemovePos(kPos);
            for (; kNext; kNext = kFaceGenQueue.GetNextPos(kNext))
            {
                if (kFaceGenQueue.Get(kNext)->ucPriority > aucPriority)
                    break;
            }
            if (kNext)
                kFaceGenQueue.InsertBefore((NiTListItem<QueueNode*>*)kNext, pNode);
            else
                kFaceGenQueue.AddTail(pNode);
        }
        else
        {
            NiTListIterator kPrev = kFaceGenQueue.GetPrevPos(kPos);
            kFaceGenQueue.RemovePos(kPos);
            for (; kPrev; kPrev = kFaceGenQueue.GetPrevPos(kPrev))
            {
                if (kFaceGenQueue.Get(kPrev)->ucPriority < aucPriority)
                    break;
            }
            if (kPrev)
                kFaceGenQueue.InsertAfter(kPrev, pNode);
            else
                kFaceGenQueue.AddHead(pNode);
        }
        pNode->ucPriority = aucPriority;
    }
    GetInstance()->QueueCritical.Leave();
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("LEAVE CRITICAL SECTION : ChangePriorityIfAlreadyQueued");
    return bFound;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00549880 PC1.0 0x00549E90 XB1.0 ?.
void BSFaceGenManager::MarkNodeForDeletion(TESObjectREFR* apRef, bool abHelmet)
{
    GetInstance()->QueueCritical.Enter(" Process Current Queue");
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("ENTER CRITICAL SECTION : MarkNodeForDeletion");
    NiTListIterator kPos;
    for (kPos = kFaceGenQueue.GetHeadPos(); kPos; kPos = kFaceGenQueue.GetNextPos(kPos))
    {
        QueueNode* pNode = kFaceGenQueue.Get(kPos);
        if (abHelmet == pNode->bHelmet && apRef == pNode->pRef)
        {
            LoadingSema.Wait();
            pNode->bDelete = true;
            LoadingSema.Signal();
            if (bDebugFaceGenMultithreading.uValue.b)
                SendProgramFlowMessage("Marked node for deletion: %s", pNode->pRef->GetFormEditorID());
            break;
        }
    }
    if (!kPos && bDebugFaceGenMultithreading.uValue.b)
        SendProgramFlowMessage("Could not find node in queue to mark for deletion: : %s", apRef->GetFormEditorID());
    GetInstance()->QueueCritical.Leave();
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("LEAVE CRITICAL SECTION : MarkNodeForDeletion");
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00549990 PC1.0 0x00549FA0 XB1.0 ?.
void BSFaceGenManager::ProcessCurrentQueue()
{
    GetInstance()->QueueCritical.Enter(" Process Current Queue");
    if (kFaceGenQueue.GetSize())
    {
        if (!GetInstance()->BackgroundLoadPoll(false))
            GetInstance()->BackgroundLoadBegin();
        NiTListIterator kPos;
        for (kPos = kFaceGenQueue.GetHeadPos(); kPos; kPos = kFaceGenQueue.GetNextPos(kPos))
        {
            QueueNode* pNode = kFaceGenQueue.Get(kPos);
            if (!pNode->pRef)
                pNode->bDelete = true;
            if (pNode->pRef->m_spData3D && pNode->bDone == true && !pNode->bAttached && !pNode->bDelete)
            {
                AttachQueuedHead(pNode);
                pNode->bAttached = true;
            }
        }
    }
    GetInstance()->QueueCritical.Leave();
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00549A60 PC1.0 0x0054A070 XB1.0 ?.
bool BSFaceGenManager::StillWork(UInt8 aucPriority)
{
    bool bWork = false;
    GetInstance()->QueueCritical.Enter("Still Work");
    if (kFaceGenQueue.GetSize() && kFaceGenQueue.GetHead()->ucPriority <= aucPriority)
        bWork = true;
    GetInstance()->QueueCritical.Leave();
    return bWork;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0054AE90 PC1.0 0x0054B4A0 XB1.0 ?.
void BSFaceGenManager::AddHeadToQueue(TESObjectREFR* apRef, BipedAnim* apBipedAnim, UInt8 aucPriority, bool abHelmet)
{
    if (ChangePriorityIfAlreadyQueued(apRef, aucPriority, abHelmet))
        return;
    GetInstance()->QueueCritical.Enter("AddHeadToQueue");
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("ENTER CRITICAL SECTION : AddHeadToQueue");
    if (bDebugFaceGenMultithreading.uValue.b)
        SendProgramFlowMessage("Adding Head to queue : %s", apRef->GetFormEditorID());
    if (GetInstance() && bUseFaceGenHeads.uValue.b)
    {
        if (apRef != pPlayer || !pPlayer->Is1stPersonBiped(apBipedAnim))
        {
            QueueNode* pNode = new QueueNode;
            pNode->pRef = apRef;
            pNode->pBipedAnim = apBipedAnim;
            pNode->ucPriority = aucPriority;
            pNode->bHelmet = abHelmet;
            NiTListIterator kPos;
            for (kPos = kFaceGenQueue.GetHeadPos(); kPos; kPos = kFaceGenQueue.GetNextPos(kPos))
            {
                if (kFaceGenQueue.Get(kPos)->ucPriority > aucPriority)
                    break;
            }
            if (kPos)
                kFaceGenQueue.InsertBefore((NiTListItem<QueueNode*>*)kPos, pNode);
            else
                kFaceGenQueue.AddTail(pNode);
            if (bDebugFaceGenMultithreading.uValue.b)
                SendProgramFlowMessage("Queue now has %d nodes", kFaceGenQueue.GetSize());
            if (!GetInstance()->BackgroundLoadPoll(false))
            {
                if (!bLoadBackgroundFaceGen.uValue.b || !FileFinder::GetFinderFileLoader()
                    || !FileFinder::GetFinderFileLoader()->bRequestsEnabled
                    || FileFinder::GetFinderFileLoader()->IsLoading() || FileFinder::GetFinderFileLoader()->IsLoaded())
                    GetInstance()->BackgroundLoadBegin();
            }
        }
    }
    GetInstance()->QueueCritical.Leave();
    if (bDebugFaceGenCriticalSection.uValue.b)
        SendProgramFlowMessage("LEAVE CRITICAL SECTION : AddHeadToQueue");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00545160 PC1.0 0x00545780 XB1.0 ?.
void BSFaceGenManager::BackgroundLoad()
{
    if (bDebugFaceGenMultithreading.uValue.b)
        SendProgramFlowMessage("Processing Heads");
    QueueCritical.Enter("");
    bool bEmpty = kFaceGenQueue.IsEmpty();
    bool bWork = true;
    QueueCritical.Leave();
    while (!bEmpty && bWork)
    {
        QueueCritical.Enter("Process Removal");
        NiTListIterator kPos = kFaceGenQueue.GetHeadPos();
        QueueNode* pFound = 0;
        if (bDebugFaceGenCriticalSection.uValue.b)
            SendProgramFlowMessage("ENTER CRITICAL SECTION : BackgroundLoader");
        while (kPos)
        {
            QueueNode* pNode = kFaceGenQueue.Get(kPos);
            if ((pNode->bDone && pNode->bAttached) || pNode->bDelete)
            {
                NiTListIterator kRemove = kFaceGenQueue.FindPos(pNode);
                if (kRemove)
                    kFaceGenQueue.RemovePos(kRemove);
                if (bDebugFaceGenMultithreading.uValue.b)
                    SendProgramFlowMessage("Removed node from queue : %s", pNode->pRef->GetFormEditorID());
                delete pNode;
                kPos = kFaceGenQueue.GetHeadPos();
            }
            else
                kPos = kFaceGenQueue.GetNextPos(kPos);
        }
        QueueCritical.Leave();
        if (bDebugFaceGenCriticalSection.uValue.b)
            SendProgramFlowMessage("LEAVE CRITICAL SECTION : BackgroundLoader");
        QueueCritical.Enter(" Process Current Queue");
        if (bDebugFaceGenCriticalSection.uValue.b)
            SendProgramFlowMessage("ENTER CRITICAL SECTION : BackgroundLoader");
        for (kPos = kFaceGenQueue.GetHeadPos(); kPos && !pFound; kPos = kFaceGenQueue.GetNextPos(kPos))
        {
            QueueNode* pNode = kFaceGenQueue.Get(kPos);
            if (pNode && !pNode->bDone && !pNode->bDelete)
                pFound = pNode;
        }
        QueueCritical.Leave();
        if (bDebugFaceGenCriticalSection.uValue.b)
            SendProgramFlowMessage("LEAVE CRITICAL SECTION : BackgroundLoader");
        LoadingSema.Wait();
        if (pFound && !pFound->bDelete)
        {
            bWork = true;
            LoadQueuedHead(pFound);
            if (!pFound->bDelete)
                pFound->bDone = true;
        }
        else
            bWork = false;
        LoadingSema.Signal();
        QueueCritical.Enter("");
        bEmpty = kFaceGenQueue.IsEmpty();
        QueueCritical.Leave();
    }
    if (bDebugFaceGenMultithreading.uValue.b)
        SendProgramFlowMessage("Processed Heads");
}
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00549AC0 PC1.0 0x0054A0D0 XB1.0 ?.
void BSFaceGenManager::PreloadFaceGenFiles(TESNPC* apNPC)
{
    BSStringT<char> kPath;
    char acTexture[256];
    BSFileLoader* pLoader = FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0;
    if (!bLoadBackgroundFaceGen.uValue.b || !pLoader || !pLoader->bRequestsEnabled)
        return;
    for (UInt32 i = 0; i < 9; i++)
    {
        TESModel* pModel = apNPC->GetRace()->GetHeadPartModel((RACE_HEAD_PART)i);
        TESTexture* pTexture = apNPC->GetRace()->GetHeadPartTexture((RACE_HEAD_PART)i);
        if (i == 2)
        {
            if (!apNPC->GetSex())
                continue;
        }
        else if (i == 1)
        {
            if (apNPC->GetSex() == 1)
                continue;
        }
        if (pModel && pModel->GetModelLength())
        {
            kPath.SPrintF("%s\\%s", "Meshes", pModel->GetModel());
            if (!pModelLoader->FindModel(kPath.m_data))
            {
                BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                    BSHash(kPath.m_data, BSHash::HASH_DIRECTORY), BSHash(kPath.m_data, BSHash::HASH_FILENAME), 0);
                if (pEntry)
                    pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
            }
            kPath.SPrintF("%s\\%s", "Meshes", pModel->GetModel());
            BSStringT<char> kEGM;
            BSStringT<char> kTRI;
            BSStringT<char> kEGT;
            const char* pEGM = GetAsEGMFile(kEGM, kPath.m_data);
            const char* pTRI = GetAsTRIFile(kTRI, kPath.m_data);
            const char* pEGT = GetAsEGTFile(kEGT, kPath.m_data);
            if (!GetFaceGenModel(pEGM, kPath.m_data, pTRI, pEGT, false, false))
            {
                if (pEGM)
                {
                    BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                        BSHash(pEGM, BSHash::HASH_DIRECTORY), BSHash(pEGM, BSHash::HASH_FILENAME), 0);
                    if (pEntry)
                        pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
                }
                if (pTRI)
                {
                    BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                        BSHash(pTRI, BSHash::HASH_DIRECTORY), BSHash(pTRI, BSHash::HASH_FILENAME), 0);
                    if (pEntry)
                        pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
                }
                if (pEGT)
                {
                    BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                        BSHash(pEGT, BSHash::HASH_DIRECTORY), BSHash(pEGT, BSHash::HASH_FILENAME), 0);
                    if (pEntry)
                        pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
                }
            }
        }
        if (pTexture && pTexture->GetTextureNameLength())
        {
            kPath.SPrintF("%s\\%s", "Textures", pTexture->GetTextureName());
            StandardizeTexturePath(kPath.m_data, acTexture);
            BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES,
                BSHash(acTexture, BSHash::HASH_DIRECTORY), BSHash(acTexture, BSHash::HASH_FILENAME), 0);
            if (pEntry)
                tes->PreloadTextureEntry(pEntry);
        }
    }
    if (apNPC->GetRace())
    {
        for (UInt32 j = 0; j < 5; j++)
        {
            const char* pFile = apNPC->GetRace()->GetRacePartTextureFile(apNPC->GetSex() * 5, j);
            if (pFile && strlen(pFile))
            {
                kPath.SPrintF("%s\\%s", "Textures", pFile);
                StandardizeTexturePath(kPath.m_data, acTexture);
                BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES,
                    BSHash(acTexture, BSHash::HASH_DIRECTORY), BSHash(acTexture, BSHash::HASH_FILENAME), 0);
                if (pEntry)
                    tes->PreloadTextureEntry(pEntry);
            }
        }
        TESModel* pBodyModel = TESRace::GetBodyTextureModel();
        if (pBodyModel && pBodyModel->GetModel() && pBodyModel->GetModelLength())
        {
            kPath.SPrintF("%s\\%s", "Meshes", pBodyModel->GetModel());
            if (!GetFaceGenModel(0, 0, 0, kPath.m_data, false, false))
            {
                BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                    BSHash(kPath.m_data, BSHash::HASH_DIRECTORY), BSHash(kPath.m_data, BSHash::HASH_FILENAME), 0);
                if (pEntry)
                    pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
            }
        }
        TESModel* pUpperModel = apNPC->GetSex() == 1 ? TESRace::GetFemaleUpperBodyTextureModel()
            : TESRace::GetMaleUpperBodyTextureModel();
        if (pUpperModel && pUpperModel->GetModel() && pUpperModel->GetModelLength())
        {
            kPath.SPrintF("%s\\%s", "Meshes", pUpperModel->GetModel());
            if (!GetFaceGenModel(0, 0, 0, kPath.m_data, false, false))
            {
                BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                    BSHash(kPath.m_data, BSHash::HASH_DIRECTORY), BSHash(kPath.m_data, BSHash::HASH_FILENAME), 0);
                if (pEntry)
                    pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
            }
        }
    }
    TESHair* pHair = apNPC->GetHair();
    if (pHair)
    {
        if (pHair->GetModel())
        {
            kPath.SPrintF("%s\\%s", "Meshes", pHair->GetModel());
            if (!pModelLoader->FindModel(kPath.m_data))
            {
                BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                    BSHash(kPath.m_data, BSHash::HASH_DIRECTORY), BSHash(kPath.m_data, BSHash::HASH_FILENAME), 0);
                if (pEntry)
                    pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
            }
            kPath.SPrintF("%s\\%s", "Meshes", pHair->GetModel());
            BSStringT<char> kEGM;
            BSStringT<char> kTRI;
            const char* pEGM = GetAsEGMFile(kEGM, kPath.m_data);
            const char* pTRI = GetAsTRIFile(kTRI, kPath.m_data);
            bool bCached = false;
            if (pEGM)
            {
                if (!GetInstance()->pModelMap)
                {
                    BSFaceGenModelMap* pMap = new BSFaceGenModelMap;
                    GetInstance()->pModelMap = pMap;
                    GetInstance()->pModelMap->SetMaxDataSize(BSFaceGenModelMap::DATA_TYPE_EGM, BSFaceGenManager::uiMaxEGMDataSize);
                    GetInstance()->pModelMap->SetMaxDataSize(BSFaceGenModelMap::DATA_TYPE_EGT, BSFaceGenManager::uiMaxEGTDataSize);
                }
                NiPointer<BSFaceGenModel> spModel;
                if (GetInstance()->pModelMap->GetAt(pEGM, spModel))
                    bCached = true;
                else
                {
                    BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                        BSHash(pEGM, BSHash::HASH_DIRECTORY), BSHash(pEGM, BSHash::HASH_FILENAME), 0);
                    if (pEntry)
                        pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
                }
            }
            if (!bCached && pTRI)
            {
                BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES,
                    BSHash(pTRI, BSHash::HASH_DIRECTORY), BSHash(pTRI, BSHash::HASH_FILENAME), 0);
                if (pEntry)
                    pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
            }
        }
        kPath.SPrintF("%s\\%s", "Textures", pHair->GetTextureName());
        StandardizeTexturePath(kPath.m_data, acTexture);
        BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES,
            BSHash(acTexture, BSHash::HASH_DIRECTORY), BSHash(acTexture, BSHash::HASH_FILENAME), 0);
        if (pEntry)
            tes->PreloadTextureEntry(pEntry);
    }
    TESEyes* pEyes = apNPC->GetEyeColor();
    if (pEyes)
    {
        if (!pEyes->GetTextureNameLength())
            return;
        kPath.SPrintF("%s\\%s", "Textures", pEyes->GetTextureName());
    }
    else
        kPath.SPrintF("%s", "Textures\\Characters\\Eyes\\EyeDefault.dds");
    StandardizeTexturePath(kPath.m_data, acTexture);
    BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES,
        BSHash(acTexture, BSHash::HASH_DIRECTORY), BSHash(acTexture, BSHash::HASH_FILENAME), 0);
    if (pEntry)
        tes->PreloadTextureEntry(pEntry);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFaceGenManager::GetUseEyeEnvMapping()
{
    return bUseEyeEnvMapping.uValue.b;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFaceGenModel::MeshDataExists()
{
    return pMeshData != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 BSFaceGenModelMap::GetMaxDataSize(DataType aDataType)
{
    return uiMaxDataSize[aDataType];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFaceGenNiNode::SetUsingLoResHead(bool a)
{
    bUsingLoResHead = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSShaderPPLightingProperty::TangentSpaceData* BSShaderPPLightingProperty::GetExtraDataPointers() const
{
    return spTangentSpaceData;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00543E10 PC1.0 0x005444E0 XB1.0 ?.
