// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h).
#ifndef GAMEBRYO_NIAVOBJECT_H
#define GAMEBRYO_NIAVOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <stddef.h>

class NiCullingProcess;
class NiNode;
class NiPropertyState;
class NiDynamicEffectState;
class NiRenderer;
template <class T> class NiTPointerAllocator;
template <class T0, class T1> class NiTListBase;
template <class T0> class NiTPointerList;
template <class T0, class T1> class NiTPointerListBase;

// Type location src: inferred.
// CLASS NiTListBase. Name src: EXE
template <>
class NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTListBase()
    {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTListBase() {}
    virtual void* NewItem() = 0;
    virtual void DeleteItem(void*) = 0;
    void FreeAllNodes();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00707A60 XB1.2.1 ? PC1.2 F0x008D3100 PC1.1 F0x006FD690 PC1.0 F0x006FD880 XB1.0 ?.
    void ProcessClone(NiCloningProcess& cloning);
    inline void AddHead(NiProperty* property);
    inline void AddTail(NiProperty* property);
    // Donor iteration API (Gamebryo 2.3 NiTListBase).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSize() const { return m_uiCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEmpty() const { return m_uiCount == 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetHeadPos() const { return m_pkHead; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetTailPos() const { return m_pkTail; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiProperty>& GetNext(void*& position) const
    {
        NiPointer<NiProperty>& element = static_cast<NiTListItem<NiPointer<NiProperty> >*>(position)->m_element;
        position = static_cast<NiTListItem<NiPointer<NiProperty> >*>(position)->m_pkNext;
        return element;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiProperty>& GetPrev(void*& position) const
    {
        NiPointer<NiProperty>& element = static_cast<NiTListItem<NiPointer<NiProperty> >*>(position)->m_element;
        position = static_cast<NiTListItem<NiPointer<NiProperty> >*>(position)->m_pkPrev;
        return element;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiProperty>& Get(void* position) const
    {
        return static_cast<NiTListItem<NiPointer<NiProperty> >*>(position)->m_element;
    }

    NiTListItem<NiPointer<NiProperty> >* m_pkHead;       // 04. Name src: Gamebryo 1.2.2.6
    NiTListItem<NiPointer<NiProperty> >* m_pkTail;       // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount;                   // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiTPointerListBase. Name src: EXE
template <>
class NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >
    : public NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >
{
public:
    // FUNCTION PC1.2.1 0x00707C10 XB1.2.1 ? PC1.2 0x008D32B0 PC1.1 F0x00570F30 PC1.0 F0x00564B40 XB1.0 ?.
    virtual ~NiTPointerListBase();
    virtual void* NewItem();
    virtual void DeleteItem(void* item);
    void AddHead(const NiPointer<NiProperty>& element);
    void AddTail(const NiPointer<NiProperty>& element);
    NiPointer<NiProperty> RemoveHead();
    NiPointer<NiProperty> RemoveTail();
    // Unlinks the node at pos and returns its element.
    NiPointer<NiProperty> RemovePos(void*& position);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* FindPos(const NiPointer<NiProperty>& element) const
    {
        NiTListItem<NiPointer<NiProperty> >* pos = m_pkHead;
        while (pos)
        {
            NiTListItem<NiPointer<NiProperty> >* current = pos;
            const NiPointer<NiProperty>& item = pos->m_element;
            pos = pos->m_pkNext;
            if (element == item)
                return current;
        }
        return 0;
    }
    NiPointer<NiProperty> Remove(const NiPointer<NiProperty>& element);
};

// Type location src: OR PDB.
// CLASS NiAVObject. Name src: EXE
class NiAVObject : public NiObjectNET
{
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend NiPoint3* GetGeometryWorldVertices(NiGeometry* apGeometry);
    friend bool FixNormals(NiGeometry* apSource, NiGeometry* apDest, float afTolerance, bool abDisplayMatches, bool abExtrudeMatches);
    friend bool RemoveEditorMarkers(NiAVObject* apNode);
    friend class BSTransCon;
    friend class HighProcess;
    friend class Main;
    friend class MenuConsole;
    friend class MiddleHighProcess;
    friend class Script;
    friend class Actor;
    friend class Animation;
    friend class ArrowProjectile;
    friend class Atmosphere;
    friend class BSShaderAccumulator;
    friend class BSTempEffectParticle;
    friend class BSTreeManager;
    friend class BSTreeNode;
    friend class BipedAnim;
    friend class Clouds;
    friend class DebugText;
    friend class GridDistantArray;
    friend class Interface;
    friend class InterfaceManager;
    friend class MagicBoltProjectile;
    friend class MagicHitEffect;
    friend class MagicProjectile;
    friend class MagicShaderHitEffect;
    friend class MapMenu;
    friend class Moon;
    friend class NiMeshParticleSystem;
    friend class NiMultiTargetTransformController;
    friend class NiNode;
    friend class NiParticleMeshes;
    friend class NiParticleMeshesData;
    friend class NiTransformController;
    friend class NiTreeCtrl;
    friend class PlayerCharacter;
    friend class RaceSexMenu;
    friend class ShadowLightShader;
    friend class ShadowSceneLight;
    friend class ShadowSceneNode;
    friend class Sky;
    friend class Stars;
    friend class Sun;
    friend class TES;
    friend class TESBoundObject;
    friend class TESObjectCELL;
    friend class TESObjectREFR;
    friend class TESSaveLoadGame;
    friend class TESWaterSystem;
    friend class Tile;
    friend class Tile3D;
    friend class bhkWorld;
protected:
    // FUNCTION PC1.2.1 0x00708450 XB1.2.1 0x825F2638 PC1.2 0x008D3AF0 PC1.1 0x006FDF80 PC1.0 0x006FE170 XB1.0 ?.
    NiAVObject();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00707D70 XB1.2.1 0x825F1B40 PC1.2 0x008D3410 PC1.1 0x006FD0D0 PC1.0 0x006FD2C0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707CA0 XB1.2.1 0x825F1A88 PC1.2 0x008D3340 PC1.1 0x006FCFF0 PC1.0 0x006FD1E0 XB1.0 ?.
    virtual ~NiAVObject();
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00707F00 XB1.2.1 0x825F29D8 PC1.2 0x008D35A0 PC1.1 0x006FDA30 PC1.0 0x006FDC20 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007081B0 XB1.2.1 0x825F2280 PC1.2 0x008D3850 PC1.1 0x006FDCF0 PC1.0 0x006FDEE0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00708330 XB1.2.1 0x825F2D58 PC1.2 0x008D39D0 PC1.1 0x006FDE70 PC1.0 0x006FE060 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707B50 XB1.2.1 0x825F2508 PC1.2 0x008D31F0 PC1.1 0x006FD780 PC1.0 0x006FD970 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707AF0 XB1.2.1 0x825F19F0 PC1.2 0x008D3190 PC1.1 0x006FD730 PC1.0 0x006FD920 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707AB0 XB1.2.1 0x825F1970 PC1.2 0x008D3150 PC1.1 0x006FD6F0 PC1.0 0x006FD8E0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007086B0 XB1.2.1 0x825F2EC8 PC1.2 0x008D3D50 PC1.1 0x006FE1D0 PC1.0 0x006FE3C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007075F0 XB1.2.1 0x825F1C30 PC1.2 0x008D2C90 PC1.1 0x006FD210 PC1.0 0x006FD400 XB1.0 ?.
    virtual void UpdateControllers(float fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void UpdateNodeBound();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void ApplyTransform(const NiMatrix3& kMat,
        const NiPoint3& kTrn, bool bOnLeft);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007073F0 XB1.2.1 0x825F1830 PC1.2 0x008D2AD0 PC1.1 0x006FCF00 PC1.0 0x006FD0A0 XB1.0 ?.
    virtual NiAVObject* GetObjectByName(const char* pcName);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707D80 XB1.2.1 0x825F2898 PC1.2 0x008D3420 PC1.1 0x006FD890 PC1.0 0x006FDA80 XB1.0 ?.
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate,
        bool bSelectiveUpdateTransforms, bool& bRigid);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
    // FUNCTION PC1.2.1 0x00707580 XB1.2.1 0x825F1B50 PC1.2 0x008D2C20 PC1.1 0x006FD1A0 PC1.0 0x006FD390 XB1.0 ?.
    virtual void UpdateDownwardPass(float fTime, bool bUpdateControllers);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
    // FUNCTION PC1.2.1 0x007075B0 XB1.2.1 0x825F1BB8 PC1.2 0x008D2C50 PC1.1 0x006FD1D0 PC1.0 0x006FD3C0 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(float fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES();).
    // FUNCTION PC1.2.1 F0x007075B0 XB1.2.1 ? PC1.2 F0x008D2C50 PC1.1 F0x006FD1D0 PC1.0 F0x006FD3C0 XB1.0 ?.
    virtual void UpdateRigidDownwardPass(float fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UpdatePropertiesDownward(NiPropertyState* pkParentState);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UpdateEffectsDownward(NiDynamicEffectState* pkParentState);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070C120 XB1.2.1 0x82600AF0 PC1.2 0x008D7830 PC1.1 0x007068C0 PC1.0 0x00706AB0 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void UpdateWorldBound()
    {
    }
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707A40 XB1.2.1 0x825F1880 PC1.2 0x008D30E0 PC1.1 0x006FD640 PC1.0 0x006FD830 XB1.0 ?.
    virtual void PurgeRendererData(NiRenderer* pkRenderer);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007073D0 XB1.2.1 0x825F1800 PC1.2 0x008D2AB0 PC1.1 0x006FCEE0 PC1.0 0x006FD080 XB1.0 ?.
    void Cull(NiCullingProcess& kCuller);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00707610 XB1.2.1 0x825F1C38 PC1.2 0x008D2CB0 PC1.1 0x006FD220 PC1.0 0x006FD410 XB1.0 ?.
    void UpdateProperties();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00707530 XB1.2.1 0x825F1788 PC1.2 0x008D2BD0 PC1.1 0x006FD150 PC1.0 0x006FD340 XB1.0 ?.
    NiProperty* GetProperty(SInt32 iType) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x004A1220 XB1.2.1 0x821CF4E8 PC1.2 0x004A10A0 PC1.1 0x00499450 PC1.0 0x004994E0 XB1.0 ?.
    void DetachProperty(NiProperty* pkProperty);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00405680 XB1.2.1 0x8211B700 PC1.2 0x00405640 PC1.1 0x00406AF0 PC1.0 0x00406C20 XB1.0 ?.
    void AttachProperty(NiProperty* pkProperty);
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (NiDynamicEffectStatePtr -> NiPointer<NiDynamicEffectState>).
    // FUNCTION PC1.2.1 0x00707980 XB1.2.1 0x825F2068 PC1.2 0x008D3020 PC1.1 0x006FD590 PC1.0 0x006FD780 XB1.0 ?.
    void UpdateEffects();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0047C930 XB1.2.1 0x821A8390 PC1.2 0x0047C770 PC1.1 0x004754F0 PC1.0 0x00475580 XB1.0 ?.
    void UpdateObjectControllers(float fTime, bool bProperties = true);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707370 XB1.2.1 0x825F1620 PC1.2 0x008D2A50 PC1.1 0x006FCE70 PC1.0 0x006FD020 XB1.0 ?.
    void Update(float fTime, bool bUpdateControllers);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007073A0 XB1.2.1 0x825F1678 PC1.2 0x008D2A80 PC1.1 0x006FCEA0 PC1.0 0x006FD050 XB1.0 ?.
    void UpdateSelected(float fTime);
    // Selective child update: flag 1 gates the update; flag 4 selects rigid.
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709E30 XB1.2.1 ? PC1.2 0x008D5580 PC1.1 - PC1.0 - XB1.0 ?.
    void DoSelectedUpdate(float fTime);

protected:
    // Folded helper bodies used by selective-update propagation.
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707770 XB1.2.1 0x825F1DC8 PC1.2 0x008D2E10 PC1.1 0x006FD370 PC1.0 0x006FD560 XB1.0 ?.
    bool HasTransformController() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007077A0 XB1.2.1 ? PC1.2 0x008D2E40 PC1.1 0x006FD3A0 PC1.0 0x006FD590 XB1.0 ?.
    bool HasPropertyController() const;
public:
    // GLOBAL PC1.2.1 0x00B3FA00 XB1.2.1 ? PC1.2 0x00BA4900 PC1.1 0x00B61F80 PC1.0 0x00B48300 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection PropertyStateCrit;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007077D0 XB1.2.1 0x825F1E88 PC1.2 0x008D2E70 PC1.1 0x006FD3D0 PC1.0 0x006FD5C0 XB1.0 ?.
    NiPointer<NiPropertyState> PushLocalProperties(
        NiPropertyState* pkParentState, bool bCopyOnChange);

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707A60 XB1.2.1 0x825F1900 PC1.2 0x008D3100 PC1.1 0x006FD690 PC1.0 0x006FD880 XB1.0 ?.
    void ProcessPropertyClones(NiTPointerList<NiPointer<NiProperty> >* properties,
        NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00707E40 XB1.2.1 0x825F2180 PC1.2 0x008D34E0 PC1.1 0x006FD960 PC1.0 0x006FDB50 XB1.0 ?.
    void CloneProperties(NiAVObject* pkDest,
        NiTPointerList<NiPointer<NiProperty> >* pkList,
        NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00707E90 XB1.2.1 0x825F21F0 PC1.2 0x008D3530 PC1.1 0x006FD9B0 PC1.0 0x006FDBA0 XB1.0 ?.
    void CopyMembers(NiAVObject* destination, NiCloningProcess& cloning);

public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetFlags() const;
    // flags
    enum
    {
        APP_CULLED_MASK                 = 0x0001,
        SELECTIVE_UPDATE_MASK           = 0x0002,
        SELECTIVE_XFORMS_MASK           = 0x0004,
        SELECTIVE_PROP_CONTROLLER_MASK  = 0x0008,
        SELECTIVE_RIGID_MASK            = 0x0010,
        DISPLAY_OBJECT_MASK             = 0x0020,
        DISABLE_SORTING                 = 0x0040,
        SELECTIVE_XFORMS_OVERRIDE_MASK  = 0x0080,
        IS_NODE                         = 0x0100
    };
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBit(bool bVal, UInt16 uMask);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBit(UInt16 uMask) const;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSelectiveUpdate(bool bSelectiveUpdate);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSelectiveUpdateTransforms(bool bSelectiveUpdateTransforms);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSelectiveUpdatePropertyControllers(bool bSelectiveUpdatePropertyControllers);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSelectiveUpdateRigid(bool bRigid);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSelectiveUpdate() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSelectiveUpdateTransforms() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSelectiveUpdatePropertyControllers() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSelectiveUpdateRigid() const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSortingDisabled() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAppCulled() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00404CD0 XB1.2.1 ? PC1.2 0x00404CE0 PC1.1 0x00404480 PC1.0 0x004043F0 XB1.0 ?.
    void SetAppCulled(bool bAppCulled);
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSortObject(bool sort);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSortObject() const;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDisplayObject(bool bDisplay);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDisplayObject() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetParent();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiNode* GetParent() const;
    typedef NiTPointerList<NiPointer<NiProperty> > NiPropertyList;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPropertyList& GetPropertyList();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPropertyList& GetPropertyList() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DetachAllProperties();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007074B0 XB1.2.1 0x825F16D0 PC1.2 0x008D2B50 PC1.1 0x006FD0E0 PC1.0 0x006FD2D0 XB1.0 ?.
    void AttachParent(NiNode* pkParent);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DetachParent();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetTranslate() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004044A0 PC1.0 0x00404410 XB1.0 ?.
    void SetTranslate(const NiPoint3& translate);
    // Name src: Gamebryo 2.3. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00404CF0 XB1.2.1 ? PC1.2 0x00404D00 PC1.1 0x004044C0 PC1.0 0x00404430 XB1.0 ?.
    void SetTranslate(float x, float y, float z);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotate(const NiMatrix3& rotate);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiMatrix3& GetRotate() const;
    void SetRotate(float fAngle, float x, float y, float z);
    void GetRotate(float& fAngle, float& x, float& y, float& z) const;
    void SetRotate(const NiQuaternion& kQuat);
    void GetRotate(NiQuaternion& kQuat) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x005B6860 XB1.2.1 0x82333DA8 PC1.2 0x005B6670 PC1.1 0x005A7E70 PC1.0 0x005A8170 XB1.0 ?.
    void SetRotateAboutCenter(const NiMatrix3& kRotate, const NiPoint3& kCenter, const NiPoint3& kTranslate);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetScale() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetScale(float fScale);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiTransform& GetLocalTransform() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldTranslate() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiMatrix3& GetWorldRotate() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWorldScale() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWorldTranslate(const NiPoint3& translate);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWorldRotate(const NiMatrix3& rotate);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWorldScale(float scale);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiCollisionObject* GetCollisionObject() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00435CE0 XB1.2.1 0x821598B8 PC1.2 0x00435B90 PC1.1 0x004329B0 PC1.0 0x00432A60 XB1.0 ?.
    void SetCollisionObject(NiCollisionObject* pkCollisionObject);

protected:
    UInt16 m_uFlags;                   // 18. Name src: OR PDB
    NiNode* m_pkParent;                 // 1C. Name src: Gamebryo 1.2.2.6
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiBound& GetWorldBound() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiTransform& GetWorldTransform() const;

protected:
    NiBound m_kWorldBound;              // 20. Name src: Gamebryo 1.2.2.6
    NiTransform m_kLocal;      // 30. Name src: Gamebryo 1.2.2.6
    NiTransform m_kWorld;      // 64. Name src: Gamebryo 1.2.2.6
    NiTPointerList<NiPointer<NiProperty> > m_kPropertyList; // 98. Name src: Gamebryo 1.2.2.6
    NiPointer<NiCollisionObject> m_spCollisionObject;       // A8. Name src: Gamebryo 1.2.2.6

public:
#ifdef VIBLIVION
    // BSShaderAccumulator::RenderPassList look-ahead, prefetch only: the property list's first node.
    void PrefetchPropertyList() const { VIBLIVION_PREFETCH(m_kPropertyList.m_pkHead); }
#endif
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWorldBound(const NiBound& kBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsVisualObject() const;
public:
    enum
    {
        MAX_POS = 6,
    };

protected:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyTransforms(const NiAVObject* pkSrc);
public:

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00708560 XB1.2.1 0x825F2760 PC1.2 0x008D3C00 PC1.1 0x006FE080 PC1.0 0x006FE270 XB1.0 ?.
    NiPointer<NiProperty> RemoveProperty(int iType);
};

#ifdef XENON
// Xbox: 16-byte NiMatrix3 rows make each NiTransform 0xC bytes larger.
#else
#endif
// Type location src: inferred.
struct NiAVObjectLayoutCheck
{
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #ifdef XENON
    #else
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #endif
    #ifdef XENON
    #else
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #endif
    #ifdef XENON
    #else
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #endif
};

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00749800 XB1.2.1 0x8211B788 PC1.2 0x007E43F0 PC1.1 0x006A03C0 PC1.0 0x0086A3A0 XB1.0 ?.
inline void NiTPointerListBase<NiTPointerAllocator<unsigned int>,
    NiPointer<NiProperty> >::AddHead(const NiPointer<NiProperty>& element)
{
    NiTListItem<NiPointer<NiProperty> >* node = static_cast<NiTListItem<NiPointer<NiProperty> >*>(NewItem());
    node->m_element = element;
    node->m_pkPrev = 0;
    node->m_pkNext = m_pkHead;
    if (m_pkHead)
        m_pkHead->m_pkPrev = node;
    else
        m_pkTail = node;
    m_pkHead = node;
    m_uiCount++;
}

#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
template <> void NiTArray<NiPointer<NiAVObject> >::SetSize(unsigned int size);
template <> void NiTArray<NiPointer<NiAVObject> >::SetAt(unsigned int index, const NiPointer<NiAVObject>& element);
#endif

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiAVObject::CopyTransforms(const NiAVObject* pkSrc)
{
    m_kLocal = pkSrc->m_kLocal;
    m_kWorld = pkSrc->m_kWorld;
}

#endif
