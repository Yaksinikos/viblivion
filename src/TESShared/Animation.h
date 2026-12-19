// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Animation.h).
#ifndef TESSHARED_ANIMATION_H
#define TESSHARED_ANIMATION_H

#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Types.h"
#include "TESShared/AnimationDef.h"
#include "TESShared/TESAnimGroupDef.h"

class BSAnimGroupSequence;

// Type location src: OR PDB.
// CLASS AnimSequenceBase. Name src: EXE
class AnimSequenceBase
{
public:
    // FUNCTION PC1.2.1 0x00470B70 XB1.2.1 ? PC1.2 0x00470A60 PC1.1 0x00469C10 PC1.0 0x00469CF0 XB1.0 ?.
    virtual ~AnimSequenceBase() {}
    virtual void SetSequence(BSAnimGroupSequence* apSeq) = 0;         // 01
    virtual bool RemoveSequence(BSAnimGroupSequence* apSeq) = 0; // 02
    virtual bool IsSingleSeq() = 0;                    // 03
    virtual BSAnimGroupSequence* GetSequenceToPlay(char aucIndex) = 0; // 04
    virtual char GetSequenceIndex(BSAnimGroupSequence* apSeq) = 0; // 05
};

// Type location src: OR PDB.
// CLASS AnimSequenceMultiple. Name src: EXE
class AnimSequenceMultiple : public AnimSequenceBase
{
public:
    // FUNCTION PC1.2.1 0x00471840 XB1.2.1 0x82199B20 PC1.2 0x00471730 PC1.1 0x0046D7D0 PC1.0 0x0046D870 XB1.0 ?.
    virtual ~AnimSequenceMultiple();
    // Takes over the sequence of a single and deletes it.
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00473D90 XB1.2.1 0x82199980 PC1.2 0x00473C80 PC1.1 0x0046D6F0 PC1.0 0x0046D7C0 XB1.0 ?.
    AnimSequenceMultiple(class AnimSequenceSingle* apSingle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00471930 XB1.2.1 0x82199C30 PC1.2 0x00471820 PC1.1 0x0046CB00 PC1.0 0x0046CBD0 XB1.0 ?.
    virtual void SetSequence(BSAnimGroupSequence* apSeq);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00473E50 XB1.2.1 0x82199CD8 PC1.2 0x00473D60 PC1.1 0x0046D8C0 PC1.0 0x0046D960 XB1.0 ?.
    virtual bool RemoveSequence(BSAnimGroupSequence* apSeq);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool IsSingleSeq() { return false; }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470BF0 XB1.2.1 0x82199DE0 PC1.2 0x00470AE0 PC1.1 0x0046A5E0 PC1.0 0x0046A670 XB1.0 ?.
    virtual BSAnimGroupSequence* GetSequenceToPlay(char aiSequenceIndex);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470CB0 XB1.2.1 0x82199E70 PC1.2 0x00470BA0 PC1.1 0x0046A6A0 PC1.0 0x0046A730 XB1.0 ?.
    virtual char GetSequenceIndex(BSAnimGroupSequence* apSeq);
    // Finds the sequence whose file name matches the name of another sequence.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00470C40 XB1.2.1 ? PC1.2 0x00470B30 PC1.1 0x0046A630 PC1.0 0x0046A6C0 XB1.0 ?.
    BSAnimGroupSequence* GetCorrespondingSequence(BSAnimGroupSequence* apSeq);

private:
    NiTList<BSAnimGroupSequence const * >* pSeqList; // 04. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS AnimSequenceSingle. Name src: EXE
class AnimSequenceSingle : public AnimSequenceBase
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AnimSequenceSingle() { pSeq = 0; }
    // FUNCTION PC1.2.1 0x00471760 XB1.2.1 ? PC1.2 0x00471670 PC1.1 0x0046D640 PC1.0 0x0046D710 XB1.0 ?.
    virtual ~AnimSequenceSingle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470BA0 XB1.2.1 0x821998A0 PC1.2 0x00470A90 PC1.1 0x00469C60 PC1.0 0x00469D40 XB1.0 ?.
    virtual void SetSequence(BSAnimGroupSequence* apSeq);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004706B0 XB1.2.1 0x82199928 PC1.2 0x004705A0 PC1.1 0x00469CB0 PC1.0 0x00469D90 XB1.0 ?.
    virtual bool RemoveSequence(BSAnimGroupSequence* apSeq);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool IsSingleSeq() { return true; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00471710 XB1.2.1 ? PC1.2 0x00471620 PC1.1 0x0046A590 PC1.0 0x0046A620 XB1.0 ?.
    virtual BSAnimGroupSequence* GetSequenceToPlay(char aiSequenceIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00471720 XB1.2.1 ? PC1.2 0x00471630 PC1.1 0x0046A5A0 PC1.0 0x0046A630 XB1.0 ?.
    virtual char GetSequenceIndex(BSAnimGroupSequence* apSeq);

private:
    BSAnimGroupSequence* pSeq; // 04 reference counted by hand. Name src: OR PDB
};

// The sequence map releases the old value and stores through SetValue when the key already exists (Animation.cpp).
template <>
// Name & locals src: OR PDB. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00470820 XB1.2.1 0x821A2000 PC1.2 0x00470710 PC1.1 0x00469FF0 PC1.0 0x0046A080 XB1.0 ?.
void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*>::SetAt(unsigned short key, AnimSequenceBase* value);

#ifndef GAME_ACTORANIMDATA_H
#define GAME_ACTORANIMDATA_H

#include "Types.h"
#include "TESShared/BSSimpleList.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Oblivion/AI/Actor.h"
#include "TESShared/TESAnimGroup.h"

class TESObjectREFR;

class NiNode;
class NiAVObject;
class Actor;
class TESIdleForm;
class Model;
class BSAnimGroupSequence;
class TESAnimGroup;

// Static information of an animation group.
// Type location src: inferred.
// CLASS ANIM_GROUP_INFO. Name src: OR PDB
struct ANIM_GROUP_INFO
{
    char* pName;                      // 00. Name src: OR PDB
    bool bMultipleSequences;                // 04. Name src: OR PDB
    ANIM_GROUP_SECTION eSectionLayer;       // 08. Name src: OR PDB
    ANIM_GROUP_ACTION_TYPE eAction;         // 0C. Name src: OR PDB
    ANIM_GROUP_ACTION eActions[5];          // 10. Name src: OR PDB
};

// GLOBAL PC1.2.1 0x00B102E0 XB1.2.1 ? PC1.2 0x00B102E0 PC1.1 0x00AD12B0 PC1.0 0x00ABBCB0 XB1.0 ?. Name src: OR PDB
extern ANIM_GROUP_INFO animGroupInfo[43];

// Whether an animation group plays in one of the attack slots (types 4 to 7).

// Drops the interpolators of every controller in a scene graph.

class KFModel;
class Animation;
class TESObjectANIO;

// An idle animation of an actor.
// Type location src: OR PDB.
// CLASS AnimIdle. Name src: OR PDB
class AnimIdle
{
    friend class Animation;
    friend class QueuedAnimIdle;
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00471130 XB1.2.1 0x8219FD48 PC1.2 0x00471020 PC1.1 0x0046BA80 PC1.0 0x0046BB10 XB1.0 ?.
    static UInt16 GetAnimIdleSaveSize(Actor* apUnused, AnimIdle* apIdle);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum PLAY_TYPE_ENUM
    {
        PLAY_TYPE_REPLACE = 0,
        PLAY_TYPE_QUEUE = 1,
        PLAY_TYPE_AUTO = 2,
        PLAY_TYPE_AUTO_EXCLUSIVE = 3,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ANIM_IDLE_ENUM
    {
        ANIM_IDLE_QUEUED = 0,
        ANIM_IDLE_LOADED = 1,
        ANIM_IDLE_PLAYING = 2,
        ANIM_IDLE_DONE_PLAYING = 3,
    };
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00474C50 XB1.2.1 0x8219EC68 PC1.2 0x00474B60 PC1.1 0x0046E160 PC1.0 0x0046E200 XB1.0 ?.
    AnimIdle(TESIdleForm* apIdleForm, ANIM_GROUP_SECTION aeSection, AnimIdle::PLAY_TYPE_ENUM aeType, Actor* apActor, bool abForceLoad);

private:
    AnimIdle::ANIM_IDLE_ENUM eFlags;                  // 00. Name src: OR PDB
    AnimIdle::PLAY_TYPE_ENUM eType;                   // 04. Name src: OR PDB
    KFModel* pKFModel;              // 08. Name src: OR PDB
    ANIM_GROUP_SECTION eSection;                // 0C. Name src: OR PDB
    NiPointer<BSAnimGroupSequence> pSeq; // 10. Name src: OR PDB
    TESObjectANIO* pAnimObj[2];     // 14. Name src: OR PDB
    NiPointer<NiAVObject> spAddOnObj[2]; // 1C. Name src: OR PDB
    TESIdleForm* pIdleForm;         // 24. Name src: OR PDB
    Actor* pActor;                  // 28. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00477C40 XB1.2.1 0x8219F4D0 PC1.2 0x00477B50 PC1.1 0x0046F520 PC1.0 0x0046F5C0 XB1.0 ?.
    void Loaded(KFModel* apKFModel);
    // FUNCTION PC1.2.1 0x004729F0 XB1.2.1 0x8219F100 PC1.2 0x004728E0 PC1.1 0x0046B760 PC1.0 0x0046B7F0 XB1.0 ?.
    ~AnimIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00474E90 XB1.2.1 0x8219FAB8 PC1.2 0x00474DA0 PC1.1 0x0046E390 PC1.0 0x0046E430 XB1.0 ?.
    void LoadGame(float afTime, Animation* apAnimation);
    // Writes the idle state and its sequence to the save game (the counterpart of LoadGame).
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00472C40 XB1.2.1 0x8219F9B0 PC1.2 0x00472B30 PC1.1 0x0046B9B0 PC1.0 0x0046BA40 XB1.0 ?.
    void SaveGame(float afTimeOffset, Animation* apAnim);
    // Starts playing the sequence.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00472C00 XB1.2.1 0x8219F8E0 PC1.2 0x00472AF0 PC1.1 0x0046B940 PC1.0 0x0046B9D0 XB1.0 ?.
    bool PlayAnim(BSAnimGroupSequence* apSeq);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00475020 XB1.2.1 0x8219FFD0 PC1.2 0x00474F30 PC1.1 0x0046E510 PC1.0 0x0046E5B0 XB1.0 ?.
    static AnimIdle* LoadAnimIdle(Actor* apActor, Animation* apAnimation, float afTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESIdleForm* GetIdleForm() { return pIdleForm; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ANIM_GROUP_SECTION GetSection() { return eSection; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AnimIdle::PLAY_TYPE_ENUM GetType() { return eType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetActor() { return pActor; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActor(Actor* aValue) { pActor = aValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    KFModel* GetKFModel() { return pKFModel; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSAnimGroupSequence* GetSequence() { return pSeq; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AnimIdle::ANIM_IDLE_ENUM GetFlag() { return eFlags; }
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00472D10 XB1.2.1 0x8219FE38 PC1.2 0x00472C00 PC1.1 0x0046BB40 PC1.0 0x0046BBD0 XB1.0 ?.
    static void SaveAnimIdle(Actor* apActor, AnimIdle* apAnimIdle, Animation* apAnimation, float afTime);
};

// Animation state of an actor. Only the members used so far are declared.
// CLASS Animation. Name src: OR PDB
class KFModel;
template <class T> class BSSimpleList;

class AnimSequenceBase;
template <class Key, class Value> class NiTPointerMap;

// Type location src: OR PDB.
class Animation
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Actor;
    friend class TESObjectREFR;
    friend class AnimIdle;
    friend class BipedAnim;
    friend class MiddleHighProcess;
    friend class NiTreeCtrl;
    friend class RaceSexMenu;
    friend class TES;
protected:
    // GLOBAL PC1.2.1 0x00B33C28 XB1.2.1 ? PC1.2 0x00B33C28 PC1.1 0x00AEE5D4 PC1.0 0x00AD7B8C XB1.0 ?. Name src: OR PDB
    static UInt32 iAnimationsCloned;
public:
    // Next active anim group sequence after a given one (or the first one when null).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00472690 XB1.2.1 ? PC1.2 0x00472580 PC1.1 0x0046B350 PC1.0 0x0046B3E0 XB1.0 ?.
    BSAnimGroupSequence* GetNextActiveSequence(BSAnimGroupSequence* apSeq);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00474BD0 XB1.2.1 ? PC1.2 0x00474AE0 PC1.1 0x0046D390 PC1.0 0x0046D460 XB1.0 ?.
    BSAnimGroupSequence* GetFirstActiveSequence();
    // Finds the first text key of a current sequence that starts with a string; returns its index (or -1) and time.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00472720 XB1.2.1 0x8219E7A0 PC1.2 0x00472610 PC1.1 0x0046B3E0 PC1.0 0x0046B470 XB1.0 ?.
    SInt32 FindNoteKey(ANIM_GROUP_SECTION aeSection, char* apSearchKey, float* apKeyTime);
    // Finds the first text key of a current sequence that starts with a string and lies after the last scaled time; returns the next character of the key text.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004727E0 XB1.2.1 0x8219E850 PC1.2 0x004726D0 PC1.1 0x0046B490 PC1.0 0x0046B520 XB1.0 ?.
    char FindNextNoteKey(ANIM_GROUP_SECTION aeSection, char* apSearchKey, float* apKeyTime);
    // Sets the byte at 0x90.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004706D0 XB1.2.1 ? PC1.2 0x004705C0 PC1.1 0x00469CF0 PC1.0 0x00469DD0 XB1.0 ?.
    void SkipUpdate(ANIM_GROUP_SECTION aeSection);
    // Action of a sequence type; types 5 and 6 share the slots of 0 and 3.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470750 XB1.2.1 ? PC1.2 0x00470640 PC1.1 0x00469E00 PC1.0 0x00469EE0 XB1.0 ?.
    ANIM_GROUP_ACTION GetGroupAction(ANIM_GROUP_SECTION aeSection);
    // Sets the group speed from the group's action data. Name src: OR PDB.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00472030 XB1.2.1 0x8219D408 PC1.2 0x00471F20 PC1.1 0x0046AB50 PC1.0 0x0046ABE0 XB1.0 ?.
    void InitGroupSpeed(TESAnimGroup* apAnimGroup);
    // Picks up an initial next group, then sets the group speed.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00472640 XB1.2.1 ? PC1.2 0x00472530 PC1.1 0x0046B0E0 PC1.0 0x0046B170 XB1.0 ?.
    void AddGroup(TESAnimGroup* apGroup);
    // Number of nodes of the B4 list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004712B0 XB1.2.1 ? PC1.2 0x004711A0 PC1.1 0x0046CA50 PC1.0 0x0046CAF0 XB1.0 ?.
    UInt32 GetAnimsLoadingCount();
    // Whether the B4 list holds anything.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00471730 XB1.2.1 ? PC1.2 0x00471640 PC1.1 0x0046A5B0 PC1.0 0x0046A640 XB1.0 ?.
    bool GetAnimsLoading();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ANIMSTATES
    {
        AS_CLEAR = 0,
        AS_MOVED = 0,
        AS_UPDATED = 1,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00471B80 XB1.2.1 0x8219BCF0 PC1.2 0x00471A70 PC1.1 0x0046A6D0 PC1.0 0x0046A760 XB1.0 ?.
    static bool FindSkinnedNode(NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00476410 XB1.2.1 0x8219A890 PC1.2 0x00476320 PC1.1 0x0046F820 PC1.0 0x0046F8E0 XB1.0 ?.
    void LoadPowerAttacks(TESObjectREFR* apRef, bool abSkipUpdate);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00471990 XB1.2.1 0x8219B4A0 PC1.2 0x00471880 PC1.1 0x0046CB60 PC1.0 0x0046CC30 XB1.0 ?.
    void FreePowerAttacks();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00470F40 XB1.2.1 ? PC1.2 0x00470E30 PC1.1 0x00469D00 PC1.0 0x00469DE0 XB1.0 ?.
    bool ShouldBeMoving();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470780 XB1.2.1 0x821A1CE8 PC1.2 0x00470670 PC1.1 0x00469ED0 PC1.0 0x00469FB0 XB1.0 ?.
    static void LoadAnimation(TESObjectREFR* apRef, Animation* apAnimation);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00473BF0 XB1.2.1 0x821A1BB0 PC1.2 0x00473AE0 PC1.1 0x0046C9A0 PC1.0 0x0046CA40 XB1.0 ?.
    static UInt16 GetAnimationSaveSize(TESObjectREFR* apRef, Animation* apAnimation);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00473C40 XB1.2.1 0x821A1C20 PC1.2 0x00473B30 PC1.1 0x0046C9E0 PC1.0 0x0046CA80 XB1.0 ?.
    static void SaveAnimation(TESObjectREFR* apRef, Animation* apAnimation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004728C0 XB1.2.1 0x8219EA70 PC1.2 0x004727B0 PC1.1 0x0046B640 PC1.0 0x0046B6D0 XB1.0 ?.
    void ZeroGlobalTransform();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00473AA0 XB1.2.1 0x821A1AE8 PC1.2 0x00473990 PC1.1 0x0046C810 PC1.0 0x0046C8B0 XB1.0 ?.
    void Revert(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00473420 XB1.2.1 0x821A0CF8 PC1.2 0x00473310 PC1.1 0x0046C1C0 PC1.0 0x0046C260 XB1.0 ?.
    UInt16 GetSaveSize(TESObjectREFR* apRef);
    // Saves the animation state.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00473600 XB1.2.1 0x821A0F78 PC1.2 0x004734F0 PC1.1 0x0046C370 PC1.0 0x0046C410 XB1.0 ?.
    void SaveGame(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00471210 XB1.2.1 ? PC1.2 0x00471100 PC1.1 0x00469EB0 PC1.0 0x00469F90 XB1.0 ?.
    bool SpecialIdlePlaying();
    // FUNCTION PC1.2.1 0x00475B60 XB1.2.1 0x8219A0A8 PC1.2 0x00475A70 PC1.1 0x0046DAD0 PC1.0 0x0046DB70 XB1.0 ?.
    ~Animation();
    // FUNCTION PC1.2.1 0x00473EB0 XB1.2.1 0x82199EB0 PC1.2 0x00473DC0 PC1.1 0x0046D920 PC1.0 0x0046D9C0 XB1.0 ?.
    Animation();
    // Sets up the animations of a model for an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00475D80 XB1.2.1 0x8219A360 PC1.2 0x00475C90 PC1.1 0x0046EFC0 PC1.0 0x0046F060 XB1.0 ?.
    bool Init(BSSimpleList<const char*>* apFileList, NiNode* apRoot, TESObjectREFR* apRef);

    // Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470720 XB1.2.1 ? PC1.2 0x00470610 PC1.1 0x00469DD0 PC1.0 0x00469EB0 XB1.0 ?.
    UInt16 GetGroup(ANIM_GROUP_SECTION index);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004706E0 XB1.2.1 ? PC1.2 0x004705D0 PC1.1 0x00469D90 PC1.0 0x00469E70 XB1.0 ?.
    BSAnimGroupSequence* GetCurrentSequence(ANIM_GROUP_SECTION sequenceType);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSAnimGroupSequence* GetSequence(ANIM_GROUP_INFO& info) { return GetCurrentSequence(info.eSectionLayer); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470D00 XB1.2.1 ? PC1.2 0x00470BF0 PC1.1 0x0046B130 PC1.0 0x0046B1C0 XB1.0 ?.
    bool GroupLoaded(UInt16 asTestGroup);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00471C00 XB1.2.1 0x8219CE70 PC1.2 0x00471AF0 PC1.1 0x0046A750 PC1.0 0x0046A7E0 XB1.0 ?.
    void UpdateMovementNoWorldUpdate(TESObjectREFR* apRef);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00471F20 XB1.2.1 0x8219D318 PC1.2 0x00471E10 PC1.1 0x0046AA50 PC1.0 0x0046AAE0 XB1.0 ?.
    void UpdateSceneGraphNoController();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004723A0 XB1.2.1 0x8219D840 PC1.2 0x00472290 PC1.1 0x0046AE60 PC1.0 0x0046AEF0 XB1.0 ?.
    bool GetDelta(NiPoint3* delta, TESObjectREFR* apRef, bool applyRot, bool zeroZ);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004712D0 XB1.2.1 ? PC1.2 0x004711C0 PC1.1 0x00469F80 PC1.0 0x0046A060 XB1.0 ?.
    void RemoveObject(NiAVObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470FC0 XB1.2.1 0x8219E938 PC1.2 0x00470EB0 PC1.1 0x0046B570 PC1.0 0x0046B600 XB1.0 ?.
    void ClearGroup(ANIM_GROUP_SECTION aeSection, float afEaseOutTime);
    // Clears a sequence type with its group's blend out time.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004733A0 XB1.2.1 0x821A0C48 PC1.2 0x00473290 PC1.1 0x0046C140 PC1.0 0x0046C1E0 XB1.0 ?.
    void BlendOut(ANIM_GROUP_SECTION aeSection);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00474AB0 XB1.2.1 0x8219E2A8 PC1.2 0x004749C0 PC1.1 0x0046D290 PC1.0 0x0046D360 XB1.0 ?.
    void ForceSection(ANIM_GROUP_SECTION aeSection, UInt16 asNewGroup, ANIM_GROUP_ACTION aeNewAction, float afNewTime, char aiSequenceIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00474510 XB1.2.1 INLINEE PC1.2 0x00474420 PC1.1 0x0046CD30 PC1.0 0x0046CE00 XB1.0 ?.
    void UpdateMovement(TESObjectREFR* apRef);
    // Restores the saved animation state from the save buffer.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00475590 XB1.2.1 0x821A1438 PC1.2 0x004754A0 PC1.1 0x0046E9F0 PC1.0 0x0046EA90 XB1.0 ?.
    void LoadGame(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00474BE0 XB1.2.1 0x8219E6B8 PC1.2 0x00474AF0 PC1.1 0x0046D3A0 PC1.0 0x0046D470 XB1.0 ?.
    BSAnimGroupSequence* SyncSequences(BSAnimGroupSequence* apSeq, UInt16 asGroup);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00473200 XB1.2.1 0x821A0AF8 PC1.2 0x004730F0 PC1.1 0x0046BFD0 PC1.0 0x0046C060 XB1.0 ?.
    void ReloadTargets(bool abReload);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00477B60 XB1.2.1 0x8219DB40 PC1.2 0x00477A70 PC1.1 0x0046F460 PC1.0 0x0046F500 XB1.0 ?.
    void PlayGroup(UInt16 asNewGroup, ACTION_FLAGS aeFlags, SInt32 loops);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00472330 XB1.2.1 0x8219D760 PC1.2 0x00472220 PC1.1 0x0046AE00 PC1.0 0x0046AE90 XB1.0 ?.
    SInt16 GetGroupSpeed(UInt16 asAnimGroup);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00476D10 XB1.2.1 0x8219BDD0 PC1.2 0x00476C20 PC1.1 0x004700D0 PC1.0 0x00470190 XB1.0 ?.
    void Update(TESObjectREFR* ownerObject, float fSecondsPassed, float forceTime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00475440 XB1.2.1 0x821A0780 PC1.2 0x00475350 PC1.1 0x0046D410 PC1.0 0x0046D4E0 XB1.0 ?.
    void SpecialIdleFree(bool abFreeQueued, bool abForceDelete);
    // Plays an idle.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004762B0 XB1.2.1 ? PC1.2 0x004761C0 PC1.1 0x0046F720 PC1.0 0x0046F7E0 XB1.0 ?.
    void SpecialIdleReplace(TESIdleForm* apIdleForm, Actor* apActor, ANIM_GROUP_SECTION aeSection);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00472EA0 XB1.2.1 0x821A0588 PC1.2 0x00472D90 PC1.1 0x0046BCD0 PC1.0 0x0046BD60 XB1.0 ?.
    bool SpecialIdleDonePlaying();
    // Loads the sequences of a model.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00474070 XB1.2.1 0x8219B678 PC1.2 0x00473F80 PC1.1 0x0046DC80 PC1.0 0x0046DD20 XB1.0 ?.
    bool AddAnimation(KFModel* apKFModel, bool abDelaySequenceClone);
    // Loads the queued KF files, keeping the power attacks, and frees the list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004761C0 XB1.2.1 0x8219B390 PC1.2 0x004760D0 PC1.1 0x0046F3D0 PC1.0 0x0046F470 XB1.0 ?.
    void AddPowerAttacks(BSSimpleList<const char*>* apFiles);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004753F0 XB1.2.1 0x821A0378 PC1.2 0x00475300 PC1.1 0x0046E900 PC1.0 0x0046E9A0 XB1.0 ?.
    bool SpecialIdleReplace();
    // Picks the animation group that is available for a requested group, falling back to simpler weapon and
    // stance variants.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00476080 XB1.2.1 0x8219A748 PC1.2 0x00475F90 PC1.1 0x0046F2B0 PC1.0 0x0046F350 XB1.0 ?.
    void AddSpecialAnimations(BSSimpleList<const char*>* apFileList, const char* apPath);
protected:
    // Prepares a sequence of a group to play.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00474530 XB1.2.1 0x8219DCE8 PC1.2 0x00474440 PC1.1 0x0046CD50 PC1.0 0x0046CE20 XB1.0 ?.
    BSAnimGroupSequence* StartGroup(BSAnimGroupSequence* apSeq, UInt16 ausGroup, ANIM_GROUP_SECTION aeSection);
public:
    // Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004711F0 XB1.2.1 ? PC1.2 0x004710E0 PC1.1 0x00469E90 PC1.0 0x00469F70 XB1.0 ?.
    bool SpecialIdleLoaded();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00477E50 XB1.2.1 0x821A0410 PC1.2 0x00477D60 PC1.1 0x0046F7E0 PC1.0 0x0046F8A0 XB1.0 ?.
    bool SpecialIdlePlay(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00476380 XB1.2.1 0x821A0480 PC1.2 0x00476290 PC1.1 0x0046E960 PC1.0 0x0046EA00 XB1.0 ?.
    bool SpecialIdlePlay();
protected:
    // Gets the sequence of a group for a section.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00476260 XB1.2.1 0x8219DC68 PC1.2 0x00476170 PC1.1 0x0046E110 PC1.0 0x0046E1B0 XB1.0 ?.
    BSAnimGroupSequence* StartGroup(UInt16 asNewGroup, ANIM_GROUP_SECTION aeSection);
public:
    // Animation group of the sequence to play for an anim group index, or null.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004729B0 XB1.2.1 0x8219EB78 PC1.2 0x004728A0 PC1.1 0x0046B730 PC1.0 0x0046B7C0 XB1.0 ?.
    TESAnimGroup* GetTESAnimGroup(UInt16 asGroup);
    // Updates the animation of the root node, returning the accumulated movement.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00471230 XB1.2.1 0x821A1DC8 PC1.2 0x00471120 PC1.1 0x00469F00 PC1.0 0x00469FE0 XB1.0 ?.
    void UpdateBipOnly(float afTime, NiPoint3* apTranslate, bool abControllers);
    // Plays an idle in a section.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00475300 XB1.2.1 0x821A01D8 PC1.2 0x00475210 PC1.1 0x0046E800 PC1.0 0x0046E8A0 XB1.0 ?.
    void Animation::SpecialIdleQueue(TESIdleForm* apIdle, ANIM_GROUP_SECTION aiSection);
protected:
    // Frees or queues an idle state.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00472ED0 XB1.2.1 0x821A05D0 PC1.2 0x00472DC0 PC1.1 0x0046BD00 PC1.0 0x0046BD90 XB1.0 ?.
    void AnimIdleFree(class AnimIdle*& apAnimIdle);
public:
    // Plays an idle.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00477DB0 XB1.2.1 0x821A02E0 PC1.2 0x00477CC0 PC1.1 0x0046F690 PC1.0 0x0046F750 XB1.0 ?.
    void SpecialIdleAuto(TESIdleForm* apIdle, Actor* apActor, ANIM_GROUP_SECTION aiSection, AnimIdle::PLAY_TYPE_ENUM aeType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004730B0 XB1.2.1 0x821A0940 PC1.2 0x00472FA0 PC1.1 0x0046BE90 PC1.0 0x0046BF20 XB1.0 ?.
    void ClearBlendInterps();
    // Lowest blend value on the parent chain up to the accumulation root.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004710B0 XB1.2.1 0x8219EBE0 PC1.2 0x00470FA0 PC1.1 0x00469E30 PC1.0 0x00469F10 XB1.0 ?.
    float GetSmallestHavokBlendValue(NiNode* apObject);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTPointerMap<unsigned short, AnimSequenceBase*>* GetAnimSequenceMap() { return pAnimSequenceMap; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerManager* GetControllerManager() { return spManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTime() { return time; }
    // Name src: OR PDB
    float GetTime(NiControllerSequence*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005D1AC0 PC1.0 0x005D1C50 XB1.0 ?.
    void ClearDelta() { movementDelta = NiPoint3::ZERO; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00469C40 PC1.0 0x00469D20 XB1.0 ?.
    void ClearAccumRootTranslate() { AccumRootTranslate = NiPoint3::ZERO; }
    // Name src: OR PDB

protected:
    UInt32 iState;               // 00 Name src: OR PDB. Name src: OR PDB
    NiNode* pAnimRoot;            // 04 Name src: OR PDB. Name src: OR PDB
    NiNode* pAccumRoot;           // 08 accumulation root. Name src: OR PDB
    NiPoint3 movementDelta;         // 0C Name src: OR PDB. Name src: OR PDB
    NiPoint3 AccumRootTranslate;    // 18 Name src: OR PDB. Name src: OR PDB
    NiAVObject* pSoundPriorityBone[5]; // 24 Name src: OR PDB. Name src: OR PDB
    float m_fLooking;                    // 38. Name src: OR PDB
    UInt16 group[5];                // 3C. Name src: OR PDB
public:
    UInt8 pad46[0x48 - 0x46];       // 46. Name src: inferred
protected:
    ANIM_GROUP_ACTION action[5];         // 48. Name src: OR PDB
    SInt32 loopCount[5];            // 5C. Name src: OR PDB
    UInt16 nextGroup[5];            // 70. Name src: OR PDB
public:
    UInt8 pad7A[0x7C - 0x7A];       // 7A. Name src: inferred
protected:
    SInt32 nextLoops[5];            // 7C Name src: OR PDB. Name src: OR PDB
    char cSkipUpdate;                    // 90. Name src: OR PDB
public:
    UInt8 pad91[3];                 // 91. Name src: inferred
protected:
    float time;                    // 94. Name src: OR PDB
    NiPointer<NiControllerManager> spManager; // 98. Name src: OR PDB
    NiTPointerMap<unsigned short, AnimSequenceBase*>* pAnimSequenceMap;         // 9C. Name src: OR PDB
    BSAnimGroupSequence* pCurrentSequence[5]; // A0. Name src: OR PDB
    BSSimpleList<KFModel*> kfModelList; // B4 Name src: OR PDB. Name src: OR PDB
    float m_fMoveSpeed;             // BC Name src: OR PDB. Name src: OR PDB
    float m_fAttackSpeed;           // C0 Name src: OR PDB. Name src: OR PDB
    char cSkipNextBlend;           // C4 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 padC5[0xC8 - 0xC5];       // C5. Name src: inferred
protected:
    class Actor* pReloadPowerAttacks; // C8 Name src: OR PDB. Name src: OR PDB
public:
    AnimIdle* pAnimIdle;            // CC Name src: OR PDB. Name src: OR PDB
    AnimIdle* pAnimIdleQueued;         // D0 Name src: OR PDB. Name src: OR PDB
    class AnimIdle* pAnimIdleFreeWhenInactive[2]; // D4 Name src: OR PDB. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470D20 XB1.2.1 0x8219E438 PC1.2 0x00470C10 PC1.1 0x0046B150 PC1.0 0x0046B1E0 XB1.0 ?.
    UInt16 PickBestAnimation(UInt16 asAnimGroup, bool abRecursive);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetAccumRoot() { return pAccumRoot; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTime(float aTime) { time = aTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAttackSpeed() { return m_fAttackSpeed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAttackSpeed(float aValue) { m_fAttackSpeed = aValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMoveSpeed() { return m_fMoveSpeed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMoveSpeed(float aValue) { m_fMoveSpeed = aValue; }
public:
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00473120 XB1.2.1 0x821A09F8 PC1.2 0x00473010 PC1.1 0x0046BF00 PC1.0 0x0046BF90 XB1.0 ?.
    static void ClearControllersInterpolators(NiNode* apObj);
#ifdef VIBLIVION
protected:
    double dTimeRemainder;
    float fPrevObservedTime;
    void RebaseAnimationTime(float afNewTime);
#endif
};
#ifdef VIBLIVION
static const float kBSAppTimeRebaseThreshold = 16384.0f;
float BSNormalizeRebasedAppTime(float afTime);
void BSShiftSceneSubtreeAppTime(NiAVObject* apObj, float afOldTime, float afNewTime, NiControllerManager* apExtraMgr = 0);
#endif

// A loaded animation file.
// Type location src: inferred.
// CLASS KFModel. Name src: OR PDB
class KFModel
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00439140 XB1.2.1 ? PC1.2 0x00438FC0 PC1.1 0x00434A20 PC1.0 0x00434AB0 XB1.0 ?.
    KFModel(const char* apFilename, class BSStream* apStream);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Loads the file itself through the background loader.
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434820 PC1.0 0x004348B0 XB1.0 ?.
    KFModel(const char* apFilename);
#endif
    // Registers the loaded sequence.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00436DA0 XB1.2.1 0x8214D230 PC1.2 0x00436B30 PC1.1 0x00433710 PC1.0 0x004337C0 XB1.0 ?.
    void InitSequence(const char* apFilename);
    // FUNCTION PC1.2.1 0x00436CB0 XB1.2.1 0x82152400 PC1.2 0x00436A40 PC1.1 0x00433630 PC1.0 0x004336E0 XB1.0 ?.
    ~KFModel();
private:
    char* pfilename;          // 00. Name src: OR PDB
    NiPointer<NiControllerSequence> spSequence; // 04. Name src: OR PDB
    NiPointer<TESAnimGroup> spAnimGroup; // 08. Name src: OR PDB
    LONG iRefCount;                 // 0C. Name src: OR PDB

public:
    // The model map frees unreferenced models; releasing never deletes.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRefCount() { InterlockedIncrement(&iRefCount); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecRefCount() { InterlockedDecrement(&iRefCount); }
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetRefCount() { return iRefCount; }
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESAnimGroup* GetAnimGroup() { return spAnimGroup; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerSequence* GetSequence() { return spSequence; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetFileName() { return pfilename; }
};

#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00471730 XB1.2.1 ? PC1.2 0x00471640 PC1.1 0x0046A5B0 PC1.0 0x0046A640 XB1.0 ?.
inline bool Animation::GetAnimsLoading()
{
    return !kfModelList.IsEmpty();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00470CE0 XB1.2.1 ? PC1.2 0x00470BD0 PC1.1 0x00469CD0 PC1.0 0x00469DB0 XB1.0 ?.
float GetDuration(BSAnimGroupSequence* apSequence);

#endif
