// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectREFR.h).
#ifndef TESSHARED_TESOBJECTREFR_H
#define TESSHARED_TESOBJECTREFR_H

#include "BSHavok/bhkWorld.h"
class TESObject;
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESChildCell.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectREFRDef.h"

struct REFR_LOCK;
class TESObjectWEAP;
class TESActorBase;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class ExtraLock;
class TESGlobal;
class NiObjectNET;
class TESContainer;
class Animation;
class ItemChange;
class ScriptLocals;

class NiNode;
class NiAVObject;
class NiCollisionObject;
class NiControllerSequence;
class NiMatrix3;
class BipedAnim;
class TESObjectCELL;
class Actor;
class TESWorldSpace;
class NiPoint3;
class TESTopic;
class MagicCaster;
class MagicTarget;

// Distances of a spoken voice.
// Show subtitles.
// GLOBAL PC1.2.1 0x00B13208 XB1.2.1 ? PC1.2 0x00B13208 PC1.1 0x00AFA9D8 PC1.0 0x00AE1488 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bGeneralSubtitles;

// Sets the collision group of a node tree.
// Checks for a record type in the open plugin.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004C9F60 XB1.2.1 ? PC1.2 0x004C9F70 PC1.1 0x004C1690 PC1.0 0x004C15A0 XB1.0 ?.
bool IsFormHeapMemoryLow();
// Finds a child node by name.
namespace BSUtilities { NiAVObject* GetObjectByName(NiAVObject* node, const char* name); NiMatrix3 GetRotationZToVector(NiPoint3 apVector); }

// Leading members of BSBound (declared by the skeletons without fields).
// Scratch data filled while sizing a reference's mask 8 save data.
// Type location src: FNV PDB.
// CLASS HavokSaveData. Name src: OR PDB
class HavokSaveData
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HavokSaveData()
    {
        cFlags = 0;
        sActiveBoneCount = 0;
        sInactiveBoneCount = 0;
        pRef = 0;
        pObj3D = 0;
        pCollisionRoot = 0;
    }

    UInt8 cFlags;                    // 00. Name src: OR PDB
    UInt8 pad01;                    // 01. Name src: inferred
    UInt16 sActiveBoneCount;                   // 02. Name src: OR PDB
    UInt16 sInactiveBoneCount;                   // 04. Name src: OR PDB
    UInt16 pad06;                   // 06. Name src: inferred
    TESObjectREFR* pRef;            // 08. Name src: OR PDB
    NiAVObject* pObj3D;             // 0C. Name src: OR PDB
    bhkNiCollisionObject* pCollisionRoot; // 10. Name src: OR PDB
};

// Updates the Havok objects of a scene graph.
// Updates the Havok objects of a scene graph.

// A placed instance of a base object. Slot names follow xOBSE (obse/GameObjects.h).
class DoorTeleportData;
class NiControllerManager;
class TESBoundObject;

// A placed reference read straight from its record.
// Type location src: inferred.
// CLASS DISTANT_3D_REF_DATA. Name src: OR PDB
struct DISTANT_3D_REF_DATA
{
    TESBoundObject* pBaseObj;  // 00 NAME. Name src: OR PDB
    NiPoint3 PosNorm;          // 04 DATA position (whole units) plus the XLOD offset. Name src: OR PDB
    float fScaleColor;         // 10 XSCL, as a percentage. Name src: OR PDB
    NiPoint3 Rotation;         // 14 DATA rotation. Name src: OR PDB
};
class TESAmmo;
class TESObjectARMO;
class TESObjectLIGH;
class TESObjectCLOT;
// Base object, angle and location of a reference.
// Type location src: inferred.
// CLASS OBJ_REFR. Name src: OR PDB
struct OBJ_REFR
{
    TESBoundObject* pObjectReference;  // 00. Name src: OR PDB
    NiPoint3 Angle;                    // 04. Name src: OR PDB
    NiPoint3 Location;                 // 10. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS TESObjectREFR. Name src: EXE
class TESObjectREFR : public TESForm, public TESChildCell
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend void PrintActorInfo(Actor* apActor, SInt32 aiLineHeight, SInt32* apY, SInt32* apY2);
    friend class ExtraDataList;
    friend class PlayerCharacter;
    friend class TES;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    friend class BSFaceGenManager;
#endif
    friend class TESObjectCELL;
    friend class ArrowProjectile;
    friend class DarknessEffect;
    friend class RaceSexMenu;
    friend class Actor;
    friend class AttachDistant3DTask;
    friend class AudioManager;
    friend class BSTempEffectDecal;
    friend class BSTempEffectGeometryDecal;
    friend class BipedAnim;
    friend class HighProcess;
    friend class InventoryChanges;
    friend class ParalysisEffect;
    friend class QueuedReference;
    friend class RagDollData;
    friend class Script;
    friend class TESDataHandler;
    friend class TESNPC;
    friend class TESSaveLoadGame;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC270 XB1.2.1 0x8221AB58 PC1.2 0x004DC270 PC1.1 0x004D1960 PC1.0 0x004D1B60 XB1.0 ?.
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apAVObjectIn);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004E0CF0 XB1.2.1 0x82216748 PC1.2 0x004E0CF0 PC1.1 0x004D57A0 PC1.0 0x004D5970 XB1.0 ?.
    static UInt32 GetLightingObjectType(NiAVObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DACF0 XB1.2.1 0x82215B98 PC1.2 0x004DACF0 PC1.1 0x004D0730 PC1.0 0x004D0930 XB1.0 ?.
    static void SaveHavokDataForCollisionObject(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DAC00 XB1.2.1 0x82215A38 PC1.2 0x004DAC00 PC1.1 0x004D0650 PC1.0 0x004D0850 XB1.0 ?.
    static void GetCollisionObjectSize(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA7F0 XB1.2.1 0x82215118 PC1.2 0x004DA7F0 PC1.1 0x004D0280 PC1.0 0x004D0480 XB1.0 ?.
    static void SaveControllerManager(NiControllerManager* apManager, float afTime);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E26F0 XB1.2.1 0x82222708 PC1.2 0x004E26F0 PC1.1 0x004D6870 PC1.0 0x004D6A30 XB1.0 ?.
    static bool AddFlames(NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE1C0 XB1.2.1 0x82222A08 PC1.2 0x004DE1C0 PC1.1 0x004D6A80 PC1.0 0x004D6C40 XB1.0 ?.
    static bool RemoveFlames(NiNode* apNode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsFlameNodeModel(NiAVObject* apObject);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE3C0 XB1.2.1 0x82222D70 PC1.2 0x004DE3C0 PC1.1 0x004D3150 PC1.0 0x004D3320 XB1.0 ?.
    static void RandomizeFlames(NiAVObject* apObj, float afPhase);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7FC0 XB1.2.1 ? PC1.2 0x004D7FB0 PC1.1 0x004CE3D0 PC1.0 0x004CE580 XB1.0 ?.
    REFR_LIGHT* GetLight();
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D8A60 XB1.2.1 ? PC1.2 0x004D8A60 PC1.1 0x004CEC80 PC1.0 0x004CEE30 XB1.0 ?.
    void SetLocationOnReferenceZ(float z);
    // Sets or clears form flag 0x8000.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6FE0 XB1.2.1 ? PC1.2 0x004D6FF0 PC1.1 0x004CD5F0 PC1.0 0x004CD7B0 XB1.0 ?.
    void SetVisibleDistant(bool abVal);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC550 XB1.2.1 0x8221BDB8 PC1.2 0x004DC550 PC1.1 0x004D1CC0 PC1.0 0x004D1EC0 XB1.0 ?.
    void ClearInterpolators();
    // Looks up a node of the reference by name.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D96F0 XB1.2.1 0x822247E0 PC1.2 0x004D96F0 PC1.1 0x004CF280 PC1.0 0x004CF430 XB1.0 ?.
    NiAVObject* GetActorBone(NiAVObject* apRoot, char* apSearch);
    // Remaining uses of the reference, 0xFF when the base form has none.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7510 XB1.2.1 0x822192E0 PC1.2 0x004D7500 PC1.1 0x004CDB20 PC1.0 0x004CDCD0 XB1.0 ?.
    char GetUses();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7570 XB1.2.1 0x82219370 PC1.2 0x004D7560 PC1.1 0x004CDB70 PC1.0 0x004CDD20 XB1.0 ?.
    float GetHealth();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DEEE0 XB1.2.1 0x82211970 PC1.2 0x004DEEE0 PC1.1 0x004D42E0 PC1.0 0x004D44B0 XB1.0 ?.
    virtual void PostDuplicateProcess(NiTPointerMap<TESForm*, TESForm*>* apCopyMap);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E00F0 XB1.2.1 0x82213B20 PC1.2 0x004E00F0 PC1.1 0x004D73E0 PC1.0 0x004D75A0 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA2D0 XB1.2.1 0x822144E0 PC1.2 0x004DA2D0 PC1.1 0x004CFDA0 PC1.0 0x004CFFA0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA3E0 XB1.2.1 0x82214700 PC1.2 0x004DA3E0 PC1.1 0x004CFEB0 PC1.0 0x004D00B0 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0580 XB1.2.1 0x82214090 PC1.2 0x004E0580 PC1.1 0x004D7870 PC1.0 0x004D7A30 XB1.0 ?.
    virtual void Revert(UInt32 arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E2BF0 XB1.2.1 0x822136E0 PC1.2 0x004E2BF0 PC1.1 0x004D70A0 PC1.0 0x004D7260 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E2D60 XB1.2.1 0x822138A8 PC1.2 0x004E2D60 PC1.1 0x004D71D0 PC1.0 0x004D7390 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6EA0 XB1.2.1 0x822169F0 PC1.2 0x004D6EB0 PC1.1 0x004CD470 PC1.0 0x004CD630 XB1.0 ?.
    virtual ENUM_FORM_ID GetSavedFormType();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DF6A0 XB1.2.1 0x82212A68 PC1.2 0x004DF6A0 PC1.1 0x004D6F30 PC1.0 0x004D70F0 XB1.0 ?.
    virtual void GetFormDetailedString(BSStringT<char>& aString);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6DB0 XB1.2.1 0x82212950 PC1.2 0x004D6DC0 PC1.1 0x004CD380 PC1.0 0x004CD540 XB1.0 ?.
    virtual void SetAltered(bool set);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6BF0 XB1.2.1 0x822110D8 PC1.2 0x004D6C00 PC1.1 0x004CF620 PC1.0 0x004CF820 XB1.0 ?.
    virtual void InitializeData();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9D00 XB1.2.1 0x82211360 PC1.2 0x004D9D00 PC1.1 0x004CF760 PC1.0 0x004CF960 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA0A0 XB1.2.1 0x82211D70 PC1.2 0x004DA0A0 PC1.1 0x004CFAF0 PC1.0 0x004CFCF0 XB1.0 ?.
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9B50 XB1.2.1 0x82211150 PC1.2 0x004D9B50 PC1.1 0x004D4200 PC1.0 0x004D43D0 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DF820 XB1.2.1 0x82212C28 PC1.2 0x004DF820 PC1.1 0x004D4A50 PC1.0 0x004D4C20 XB1.0 ?.
    virtual void InitItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9C30 XB1.2.1 0x82211240 PC1.2 0x004D9C30 PC1.1 0x004CF690 PC1.0 0x004CF890 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9B10 XB1.2.1 0x82224AE0 PC1.2 0x004D9B00 PC1.1 0x004D41D0 PC1.0 0x004D43A0 XB1.0 ?.
    virtual bool GetQuestObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D65E0 XB1.2.1 0x82216B08 PC1.2 0x004D6650 PC1.1 0x004CD4D0 PC1.0 0x004CD690 XB1.0 ?.
    virtual bool GetDangerous();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D65D0 XB1.2.1 ? PC1.2 0x004D6640 PC1.1 0x004CD4B0 PC1.0 0x004CD670 XB1.0 ?.
    virtual void SetDelete(bool abDeleted);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6DF0 XB1.2.1 0x822129E0 PC1.2 0x004D6E00 PC1.1 0x004CD3C0 PC1.0 0x004CD580 XB1.0 ?.
    virtual const char* GetFormEditorID();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DFE70 XB1.2.1 0x822132E0 PC1.2 0x004DFE70 PC1.1 0x004D5070 PC1.0 0x004D5240 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DFD10 XB1.2.1 0x822130C8 PC1.2 0x004DFD10 PC1.1 0x004D4F20 PC1.0 0x004D50F0 XB1.0 ?.
    virtual bool SavesBefore(TESForm* form);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0000 XB1.2.1 0x82213588 PC1.2 0x004E0000 PC1.1 0x004D5200 PC1.0 0x004D53D0 XB1.0 ?.
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    enum
    {
        kFlags_Persistent = 0x00000400,
        kFlags_Disabled   = 0x00000800,
        kFlags_Temporary  = 0x00004000,
    };

    // Returns the container of the base form (NPC, creature or container).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6D40 XB1.2.1 0x82212880 PC1.2 0x004D6D50 PC1.1 0x004CD310 PC1.0 0x004CD4D0 XB1.0 ?.
    TESContainer* HasContainer();

    // Builds the rotation matrix of the reference.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7AF0 XB1.2.1 0x8221AC70 PC1.2 0x004D7AE0 PC1.1 0x004CE0B0 PC1.0 0x004CE260 XB1.0 ?.
    NiMatrix3 GetOrientation();
    // Restores the saved Havok state of one collision object.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DAE60 XB1.2.1 0x82215DA8 PC1.2 0x004DAE60 PC1.1 0x004D0890 PC1.0 0x004D0A90 XB1.0 ?.
    static void LoadHavokDataForCollisionObject(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB080 XB1.2.1 0x822163B8 PC1.2 0x004DB080 PC1.1 0x004D0AB0 PC1.0 0x004D0CB0 XB1.0 ?.
    static void LoadHavokDataForCollisionObjectPreVersion81(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData);
    // Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D82E0 XB1.2.1 0x8221EC38 PC1.2 0x004D82D0 PC1.1 0x004CE520 PC1.0 0x004CE6D0 XB1.0 ?.
    void SetAction(OBJECT_ACTION type);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8270 XB1.2.1 0x8221EBB8 PC1.2 0x004D8260 PC1.1 0x004CE4B0 PC1.0 0x004CE660 XB1.0 ?.
    void ClearAction(OBJECT_ACTION type);
    // Whether the door is closed, given the change flags (read when 0).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6E60 XB1.2.1 0x822166C0 PC1.2 0x004D6E70 PC1.1 0x004CD430 PC1.0 0x004CD5F0 XB1.0 ?.
    bool GetOriginalDoorOpenByDefaultState(UInt32 aiFlags);
    // Quality of the base form, -1 unless the reference itself has a quality.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6600 XB1.2.1 ? PC1.2 0x004D6670 PC1.1 0x004CDC10 PC1.0 0x004CDDC0 XB1.0 ?.
    SInt32 GetQuality();
    // Gold in the container of the reference.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE160 XB1.2.1 ? PC1.2 0x004DE160 PC1.1 0x004D3060 PC1.0 0x004D3230 XB1.0 ?.
    SInt32 GetGoldCount();

    // Returns the owner (NPC or faction) of the reference or its cell.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB6B0 XB1.2.1 0x822183C8 PC1.2 0x004DB6B0 PC1.1 0x004D0F90 PC1.0 0x004D1190 XB1.0 ?.
    TESForm* GetOwner();
    // Sets the owner and clears the owner of a linked door.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB890 XB1.2.1 0x82218748 PC1.2 0x004DB890 PC1.1 0x004D1150 PC1.0 0x004D1350 XB1.0 ?.
    void SetOwner(TESForm* apOwner);
    // Removes the light (or spell effect light) from the scene and the extra data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8190 XB1.2.1 0x8221E908 PC1.2 0x004D8180 PC1.1 0x004D2240 PC1.0 0x004D2440 XB1.0 ?.
    void KillLight(bool abMagic);
    // Hands the animation data to a high process, or keeps it in the extra data.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D83B0 XB1.2.1 0x8221EDF0 PC1.2 0x004D83A0 PC1.1 0x004CE5F0 PC1.0 0x004CE7A0 XB1.0 ?.
    Animation* SetAnimation(Animation* apAnim);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7930 XB1.2.1 ? PC1.2 0x004D7920 PC1.1 0x004CDF30 PC1.0 0x004CE0E0 XB1.0 ?.
    TESObjectREFR* GetTravelHorse();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7FD0 XB1.2.1 ? PC1.2 0x004D7FC0 PC1.1 0x004CE3E0 PC1.0 0x004CE590 XB1.0 ?.
    REFR_LIGHT* GetSpellEffectLight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8250 XB1.2.1 ? PC1.2 0x004D8240 PC1.1 0x004CE490 PC1.0 0x004CE640 XB1.0 ?.
    UInt32 GetActionFlag();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8350 XB1.2.1 0x8221ECB8 PC1.2 0x004D8340 PC1.1 0x004CE590 PC1.0 0x004CE740 XB1.0 ?.
    void SetActionRef(TESObjectREFR* apRefIn);
    // Whether the reference can be used as furniture.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB9A0 XB1.2.1 0x82218B68 PC1.2 0x004DB9A0 PC1.1 0x004D1250 PC1.0 0x004D1450 XB1.0 ?.
    bool HasFreeMarker();
    // Flags the reference as deleted and altered and drops its 3D.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6640 XB1.2.1 0x8221E0C8 PC1.2 0x004D66B0 PC1.1 0x004CE2D0 PC1.0 0x004CE480 XB1.0 ?.
    void MarkAsDeleted();
    // Index of the first unused furniture marker, or -1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D73F0 XB1.2.1 0x82218BE0 PC1.2 0x004D73E0 PC1.1 0x004CDA10 PC1.0 0x004CDBC0 XB1.0 ?.
    SInt32 GetFirstFreeMarkerIndex();
    // Global variable of the ownership of the reference or its cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB7D0 XB1.2.1 0x822185A0 PC1.2 0x004DB7D0 PC1.1 0x004D1090 PC1.0 0x004D1290 XB1.0 ?.
    TESGlobal* GetOwnershipGlobal();
    // Faction rank required by the ownership, or 0.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB830 XB1.2.1 0x82218678 PC1.2 0x004DB830 PC1.1 0x004D10F0 PC1.0 0x004D12F0 XB1.0 ?.
    SInt32 GetOwnershipRank();

    // Returns a new inventory entry for an item, which the caller deletes.
    // Adds an item to the inventory.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7820 XB1.2.1 0x822198D0 PC1.2 0x004D7810 PC1.1 0x004CDE30 PC1.0 0x004CDFE0 XB1.0 ?.
    UInt32 GetSeed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7880 XB1.2.1 ? PC1.2 0x004D7870 PC1.1 0x004CDE90 PC1.0 0x004CE040 XB1.0 ?.
    void SetSeed(UInt32 aiSeed);
    // Linked reference from the extra data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7920 XB1.2.1 ? PC1.2 0x004D7910 PC1.1 0x004CDF20 PC1.0 0x004CE0D0 XB1.0 ?.
    TESObjectREFR* GetRandomTeleportMarker();
    // Adds the light of the reference to the shadow scene.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D80C0 XB1.2.1 0x8221E7C0 PC1.2 0x004D80B0 PC1.1 0x004D2170 PC1.0 0x004D2370 XB1.0 ?.
    void AddLight(bool abMagic);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8150 XB1.2.1 0x8221E8A0 PC1.2 0x004D8140 PC1.1 0x004D2200 PC1.0 0x004D2400 XB1.0 ?.
    void RemoveLight(bool abMagic);
    // Whether the reference is in an Oblivion cell or world.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7F40 XB1.2.1 0x8221E488 PC1.2 0x004D7F30 PC1.1 0x004D20C0 PC1.0 0x004D22C0 XB1.0 ?.
    bool IsInOblivion();
    // Extra data 0x4D value for references of the two marker base forms.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D78E0 XB1.2.1 ? PC1.2 0x004D78D0 PC1.1 0x004CDEE0 PC1.0 0x004CE090 XB1.0 ?.
    TESObjectREFR* GetXTarget();
    // Whether the base form has form type 0x1E.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6FA0 XB1.2.1 0x82216B48 PC1.2 0x004D6FB0 PC1.1 0x004CD5B0 PC1.0 0x004CD770 XB1.0 ?.
    bool MustBeVisibleDistant();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB3C0 XB1.2.1 0x82216BC0 PC1.2 0x004DB3C0 PC1.1 0x004D0CF0 PC1.0 0x004D0EF0 XB1.0 ?.
    bool MustRefPersist();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8720 XB1.2.1 0x822207A0 PC1.2 0x004D8710 PC1.1 0x004CE940 PC1.0 0x004CEAF0 XB1.0 ?.
    void AddBoundObjectItem(TESBoundObject* apObject, ExtraDataList* apExtra, SInt32 aiNumber);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8D70 XB1.2.1 0x82221368 PC1.2 0x004D8D70 PC1.1 0x004CEED0 PC1.0 0x004CF080 XB1.0 ?.
    ItemChange* GetInventoryItem(TESBoundObject* apObject, UInt32 aId);
    // Script locals of the reference.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7250 XB1.2.1 ? PC1.2 0x004D7240 PC1.1 0x004CD870 PC1.0 0x004CDA20 XB1.0 ?.
    ScriptLocals* GetScriptVariables();
    // Last reference that activated or acted on this one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8360 XB1.2.1 ? PC1.2 0x004D8350 PC1.1 0x004CE5A0 PC1.0 0x004CE750 XB1.0 ?.
    TESObjectREFR* GetActionRef();
    // New copy of the inventory stack with the given index.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D88F0 XB1.2.1 0x82220AD0 PC1.2 0x004D88E0 PC1.1 0x004CEB10 PC1.0 0x004CECC0 XB1.0 ?.
    ItemChange* GetInventoryItem(SInt32 aiIndex, bool abBarter);

    // FUNCTION PC1.2.1 0x004E2920 XB1.2.1 0x82210BC0 PC1.2 0x004E2920 PC1.1 0x004D6C90 PC1.0 0x004D6E50 XB1.0 ?.
    virtual ~TESObjectREFR();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DF1A0 XB1.2.1 0x82211FE8 PC1.2 0x004DF1A0 PC1.1 0x004D4590 PC1.0 0x004D4760 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6C40 XB1.2.1 0x82212790 PC1.2 0x004D6C50 PC1.1 0x004CFCF0 PC1.0 0x004CFEF0 XB1.0 ?.
    virtual bool Compare(TESForm* apCompare);

    // Shared with other one-field getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
    TESObjectCELL* GetParentCell();
    // Map name of the reference's cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE8D0 XB1.2.1 0x82223448 PC1.2 0x004DE8D0 PC1.1 0x004D6BD0 PC1.0 0x004D6D90 XB1.0 ?.
    void GetMapNameForLocation(BSStringT<char>& aOutMapName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8A30 XB1.2.1 0x82220C10 PC1.2 0x004D8A30 PC1.1 0x004CEC50 PC1.0 0x004CEE00 XB1.0 ?.
    void SetLocationOnReference(NiPoint3 arPoint);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetAngleOnReference() { return data.Angle; }
    // Sets the angle and marks it changed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D89A0 XB1.2.1 0x82220BB8 PC1.2 0x004D89A0 PC1.1 0x004CEBC0 PC1.0 0x004CED70 XB1.0 ?.
    void SetAngleOnReference(NiPoint3 aPoint);
    // Whether the base form is a horse.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D74D0 XB1.2.1 0x82218E88 PC1.2 0x004D74C0 PC1.1 0x004CDAE0 PC1.0 0x004CDC90 XB1.0 ?.
    bool IsHorse();
    // Crosshair target type of the reference.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE980 XB1.2.1 0x82223970 PC1.2 0x004DE980 PC1.1 0x004D3820 PC1.0 0x004D39F0 XB1.0 ?.
    SInt32 GetTargetType();
    // Full name of the base form, or "".
    // Whether the enable state parent chain has no loop.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0E40 XB1.2.1 ? PC1.2 0x004E0E40 PC1.1 0x004D81A0 PC1.0 0x004D8360 XB1.0 ?.
    bool CheckEnableParentLoop();
    // Sets or clears form flag 0x100000 on non-actors.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6F40 XB1.2.1 ? PC1.2 0x004D6F50 PC1.1 0x004CD540 PC1.0 0x004CD700 XB1.0 ?.
    void SetCenterOnCreation(bool abVal);
    // Sets or clears form flag 0x100.
    // Form flag 0x80000 getter.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ExtraDataList* GetExtra() { return &m_Extra; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSExtraData* GetExtraData(UInt8 aeType) { return this->m_Extra.GetExtraData(aeType); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDroppedRef();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPersistFlagValue();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTargeted();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7000 XB1.2.1 ? PC1.2 0x004EF860 PC1.1 0x004CD620 PC1.0 0x004E54F0 XB1.0 ?.
    bool HasTemp3D();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCenterOnCreation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D72B0 XB1.2.1 ? PC1.2 0x004D72A0 PC1.1 0x004CD8D0 PC1.0 0x004CDA80 XB1.0 ?.
    TESForm* GetMyOwner();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    REFR_LOCK* GetMyLock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetMerchantContainer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82219A10 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEnableStateInverse();
    // Detaches the reference from its parent cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC5B0 XB1.2.1 0x8221C3C8 PC1.2 0x004DC5B0 PC1.1 0x004D5B30 PC1.0 0x004D5CF0 XB1.0 ?.
    void RemoveWeapon();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DCCF0 XB1.2.1 0x8221DB18 PC1.2 0x004DCCF0 PC1.1 0x004D6230 PC1.0 0x004D63F0 XB1.0 ?.
    void RemoveAmmo();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC8F0 XB1.2.1 0x8221CDD8 PC1.2 0x004DC8F0 PC1.1 0x004D5E50 PC1.0 0x004D6010 XB1.0 ?.
    void RemoveShield(bool bcheckshieldtorch);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DCAB0 XB1.2.1 0x8221D440 PC1.2 0x004DCAB0 PC1.1 0x004D6000 PC1.0 0x004D61C0 XB1.0 ?.
    void RemoveTorch();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E1900 XB1.2.1 0x8221BE40 PC1.2 0x004E1900 PC1.1 0x004D8C10 PC1.0 0x004D8DD0 XB1.0 ?.
    void AttachWeapon(TESObjectWEAP* apWeapon);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E1DF0 XB1.2.1 0x8221D708 PC1.2 0x004E1DF0 PC1.1 0x004D90C0 PC1.0 0x004D9280 XB1.0 ?.
    void AttachAmmo(TESAmmo* apAmmo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E1B40 XB1.2.1 0x8221CA48 PC1.2 0x004E1B40 PC1.1 0x004D8E30 PC1.0 0x004D8FF0 XB1.0 ?.
    void AttachShield(TESObjectARMO* apShield);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E1C70 XB1.2.1 0x8221D068 PC1.2 0x004E1C70 PC1.1 0x004D8F50 PC1.0 0x004D9110 XB1.0 ?.
    void AttachTorch(TESObjectLIGH* apTorch);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DCF10 XB1.2.1 0x8221DDF8 PC1.2 0x004DCF10 PC1.1 0x004D1DC0 PC1.0 0x004D1FC0 XB1.0 ?.
    void RemoveRing(bool abLeft);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DCE60 XB1.2.1 0x8221DD18 PC1.2 0x004DCE60 PC1.1 0x004D1D10 PC1.0 0x004D1F10 XB1.0 ?.
    void AttachRing(TESObjectCLOT* apRing, bool abLeft);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DD000 XB1.2.1 0x8221DF90 PC1.2 0x004DD000 PC1.1 0x004D1EA0 PC1.0 0x004D20A0 XB1.0 ?.
    void RemoveAmulet();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DCF90 XB1.2.1 0x8221DEF0 PC1.2 0x004DCF90 PC1.1 0x004D1E40 PC1.0 0x004D2040 XB1.0 ?.
    void AttachAmulet(TESObjectCLOT* apAmulet);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E1F80 XB1.2.1 0x82221B50 PC1.2 0x004E1F80 PC1.1 0x004D66B0 PC1.0 0x004D6870 XB1.0 ?.
    void CleanUpTraps();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0D90 XB1.2.1 0x82218028 PC1.2 0x004E0D90 PC1.1 0x004D5920 PC1.0 0x004D5AF0 XB1.0 ?.
    void EndSequence(NiControllerSequence* apSequence);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8F20 XB1.2.1 0x82221E00 PC1.2 0x004D8F20 PC1.1 0x004CF0A0 PC1.0 0x004CF250 XB1.0 ?.
    bool CheckAndAddHavokChangeFlag(NiAVObject* apRoot);
    // Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D76F0 XB1.2.1 0x822195C0 PC1.2 0x004D76E0 PC1.1 0x004CDD00 PC1.0 0x004CDEB0 XB1.0 ?.
    const NiPoint3& GetLinkedDoorTeleportPosition();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6670 XB1.2.1 0x82220E48 PC1.2 0x004D66E0 PC1.1 0x004CED00 PC1.0 0x004CEEB0 XB1.0 ?.
    TESWorldSpace* GetWorldSpace();
    // Path space the reference is in.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8AF0 XB1.2.1 0x82220D08 PC1.2 0x004D8AF0 PC1.1 0x004D2B00 PC1.0 0x004D2CD0 XB1.0 ?.
    TESForm* GetSpace();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7A20 XB1.2.1 ? PC1.2 0x004D7A10 PC1.1 0x004CE010 PC1.0 0x004CE1C0 XB1.0 ?.
    void SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apCell, const NiPoint3& apPos, float afRotZ);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7730 XB1.2.1 0x82219630 PC1.2 0x004D7720 PC1.1 0x004CDD40 PC1.0 0x004CDEF0 XB1.0 ?.
    MapMarkerData* GetMapMarkerData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E3490 XB1.2.1 0x822171D8 PC1.2 0x004E3490 PC1.1 0x004D9A10 PC1.0 0x004D9BC0 XB1.0 ?.
    void InitAnimation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E2F70 XB1.2.1 0x822149F0 PC1.2 0x004E2F70 PC1.1 0x004D7B70 PC1.0 0x004D7D30 XB1.0 ?.
    void LoadAttachedAnimation(bool abLoadLastFinishedSequenceOnly);
    // Loads the attached animations from the save buffer.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E31E0 XB1.2.1 0x82215740 PC1.2 0x004E31E0 PC1.1 0x004D7DE0 PC1.0 0x004D7FA0 XB1.0 ?.
    void LoadHavokData(UInt16 aiSaveSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8E60 XB1.2.1 0x822214B8 PC1.2 0x004D8E60 PC1.1 0x004CEFA0 PC1.0 0x004CF150 XB1.0 ?.
    void SetOblivionEntryPoint(TESObjectREFR* apGate);
    // Reference set by SetOblivionEntryPoint.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8E40 XB1.2.1 ? PC1.2 0x004D8E40 PC1.1 0x004CEF80 PC1.0 0x004CF130 XB1.0 ?.
    TESObjectREFR* GetOblivionEntryGate();
    // Teleport data of a load door.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7630 XB1.2.1 0x82219488 PC1.2 0x004D7620 PC1.1 0x004CDC50 PC1.0 0x004CDE00 XB1.0 ?.
    DoorTeleportData* GetTeleport();
    // Whether the reference is a load door.
    // Position in front of a load door.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D88C0 XB1.2.1 0x82220A78 PC1.2 0x004D88B0 PC1.1 0x004CEAE0 PC1.0 0x004CEC90 XB1.0 ?.
    bool HasObjectId(UInt32 aId);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D89D0 XB1.2.1 ? PC1.2 0x004D89D0 PC1.1 0x004CEBF0 PC1.0 0x004CEDA0 XB1.0 ?.
    void SetAngleOnReferenceX(float afx);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D89F0 XB1.2.1 ? PC1.2 0x004D89F0 PC1.1 0x004CEC10 PC1.0 0x004CEDC0 XB1.0 ?.
    void SetAngleOnReferenceY(float afy);
    // Copies the extra data of a list into the reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7620 XB1.2.1 ? PC1.2 0x004D7610 PC1.1 0x004CDC00 PC1.0 0x004CDDB0 XB1.0 ?.
    void SetExtra(ExtraDataList* pextra);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006C5420 XB1.2.1 ? PC1.2 0x004D8990 PC1.1 F0x007042D0 PC1.0 F0x0066AC90 XB1.0 ?.
    void SetObjectReference(TESBoundObject* apObject);
    // Sets the position.
    // Returns rotX. Shares its code with TESCombatStyle::GetDodgeLeftRightMaxTime.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x004A9720 XB1.2.1 ? PC1.2 F0x0065A6E0 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
    float GetAngleX();
    // Sets the z rotation.
    // Open state of a door.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE660 XB1.2.1 0x822230C0 PC1.2 0x004DE660 PC1.1 0x004D33C0 PC1.0 0x004D3590 XB1.0 ?.
    DOOR_OPEN_STATE GetDoorOpenState();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D90D0 XB1.2.1 0x82223600 PC1.2 0x004D90D0 PC1.1 0x004CF250 PC1.0 0x004CF400 XB1.0 ?.
    void SetLastFinishedSequence(const char* apSequenceName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0840 XB1.2.1 0x82214858 PC1.2 0x004E0840 PC1.1 0x004D52F0 PC1.0 0x004D54C0 XB1.0 ?.
    UInt16 GetAttachedAnimationSaveSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E08D0 XB1.2.1 0x82214920 PC1.2 0x004E08D0 PC1.1 0x004D5380 PC1.0 0x004D5550 XB1.0 ?.
    void SaveAttachedAnimation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0970 XB1.2.1 0x82215580 PC1.2 0x004E0970 PC1.1 0x004D5420 PC1.0 0x004D55F0 XB1.0 ?.
    UInt16 GetHavokDataSaveSize(HavokSaveData* apHavokSaveData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0A40 XB1.2.1 0x822156C0 PC1.2 0x004E0A40 PC1.1 0x004D54F0 PC1.0 0x004D56C0 XB1.0 ?.
    void SaveHavokData(HavokSaveData* apHavokSaveData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DDCB0 XB1.2.1 0x82220ED0 PC1.2 0x004DDCB0 PC1.1 0x004D2BC0 PC1.0 0x004D2D90 XB1.0 ?.
    virtual TESObjectCELL* GetSaveParentCell();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DFF40 XB1.2.1 0x82213428 PC1.2 0x004DFF40 PC1.1 0x004D5140 PC1.0 0x004D5310 XB1.0 ?.
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9100 XB1.2.1 0x82223688 PC1.2 0x004D9100 PC1.1 0x004D3640 PC1.0 0x004D3810 XB1.0 ?.
    virtual float VoiceSoundFunction(TESTopic* apTopic, Actor* apTarget, bool abPlayerhead,
                                     bool abAlwaysPlay, bool abForceCorrectDuration); // 37
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6EF0 XB1.2.1 0x82216A78 PC1.2 0x004D6F00 PC1.1 0x004CD4C0 PC1.0 0x004CD680 XB1.0 ?.
    virtual bool GetCastShadows();                                 // 38
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB360 XB1.2.1 0x82216A88 PC1.2 0x004DB360 PC1.1 0x004D0C90 PC1.0 0x004D0E90 XB1.0 ?.
    virtual void SetCastShadows(bool abVal);                           // 39
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsProjectile() { return false; } // 3A
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7260 XB1.2.1 0x822180C8 PC1.2 0x004D7250 PC1.1 0x004CD880 PC1.0 0x004CDA30 XB1.0 ?.
    virtual float GetScale();                                      // 3B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8210 XB1.2.1 0x8221E9A8 PC1.2 0x004D8200 PC1.1 0x004CE450 PC1.0 0x004CE600 XB1.0 ?.
    virtual NiPoint3 GetStartingAngle();                 // 3C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8230 XB1.2.1 0x8221EA08 PC1.2 0x004D8220 PC1.1 0x004CE470 PC1.0 0x004CE620 XB1.0 ?.
    virtual NiPoint3 GetStartingLocation();                     // 3D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DD1A0 XB1.2.1 0x8221EA68 PC1.2 0x004DD1A0 PC1.1 0x004D22C0 PC1.0 0x004D24C0 XB1.0 ?.
    virtual void SetStartingPosition(NiPoint3 aposition);                  // 3E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8050 XB1.2.1 0x8221E6F0 PC1.2 0x004D8040 PC1.1 0x004CE3F0 PC1.0 0x004CE5A0 XB1.0 ?.
    virtual void UpdateRefLight();                                   // 3F
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8760 XB1.2.1 0x82220800 PC1.2 0x004D8750 PC1.1 0x004CE980 PC1.0 0x004CEB30 XB1.0 ?.
    virtual TESObjectREFR* RemoveItem(TESBoundObject* apObject, ExtraDataList* apExtra, SInt32 aiNumber, bool abStealing, bool abDropWorld, TESObjectREFR* apContainerObj, NiPoint3* apPoint, NiPoint3* apRotate, bool abDelete, bool abPreferStolen);                                                                                                                                         // 40
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D87E0 XB1.2.1 0x822208C0 PC1.2 0x004D87D0 PC1.1 0x004CEA00 PC1.0 0x004CEBB0 XB1.0 ?.
    virtual void RemoveItemType(ENUM_FORM_ID aeType, bool abStealing, SInt32 aiNumber);                 // 41
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D86D0 XB1.2.1 0x82220670 PC1.2 0x004D86C0 PC1.1 0x004CE8F0 PC1.0 0x004CEAA0 XB1.0 ?.
    virtual bool AddWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abForceEquip);                       // 42
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8810 XB1.2.1 0x82220988 PC1.2 0x004D8800 PC1.1 0x004CEA30 PC1.0 0x004CEBE0 XB1.0 ?.
    virtual bool RemoveWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra);       // 43
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoTrap(class TrapEntry* apTrap, class TargetEntry* apTarget);                   // 44 trap hit
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DDCF0 XB1.2.1 0x822211B0 PC1.2 0x004DDCF0 PC1.1 0x004D2C00 PC1.0 0x004D2DD0 XB1.0 ?.
    virtual void AddObjecttoContainer(TESBoundObject* apObj, ExtraDataList* apExtra, SInt32 aicount); // 45
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DDDE0 XB1.2.1 0x82221528 PC1.2 0x004DDDE0 PC1.1 0x004D2CF0 PC1.0 0x004D2EC0 XB1.0 ?.
    virtual void ReturnToOblivionEntryPoint();                     // 46
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8D90 XB1.2.1 0x822213D8 PC1.2 0x004D8D90 PC1.1 0x004CEEF0 PC1.0 0x004CF0A0 XB1.0 ?.
    virtual NiPoint3 GetLookingAtLocation();                     // 47 look-at position
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8BC0 XB1.2.1 0x82220F68 PC1.2 0x004D8BC0 PC1.1 0x004CED30 PC1.0 0x004CEEE0 XB1.0 ?.
    virtual MagicCaster* GetMagicCaster();                         // 48
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8C80 XB1.2.1 0x82221070 PC1.2 0x004D8C80 PC1.1 0x004CEDF0 PC1.0 0x004CEFA0 XB1.0 ?.
    virtual MagicTarget* GetMagicTarget();                         // 49
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESActorBase* GetTemplateActorBase() { return 0; } // 4A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetTemplateActorBase(TESActorBase* apTemplate) // 4B
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DDF90 XB1.2.1 0x82221748 PC1.2 0x004DDF90 PC1.1 0x004D2E80 PC1.0 0x004D3050 XB1.0 ?.
    virtual BSFaceGenNiNode* GetFaceNodeBiped(NiNode* apHeadNode);               // 4C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DDFD0 XB1.2.1 0x822217D0 PC1.2 0x004DDFD0 PC1.1 0x004D2EC0 PC1.0 0x004D3090 XB1.0 ?.
    virtual BSFaceGenNiNode* GetFaceNodeSkinned(NiNode* apHeadNode);             // 4D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D66A0 XB1.2.1 0x82221858 PC1.2 0x004D6710 PC1.1 0x004CEFE0 PC1.0 0x004CF190 XB1.0 ?.
    virtual BSFaceGenNiNode* GetFaceNode(NiNode* apHeadNode);                    // 4E
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D66B0 XB1.2.1 0x82221868 PC1.2 0x004D6720 PC1.1 0x004CEFF0 PC1.0 0x004CF1A0 XB1.0 ?.
    virtual BSFaceGenAnimationData* GetFaceAnimationData(NiNode* apHeadNode);                // 4F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8EA0 XB1.2.1 0x822218C0 PC1.2 0x004D8EA0 PC1.1 0x004CF020 PC1.0 0x004CF1D0 XB1.0 ?.
    virtual bool ClampToGround();                              // 50
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E48B0 XB1.2.1 0x82221AE8 PC1.2 0x004E48B0 PC1.1 0x004D9440 PC1.0 0x004D95F0 XB1.0 ?.
    virtual bool DetachHavok();                                   // 51
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E1FD0 XB1.2.1 0x82221BE0 PC1.2 0x004E1FD0 PC1.1 0x004D6700 PC1.0 0x004D68C0 XB1.0 ?.
    virtual void InitHavok();                                      // 52
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4080 XB1.2.1 0x8221A098 PC1.2 0x004E4080 PC1.1 0x004DA3D0 PC1.0 0x004DA580 XB1.0 ?.
    virtual NiAVObject* Load3D();                                     // 53
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0F80 XB1.2.1 0x8221B218 PC1.2 0x004E0F80 PC1.1 0x004D82C0 PC1.0 0x004D8480 XB1.0 ?.
    virtual void Set3D(NiAVObject* pNode);                              // 54
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00422DE0 XB1.2.1 0x8213EA18 PC1.2 F0x008B8BE0 PC1.1 0x0041FB30 PC1.0 0x0041FCA0 XB1.0 ?.
    virtual NiAVObject* Get3D();                                   // 55
#ifdef VIBLIVION
    // TESObjectCELL::RunAnimations look-ahead, prefetches only: the loads UpdateAnimation will make, a stage at a
    // time so each reads only lines an earlier stage fetched (0: base form and 3D node, 1: child array, 2: child 0).
    void PrefetchAnimation(int aiStage);
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC360 XB1.2.1 0x8221AF88 PC1.2 0x004DC360 PC1.1 0x004D1A50 PC1.0 0x004D1C50 XB1.0 ?.
    virtual NiPoint3 GetBoundMin();                               // 56
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC410 XB1.2.1 0x8221B068 PC1.2 0x004DC410 PC1.1 0x004D1B00 PC1.0 0x004D1D00 XB1.0 ?.
    virtual NiPoint3 GetBoundMax();                               // 57
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E3F30 XB1.2.1 0x82217E50 PC1.2 0x004E3F30 PC1.1 0x004D8060 PC1.0 0x004D8220 XB1.0 ?.
    virtual void UpdateAnimation();                                   // 58
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8370 XB1.2.1 0x8221ED48 PC1.2 0x004D8360 PC1.1 0x004CE5B0 PC1.0 0x004CE760 XB1.0 ?.
    virtual Animation* GetAnimation();                                 // 59
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BipedAnim* GetBiped();                                        // 5A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetBiped(BipedAnim* apBiped);                                    // 5B
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7E30 XB1.2.1 ? PC1.2 0x004D7E20 PC1.1 0x004CE360 PC1.0 0x004CE510 XB1.0 ?.
    float GetDistanceFromPoint(const NiPoint3& aPt);
    // Predicted movement over a time span.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DD070 XB1.2.1 0x8221E340 PC1.2 0x004DD070 PC1.1 0x004D2000 PC1.0 0x004D2200 XB1.0 ?.
    NiPoint3 GetDeltaForAngle(float afAngle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7E90 XB1.2.1 0x8221E1D8 PC1.2 0x004D7E80 PC1.1 0x004D1F50 PC1.0 0x004D2150 XB1.0 ?.
    float GetDistanceFromReference(TESObjectREFR* apRef, bool abDisabled = false);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7F80 XB1.2.1 0x8221E558 PC1.2 0x004D7F70 PC1.1 0x004CE390 PC1.0 0x004CE540 XB1.0 ?.
    bool IsNPC();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E1580 XB1.2.1 0x8221B9A8 PC1.2 0x004E1580 PC1.1 0x004D88C0 PC1.0 0x004D8A80 XB1.0 ?.
    bool ReplaceModel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA2A0 XB1.2.1 ? PC1.2 0x004DA2A0 PC1.1 0x004CFD70 PC1.0 0x004CFF70 XB1.0 ?.
    const char* GetFullName();
    // Rotation of the reference applied to a matrix.
    // Scales by the race height and weight, or by their inverse.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7C50 XB1.2.1 0x8221AE28 PC1.2 0x004D7C40 PC1.1 0x004CE210 PC1.0 0x004CE3C0 XB1.0 ?.
    NiMatrix3 MultipleMatrixByRace(NiMatrix3& apRotIn, bool abInverse);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7040 XB1.2.1 0x82216EA0 PC1.2 0x004D7030 PC1.1 0x004CD660 PC1.0 0x004CD810 XB1.0 ?.
    void SetRefPersists(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8A10 XB1.2.1 ? PC1.2 0x004D8A10 PC1.1 0x004CEC30 PC1.0 0x004CEDE0 XB1.0 ?.
    void SetAngleOnReferenceZ(float afz);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB4A0 XB1.2.1 0x82216DD8 PC1.2 0x004DB4A0 PC1.1 0x004D0DD0 PC1.0 0x004D0FD0 XB1.0 ?.
    bool GetRefPersists();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4690 XB1.2.1 0x822200D0 PC1.2 0x004E4690 PC1.1 0x004D9240 PC1.0 0x004D9400 XB1.0 ?.
    void Disable();
    // Replaces the reference counted niNode.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7D10 XB1.2.1 0x8221B8B8 PC1.2 0x004D7D00 PC1.1 0x004D1C50 PC1.0 0x004D1E50 XB1.0 ?.
    void Set3DSimple(NiAVObject* ap3D);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC100 XB1.2.1 0x8221A8C0 PC1.2 0x004DC100 PC1.1 0x004D59D0 PC1.0 0x004D5BA0 XB1.0 ?.
    void UpdateReference3D();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004D6700 XB1.2.1 ? PC1.2 0x004D6770 PC1.1 0x004CF3B0 PC1.0 0x004CF560 XB1.0 ?.
    bool HasFlameNodeModel();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004D6F20 XB1.2.1 ? PC1.2 0x004D6F30 PC1.1 0x004CD520 PC1.0 0x004CD6E0 XB1.0 ?.
    bool GetRefIgnoreFriendlyHits();
    // Visible-when-distant form flag (0x8000).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6FD0 XB1.2.1 ? PC1.2 0x004D6FE0 PC1.1 0x004CD5E0 PC1.0 0x004CD7A0 XB1.0 ?.
    bool GetVisibleDistant();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE100 XB1.2.1 0x82221FB8 PC1.2 0x004DE100 PC1.1 0x004D3000 PC1.0 0x004D31D0 XB1.0 ?.
    void RestoreRagDollData(RagDollData* pragdata);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8FB0 XB1.2.1 0x82221EE8 PC1.2 0x004D8FB0 PC1.1 0x004CF120 PC1.0 0x004CF2D0 XB1.0 ?.
    float GetWeightInContainer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA4F0 XB1.2.1 0x82214CC0 PC1.2 0x004DA4F0 PC1.1 0x004CFFD0 PC1.0 0x004D01D0 XB1.0 ?.
    void ResetAttachedAnimation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE460 XB1.2.1 0x82222E50 PC1.2 0x004DE460 PC1.1 0x004D31E0 PC1.0 0x004D33B0 XB1.0 ?.
    void SetDoorOpenState(bool abOpen, bool abSnap);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB760 XB1.2.1 0x822184F8 PC1.2 0x004DB760 PC1.1 0x004D1030 PC1.0 0x004D1230 XB1.0 ?.
    bool IsPartofEvilFaction();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7A50 XB1.2.1 0x82219F68 PC1.2 0x004D7A40 PC1.1 0x004CE020 PC1.0 0x004CE1D0 XB1.0 ?.
    bool GetLeveledCreature();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7A90 XB1.2.1 0x8221A008 PC1.2 0x004D7A80 PC1.1 0x004CE060 PC1.0 0x004CE210 XB1.0 ?.
    void SetLeveledCreature(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB520 XB1.2.1 0x82218158 PC1.2 0x004DB520 PC1.1 0x004D0E30 PC1.0 0x004D1030 XB1.0 ?.
    void SetScale(float newscale);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9040 XB1.2.1 0x822226B0 PC1.2 0x004D9040 PC1.1 0x004CF1A0 PC1.0 0x004CF350 XB1.0 ?.
    bool HasQuestObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D79A0 XB1.2.1 ? PC1.2 0x004D7990 PC1.1 0x004CDFA0 PC1.0 0x004CE150 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetEnableStateChildList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DBF90 XB1.2.1 0x82219C60 PC1.2 0x004DBF90 PC1.1 0x004D1800 PC1.0 0x004D1A00 XB1.0 ?.
    void UpdateEnableStateChildrenFlagsRecursive();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D70E0 XB1.2.1 0x82216FB8 PC1.2 0x004D70D0 PC1.1 0x004CD700 PC1.0 0x004CD8B0 XB1.0 ?.
    void InitScript();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7240 XB1.2.1 ? PC1.2 0x004D7230 PC1.1 0x004CD860 PC1.0 0x004CDA10 XB1.0 ?.
    Script* GetScriptPointer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE770 XB1.2.1 0x82223250 PC1.2 0x004DE770 PC1.1 0x004D34D0 PC1.0 0x004D36A0 XB1.0 ?.
    bool IsAnOwner(Actor* pOwner, bool busefaction);
    // Whether activating the reference is a crime for the player.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DEBF0 XB1.2.1 0x82223DF0 PC1.2 0x004DEBF0 PC1.1 0x004D3A70 PC1.0 0x004D3C40 XB1.0 ?.
    bool IsCrimeToActivate();
    // Finds a free furniture marker near a position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DBAE0 XB1.2.1 0x82218F08 PC1.2 0x004DBAE0 PC1.1 0x004D1380 PC1.0 0x004D1580 XB1.0 ?.
    bool GetClosestFreeMarker(const NiPoint3& aLocation, bool abSitOK, bool abSleepOK, class FurnitureMark& aOutMarker, UInt32& aiOutMarkerIndex);
    // Attaches a magic light effect's light to the reference.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7FE0 XB1.2.1 ? PC1.2 0x004D7FD0 PC1.1 0x004D6390 PC1.0 0x004D6550 XB1.0 ?.
    void SetSpellEffectLight(class NiPointLight* apLight);
    // Finds the closest free marker, ignoring the second filter.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0E20 XB1.2.1 ? PC1.2 0x004E0E20 PC1.1 0x004D59B0 PC1.0 0x004D5B80 XB1.0 ?.
    bool GetClosestFreeSitMarker(const NiPoint3& aLocation, class FurnitureMark& aOutMarker, UInt32& aiOutMarkerIndex);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8B90 XB1.2.1 0x82220DF8 PC1.2 0x004D8B90 PC1.1 0x004D2B90 PC1.0 0x004D2D60 XB1.0 ?.
    bool GetInterior();
    // Inventory value from the shared or own container changes; -1 without a container.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8950 XB1.2.1 0x82220B48 PC1.2 0x004D8940 PC1.1 0x004CEB70 PC1.0 0x004CED20 XB1.0 ?.
    SInt32 GetInventoryCount(bool abBarter);
    // Lock data of the reference, if any.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7740 XB1.2.1 0x82219700 PC1.2 0x004D7730 PC1.1 0x004CDD50 PC1.0 0x004CDF00 XB1.0 ?.
    REFR_LOCK* GetLock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7990 XB1.2.1 0x82219968 PC1.2 0x004D7980 PC1.1 0x004CDF90 PC1.0 0x004CE140 XB1.0 ?.
    TESObjectREFR* GetEnableStateParent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DD850 XB1.2.1 0x8221FC28 PC1.2 0x004DD850 PC1.1 0x004D6400 PC1.0 0x004D65C0 XB1.0 ?.
    void Enable();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8880 XB1.2.1 0x82220A20 PC1.2 0x004D8870 PC1.1 0x004CEAA0 PC1.0 0x004CEC50 XB1.0 ?.
    bool WearingObject(TESBoundObject* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7780 XB1.2.1 0x822197B0 PC1.2 0x004D7770 PC1.1 0x004CDD90 PC1.0 0x004CDF40 XB1.0 ?.
    SInt32 GetLockLevel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DBEA0 XB1.2.1 0x82219880 PC1.2 0x004DBEA0 PC1.1 0x004D1710 PC1.0 0x004D1910 XB1.0 ?.
    void UnLock();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DBDF0 XB1.2.1 0x82219678 PC1.2 0x004DBDF0 PC1.1 0x004D1660 PC1.0 0x004D1860 XB1.0 ?.
    REFR_LOCK* AddLock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DBE40 XB1.2.1 0x82219700 PC1.2 0x004DBE40 PC1.1 0x004D16B0 PC1.0 0x004D18B0 XB1.0 ?.
    void Lock();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D77D0 XB1.2.1 0x82219800 PC1.2 0x004D77C0 PC1.1 0x004CDDE0 PC1.0 0x004CDF90 XB1.0 ?.
    ExtraLock* GetExtraLock();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9070 XB1.2.1 0x82223538 PC1.2 0x004D9070 PC1.1 0x004CF1F0 PC1.0 0x004CF3A0 XB1.0 ?.
    void AddLockChange();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DD260 XB1.2.1 0x8221EFB0 PC1.2 0x004DD260 PC1.1 0x004D2380 PC1.0 0x004D2580 XB1.0 ?.
    bool Activate(TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aiCount);
    // Whether a furniture marker is free.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D72C0 XB1.2.1 0x82218988 PC1.2 0x004D72B0 PC1.1 0x004CD8E0 PC1.0 0x004CDA90 XB1.0 ?.
    bool GetMarkerUsed(UInt32 aiMarkerIndex);
    // Placed position and heading of a furniture marker.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB9D0 XB1.2.1 ? PC1.2 0x004DB9D0 PC1.1 0x004D1280 PC1.0 0x004D1480 XB1.0 ?.
    bool GetMarkerAtIndex(SInt32 aiIndex, class FurnitureMark& aOutMarker);
    // Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8260 XB1.2.1 0x8221EB60 PC1.2 0x004D8250 PC1.1 0x004CE4A0 PC1.0 0x004CE650 XB1.0 ?.
    bool GetAction(OBJECT_ACTION type);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE880 XB1.2.1 0x822233A8 PC1.2 0x004DE880 PC1.1 0x004D35F0 PC1.0 0x004D37C0 XB1.0 ?.
    bool IsOwnerEvil(TESForm* apOwner);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7D80 XB1.2.1 0x8221E068 PC1.2 0x004D7D70 PC1.1 0x004D1F10 PC1.0 0x004D2110 XB1.0 ?.
    void MarkAsPickedUp();
    // Takes an item reference into this reference's inventory.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DDC40 XB1.2.1 0x822206F8 PC1.2 0x004DDC40 PC1.1 0x004D2A90 PC1.0 0x004D2C60 XB1.0 ?.
    void AddReferenceItem(TESObjectREFR* apObject, SInt32 aiNumber, bool abFlag, bool abWearit);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7470 XB1.2.1 0x82218CD0 PC1.2 0x004D7460 PC1.1 0x004CDA80 PC1.0 0x004CDC30 XB1.0 ?.
    void FreeUpAllMarkers();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7300 XB1.2.1 0x82218A10 PC1.2 0x004D72F0 PC1.1 0x004CD920 PC1.0 0x004CDAD0 XB1.0 ?.
    void SetMarkerUsed(UInt32 aiMarkerIndex, bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7190 XB1.2.1 0x82217098 PC1.2 0x004D7180 PC1.1 0x004CD7B0 PC1.0 0x004CD960 XB1.0 ?.
    bool RunScript();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D74B0 XB1.2.1 0x82218E38 PC1.2 0x004D74A0 PC1.1 0x004CDAC0 PC1.0 0x004CDC70 XB1.0 ?.
    bool IsFurniture();
    // Stores a light in the ExtraLight data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DD130 XB1.2.1 0x8221E5E0 PC1.2 0x004DD130 PC1.1 0x004D2100 PC1.0 0x004D2300 XB1.0 ?.
    void SetLight(class NiPointLight* apLight);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC070 XB1.2.1 0x82219EA0 PC1.2 0x004DC070 PC1.1 0x004D18D0 PC1.0 0x004D1AD0 XB1.0 ?.
    bool GetRespawn();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9310 XB1.2.1 0x82224158 PC1.2 0x004D9310 PC1.1 0x004D3CD0 PC1.0 0x004D3EA0 XB1.0 ?.
    void AttachSound(bool abAttach);
    // Setters of linked references in the extra data. Names unknown.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004DBF60 XB1.2.1 0x822199B0 PC1.2 0x004DBF60 PC1.1 0x004D17D0 PC1.0 0x004D19D0 XB1.0 ?.
    void SetEnableStateParent(TESObjectREFR* ref);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004DBF00 XB1.2.1 ? PC1.2 0x004DBF00 PC1.1 0x004D1770 PC1.0 0x004D1970 XB1.0 ?.
    void SetRandomTeleportMarker(TESObjectREFR* ref);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004DBF30 XB1.2.1 ? PC1.2 0x004DBF30 PC1.1 0x004D17A0 PC1.0 0x004D19A0 XB1.0 ?.
    void SetMerchantContainer(TESObjectREFR* ref);
    // Sets the horse of the reference, accepting only horse creatures.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7940 XB1.2.1 ? PC1.2 0x004D7930 PC1.1 0x004CDF40 PC1.0 0x004CE0F0 XB1.0 ?.
    void SetTravelHorse(TESObjectREFR* ref);
    // Returns the ExtraTeleport data, adding it when missing.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7640 XB1.2.1 0x822194D0 PC1.2 0x004D7630 PC1.1 0x004CDC60 PC1.0 0x004CDE10 XB1.0 ?.
    DoorTeleportData* AddTeleport();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D76D0 XB1.2.1 ? PC1.2 0x004D76C0 PC1.1 0x004CDCE0 PC1.0 0x004CDE90 XB1.0 ?.
    void RemoveTeleport();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D79B0 XB1.2.1 ? PC1.2 0x004D79A0 PC1.1 0x004CDFB0 PC1.0 0x004CE160 XB1.0 ?.
    TESWorldSpace* GetPackageStartLocationWorld();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D79D0 XB1.2.1 ? PC1.2 0x004D79C0 PC1.1 0x004CDFD0 PC1.0 0x004CE180 XB1.0 ?.
    TESObjectCELL* GetPackageStartLocationInteriorCell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB900 XB1.2.1 0x82218808 PC1.2 0x004DB900 PC1.1 0x004D11C0 PC1.0 0x004D13C0 XB1.0 ?.
    void RemoveOwner();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9B40 XB1.2.1 ? PC1.2 F0x004D9B40 PC1.1 F0x00771F00 PC1.0 F0x007FF0E0 XB1.0 ?.
    virtual TESBoundObject* GetObjectReference(); // 5C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8D00 XB1.2.1 0x8211B490 PC1.2 0x006D06F0 PC1.1 0x00405380 PC1.0 0x004055E0 XB1.0 ?.
    virtual const NiPoint3& GetLocationOnReference();                                       // 5D
    // Position of the package start location, or the reference's own.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D79F0 XB1.2.1 0x82219E28 PC1.2 0x004D79E0 PC1.1 0x004CDFF0 PC1.0 0x004CE1A0 XB1.0 ?.
    const NiPoint3& GetPackageStartLocationCoord();
    // Whether the base form is of type 0x24 with value 4 at +0x104.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D66E0 XB1.2.1 0x822234F8 PC1.2 0x004D6750 PC1.1 0x004CF1D0 PC1.0 0x004CF380 XB1.0 ?.
    virtual void MoveHavok(bool abForceRec);                               // 5E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetActionComplete(bool bValue) // 5F
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetMovementComplete(bool abValue) // 60
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DDB00 XB1.2.1 0x82220490 PC1.2 0x004DDB00 PC1.1 0x004D2950 PC1.0 0x004D2B20 XB1.0 ?.
    virtual void ResetInventory(bool abLeveledOnly);               // 61
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsMobileObject() { return false; } // 62
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SIT_SLEEP_STATE GetSitSleepState();                             // 63
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsActor() { return false; } // 64
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8AA0 XB1.2.1 0x82220C68 PC1.2 0x004D8AA0 PC1.1 0x004CECC0 PC1.0 0x004CEE70 XB1.0 ?.
    virtual void SetParentCell(TESObjectCELL* apCell);                  // 65
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7DD0 XB1.2.1 0x8221E138 PC1.2 0x004D7DC0 PC1.1 0x004CE300 PC1.0 0x004CE4B0 XB1.0 ?.
    virtual bool IsDead(bool bNotEssential);                                 // 66
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsKnockedOut() { return 0; } // 67
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsParalyzed() { return false; } // 68

    // FUNCTION PC1.2.1 0x004D9A70 XB1.2.1 0x82210AA8 PC1.2 0x004D9A70 PC1.1 0x004D4150 PC1.0 0x004D4320 XB1.0 ?.
    TESObjectREFR();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6F00 XB1.2.1 ? PC1.2 0x004D6F10 PC1.1 0x004CD4F0 PC1.0 0x004CD6B0 XB1.0 ?.
    void SetDroppedRef(bool abVal);
    // Sets or clears form flag 0x40000.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6F80 XB1.2.1 ? PC1.2 0x004D6F90 PC1.1 0x004CD580 PC1.0 0x004CD740 XB1.0 ?.
    void SetTargeted(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D7010 XB1.2.1 ? PC1.2 0x004D7010 PC1.1 0x004CD630 PC1.0 0x004CD7E0 XB1.0 ?.
    void SetHasTemp3D(bool abVal);

    // Defined where used (needs TESObject). Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004364E0 XB1.2.1 ? PC1.2 0x00436270 PC1.1 0x00432B20 PC1.0 0x00432C80 XB1.0 ?.
    bool IsMarker();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEnableStateInverse(bool abInverse);
protected:
    OBJ_REFR data;                  // 1C. Name src: OR PDB
    float fRefScale;                // 38. Name src: OR PDB
    NiPointer<NiAVObject> m_spData3D;   // 3C. Name src: OR PDB
    TESObjectCELL* pParentCell;      // 40. Name src: OR PDB
    ExtraDataList m_Extra;        // 44. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetQuestObject(bool abQuest)
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA760 XB1.2.1 0x82215050 PC1.2 0x004DA760 PC1.1 0x004D0200 PC1.0 0x004D0400 XB1.0 ?.
    static UInt16 GetControllerManagerSaveSize(NiControllerManager* apManager);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E0AB0 XB1.2.1 0x822160F0 PC1.2 0x004E0AB0 PC1.1 0x004D5560 PC1.0 0x004D5730 XB1.0 ?.
    void LoadHavokDataPreVersion81(UInt16 aiSaveSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E2160 XB1.2.1 0x822220A0 PC1.2 0x004E2160 PC1.1 0x004D94B0 PC1.0 0x004D9660 XB1.0 ?.
    static void TransChangeCallback(bhkNiCollisionObject* apCollision, UInt32 aiChanged);
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void DebugDisplayCallback(NiAVObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DA8F0 XB1.2.1 0x82215250 PC1.2 0x004DA8F0 PC1.1 0x004D0390 PC1.0 0x004D0590 XB1.0 ?.
    static void LoadControllerManager(NiControllerManager* apManager, NiAVObject* apObj3D, float afTime);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE320 XB1.2.1 0x82222C88 PC1.2 0x004DE320 PC1.1 0x004D30C0 PC1.0 0x004D3290 XB1.0 ?.
    static bool HasFlames(NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D8440 XB1.2.1 0x8221F888 PC1.2 0x004D8430 PC1.1 0x004CE680 PC1.0 0x004CE830 XB1.0 ?.
    static bool GetDistant3DDataFromFile(TESFile* apFile, DISTANT_3D_REF_DATA* apData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DD4B0 XB1.2.1 0x8221F300 PC1.2 0x004DD4B0 PC1.1 0x004D25E0 PC1.0 0x004D27E0 XB1.0 ?.
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC000 XB1.2.1 0x82219D50 PC1.2 0x004DC000 PC1.1 0x004D1870 PC1.0 0x004D1A70 XB1.0 ?.
    static void SetDroppedItemData(TESObjectREFR* apDropper, TESObjectREFR* apDroppedItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004DE010 XB1.2.1 0x82221980 PC1.2 0x004DE010 PC1.1 0x004D2F00 PC1.0 0x004D30D0 XB1.0 ?.
    static void FilteredAddObject(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DC4B0 XB1.2.1 0x8221B140 PC1.2 0x004DC4B0 PC1.1 0x004D1BB0 PC1.0 0x004D1DB0 XB1.0 ?.
    static NiPoint3 GetBoundMax(NiAVObject* apObj);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004DB260 XB1.2.1 0x822168A8 PC1.2 0x004DB260 PC1.1 0x004D5840 PC1.0 0x004D5A10 XB1.0 ?.
    static TESObjectREFR* CreateReference(UInt8 aeType, bool abadd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsReferenceFormType(ENUM_FORM_ID aeFormType) { return aeFormType >= REFR_ID && aeFormType <= ACRE_ID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    OBJ_REFR* GetData() { return &data; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRawScale() { return fRefScale; }
};

// Removes a node from g_kClonedNodes.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004D9800 XB1.2.1 0x821E5048 PC1.2 0x004D9800 PC1.1 0x004AA660 PC1.0 0x004AA850 XB1.0 ?.
void RemoveClonedNode(NiNode* node);
// Detaches the Scb node under the FadeNodes of a scene graph.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480770 XB1.2.1 0x821AB848 PC1.2 0x00480590 PC1.1 0x00479380 PC1.0 0x004794B0 XB1.0 ?.
bool RemoveScabard(NiNode* apNode);
// Whether a model needs its own unshared clone.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480820 XB1.2.1 0x821AB950 PC1.2 0x00480640 PC1.1 0x00479430 PC1.0 0x00479560 XB1.0 ?.
bool HasMorpherController(NiAVObject* apObj);
// Whether a scene graph holds a particle system. Name src: OR PDB
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004808A0 XB1.2.1 0x821ABA08 PC1.2 0x004806C0 PC1.1 0x004794A0 PC1.0 0x004795D0 XB1.0 ?.
bool HasParticleSystem(NiAVObject* apObject);

class IOManager;
extern IOManager* pIOManager;

// Frame time in seconds.
#include "TESShared/BSTimer.h"
class Model;
extern TESForm* pAzuraStone;
extern TESForm* pBlackSoulGem;
extern Model* pFlameNodeModel[21];
extern TESObject* pHolyMarker;
extern TESObject* pHorseMarker;
extern TESObject* pMapMarker;
extern TESObject* pNorthMarker;
extern TESForm* pRepairHammer;
extern TESObject* pTempleMarker;
extern TESForm* pVarlaStone;
extern TESForm* pWelkyndStone;
extern TESObject* pXMarker;
extern TESObject* pXMarkerHeading;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESObjectREFR* TESObjectREFR::GetMerchantContainer()
{
    return m_Extra.GetMerchantContainer();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline REFR_LOCK* TESObjectREFR::GetMyLock()
{
    return m_Extra.GetLock();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectREFR::SetEnableStateInverse(bool abInverse)
{
    m_Extra.SetEnableStateInverse(abInverse);
}

#endif
