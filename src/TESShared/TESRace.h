// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESRace.h).
#ifndef TESSHARED_TESRACE_H
#define TESSHARED_TESRACE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "TESShared/BSSimpleList.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESTexture.h"
#include "Oblivion/AI/Actor.h"

// Enum src: OR PDB
// Type location src: inferred.
enum RACE_HEAD_PART
{
    RHP_HEAD = 0,
    RHP_EAR_MALE = 1,
    RHP_EAR_FEMALE = 2,
    RHP_MOUTH = 3,
    RHP_TEETH_LOWER = 4,
    RHP_TEETH_UPPER = 5,
    RHP_TONGUE = 6,
    RHP_EYE_LEFT = 7,
    RHP_EYE_RIGHT = 8,
    RACE_HEAD_PART_COUNT = 9,
};

// Enum src: OR PDB
// Type location src: inferred.
enum RACE_BODY_PART
{
    RBP_UPPER_BODY = 0,
    RBP_LOWER_BODY = 1,
    RBP_HAND = 2,
    RBP_FOOT = 3,
    RBP_TAIL = 4,
    RACE_BODY_PART_COUNT = 5,
};

class TESHair;
class TESEyes;
class TESNPC;
struct FaceGenNpcData;
class TESFile;
struct FaceGenUndo;

// Set once the default race models are set up.

// Skill bonus of a race.
// Type location src: inferred.
// CLASS SKILL_BONUS. Name src: OR PDB
struct SKILL_BONUS
{
    char eSkill;                   // 00 -1 when unused. Name src: OR PDB
    char cBonus;                   // 01. Name src: OR PDB
};

// DATA subrecord of a race.
// Type location src: FNV PDB.
// CLASS RACE_DATA. Name src: OR PDB
struct RACE_DATA
{
    SKILL_BONUS eSkillBonus[7];     // 00. Name src: OR PDB
    float fHeight[2];               // 10. Name src: OR PDB
    float fWeight[2];               // 18. Name src: OR PDB
    SInt32 iFlags;                  // 20. Name src: OR PDB
};

// Race (RACE).
// Type location src: OR PDB.
class TESRace : public TESForm,
      public TESFullName,
      public TESDescription,
      public TESSpellList,
      public TESReactionForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend void UpdatePlayerFaceAge();
    friend class RaceSexMenu;
    friend class TESNPC;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClampFaceGeoValue2(float a) { fClampFaceGeoValue2 = a; }
    static const char* GetHairColorName(char aiIndex);
protected:
    // GLOBAL PC1.2.1 0x00B3630C XB1.2.1 ? PC1.2 0x00B3630C PC1.1 0x00AF4884 PC1.0 0x00ADBE2C XB1.0 ?. Name src: OR PDB
    static bool bStaticModelsFilled;
public:
    // Sets up the default race models.
    static void FillStaticModels();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static TESModel* GetLeftEyeModel() { return bStaticModelsFilled ? &LeftEyeModel : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static TESModel* GetRightEyeModel() { return bStaticModelsFilled ? &RightEyeModel : 0; }
    static TESModel* GetMaleUpperBodyTextureModel();
    static TESModel* GetFemaleUpperBodyTextureModel();
    static TESModel* GetBodyTextureModel();
protected:
    // GLOBAL PC1.2.1 0x00B364D0 XB1.2.1 ? PC1.2 0x00B364D0 PC1.1 0x00AF4A40 PC1.0 0x00ADBFE8 XB1.0 ?. Name src: OR PDB
    static TESModel BodyTextureModel;
    // GLOBAL PC1.2.1 0x00B364B8 XB1.2.1 ? PC1.2 0x00B364B8 PC1.1 0x00AF49D4 PC1.0 0x00ADBF7C XB1.0 ?. Name src: OR PDB
    static TESModel FemaleUpperBodyTextureModel;
    // GLOBAL PC1.2.1 0x00B364A0 XB1.2.1 ? PC1.2 0x00B364A0 PC1.1 0x00AF4A28 PC1.0 0x00ADBFD0 XB1.0 ?. Name src: OR PDB
    static TESModel MaleUpperBodyTextureModel;
    // GLOBAL PC1.2.1 0x00B36488 XB1.2.1 ? PC1.2 0x00B36488 PC1.1 0x00AF4A6C PC1.0 0x00ADC014 XB1.0 ?. Name src: OR PDB
    static TESModel RightEyeModel;
    // GLOBAL PC1.2.1 0x00B36470 XB1.2.1 ? PC1.2 0x00B36470 PC1.1 0x00AF4AA8 PC1.0 0x00ADC050 XB1.0 ?. Name src: OR PDB
    static TESModel LeftEyeModel;
    // GLOBAL PC1.2.1 0x00B36380 XB1.2.1 ? PC1.2 0x00B36380 PC1.1 0x00AF48D8 PC1.0 0x00ADBE80 XB1.0 ?. Name src: OR PDB
    static TESModel ppPartModels[2][5];
    // GLOBAL PC1.2.1 0x00B10D14 XB1.2.1 ? PC1.2 0x00B10D14 PC1.1 0x00AD1CD8 PC1.0 0x00ABC6D8 XB1.0 ?. Name src: OR PDB
    static const char* pppBodyTextureFileDefaults[2][5];
    // GLOBAL PC1.2.1 0x00B10CF0 XB1.2.1 ? PC1.2 0x00B10CF0 PC1.1 0x00AD1CB4 PC1.0 0x00ABC6B4 XB1.0 ?. Name src: OR PDB
    static const char* ppHeadTextureFileDefaults[9];
    // GLOBAL PC1.2.1 0x00B10CCC XB1.2.1 ? PC1.2 0x00B10CCC PC1.1 0x00AD1C90 PC1.0 0x00ABC690 XB1.0 ?. Name src: OR PDB
    static const char* ppHeadModelFileDefaults[9];
    // GLOBAL PC1.2.1 0x00B10CA8 XB1.2.1 ? PC1.2 0x00B10CA8 PC1.1 0x00AD1C6C PC1.0 0x00ABC66C XB1.0 ?. Name src: OR PDB
    static const char* ppHeadPartNames[9];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetHeadPartNodeName(RACE_HEAD_PART aePart) { return ppHeadPartNames[aePart]; }
protected:
    // GLOBAL PC1.2.1 0x00B36358 XB1.2.1 ? PC1.2 0x00B36358 PC1.1 0x00AF48C8 PC1.0 0x00ADBE70 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceRightEyeModel;
    // GLOBAL PC1.2.1 0x00B36360 XB1.2.1 ? PC1.2 0x00B36360 PC1.1 0x00AF4A90 PC1.0 0x00ADC038 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceMaleUpperBodyTextureModel;
    // GLOBAL PC1.2.1 0x00B36310 XB1.2.1 ? PC1.2 0x00B36310 PC1.1 0x00AF48D0 PC1.0 0x00ADBE78 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceMaleUpperBodyModel;
    // GLOBAL PC1.2.1 0x00B36318 XB1.2.1 ? PC1.2 0x00B36318 PC1.1 0x00AF4894 PC1.0 0x00ADBE3C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceMaleLowerBodyModel;
    // GLOBAL PC1.2.1 0x00B36320 XB1.2.1 ? PC1.2 0x00B36320 PC1.1 0x00AF4A00 PC1.0 0x00ADBFA8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceMaleHandModel;
    // GLOBAL PC1.2.1 0x00B36328 XB1.2.1 ? PC1.2 0x00B36328 PC1.1 0x00AF48BC PC1.0 0x00ADBE64 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceMaleFootModel;
    // GLOBAL PC1.2.1 0x00B36350 XB1.2.1 ? PC1.2 0x00B36350 PC1.1 0x00AF4A08 PC1.0 0x00ADBFB0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceLeftEyeModel;
    // GLOBAL PC1.2.1 0x00B36368 XB1.2.1 ? PC1.2 0x00B36368 PC1.1 0x00AF49CC PC1.0 0x00ADBF74 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceFemaleUpperBodyTextureModel;
    // GLOBAL PC1.2.1 0x00B36330 XB1.2.1 ? PC1.2 0x00B36330 PC1.1 0x00AF4A18 PC1.0 0x00ADBFC0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceFemaleUpperBodyModel;
    // GLOBAL PC1.2.1 0x00B36338 XB1.2.1 ? PC1.2 0x00B36338 PC1.1 0x00AF4A9C PC1.0 0x00ADC044 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceFemaleLowerBodyModel;
    // GLOBAL PC1.2.1 0x00B36340 XB1.2.1 ? PC1.2 0x00B36340 PC1.1 0x00AF4A10 PC1.0 0x00ADBFB8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceFemaleHandModel;
    // GLOBAL PC1.2.1 0x00B36348 XB1.2.1 ? PC1.2 0x00B36348 PC1.1 0x00AF4A64 PC1.0 0x00ADC00C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceFemaleFootModel;
    // GLOBAL PC1.2.1 0x00B36370 XB1.2.1 ? PC1.2 0x00B36370 PC1.1 0x00AF4A20 PC1.0 0x00ADBFC8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sRaceBodyTextureModel;
    // GLOBAL PC1.2.1 0x00B36378 XB1.2.1 ? PC1.2 0x00B36378 PC1.1 0x00AF48A4 PC1.0 0x00ADBE4C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fRaceGeneticVariation;
    // GLOBAL PC1.2.1 0x00B10D3C XB1.2.1 ? PC1.2 0x00B10D3C PC1.1 0x00AF489C PC1.0 0x00ADBE44 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bFaceGenTexturing;
public:
    TESRace();
    virtual ~TESRace();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItem();

    void ClearHairList();
    void ClearEyeColorList();
    virtual void Save();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual bool Load(TESFile* apFile);
#ifdef VIBLIVION
    // The editor ID ("HighElf") names the voice folder of the shipped archives even when FULL is localized.
    virtual const char* GetFormEditorID();
    virtual bool SetFormEditorID(const char* apEditorID);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPlayable() const { return (Data.iFlags & 1) ? true : false; }
    void SetVoiceRace(SEX aeSex, TESRace* apRace);
    void SetDefaultHair(SEX aeSex, TESHair* apHair);
    UInt8 GetMaleAttribute(ActorValue::Index aeIndex) const;
    UInt8 GetFemaleAttribute(ActorValue::Index aeIndex) const;
    void AddHair(TESHair* hair);
    void AddEyeColor(TESEyes* eyes);
    TESModel* GetTailModel(SEX sex);
    // Body part model index of a biped slot, -1 for the slots without one.
    // Name src: OR PDB
    static RACE_BODY_PART BodyPartToRaceBodyPart(BIPED_OBJECT aePart);
    TESModel* GetPartModel(SEX aeSex, BIPED_OBJECT aePart);

    // Name src: OR PDB
    void SetHeadPartModel(UInt32 index, const char* path);
    void SetHeadPartTexture(UInt32 index, const char* path);
    void SetRacePartTextureFile(UInt32 auiSex, UInt32 auiPart, const char* path);
    void SetTailModel(SEX sex, const char* path);
    float GetClampFaceGeoValue();
    float GetClampFaceGeoValue2();
    TESHair* GetRaceHair(UInt32 aiFormID);
    TESHair* GetDefaultHair(SEX aeSex);
    TESEyes* GetRaceEyeColor(UInt32 aiFormID);
    TESModel* GetHeadPartModel(RACE_HEAD_PART index);
    TESTexture* GetHeadPartTexture(RACE_HEAD_PART index);
    void GetFaceGenData(TESNPC* apNPC, FaceGenNpcData& arNpcData);
    bool CreateHead(class BSFaceGenNiNode*& apOutNodeBiped, class BSFaceGenNiNode*& apOutNodeSkinned,
        TESNPC* apNPC, bool abPrepareObjects, bool abForceNoSkinning);

    // Height for a sex, or 0 for an invalid sex.
    float GetHeight(SEX aeSex) const;
    // Weight for a sex, or 0 for an invalid sex.
    float GetWeight(SEX aeSex) const;

protected:
    RACE_DATA Data;                   // 50. Name src: OR PDB
    TESAttributes MaleAttributes;            // 74. Name src: OR PDB
    TESAttributes FemaleAttributes;            // 80. Name src: OR PDB
    BSSimpleList<TESHair*> HairList;   // 8C. Name src: OR PDB
    TESHair* pDefaultHair[2];        // 94 male, female. Name src: OR PDB
    char cDefaultHairColor;                     // 9C. Name src: OR PDB
public:
    UInt8 pad9D[3];                 // 9D. Name src: inferred
protected:
    float fClampFaceGeoValue;                    // A0. Name src: OR PDB
    float fClampFaceGeoValue2;                    // A4. Name src: OR PDB
    BSSimpleList<TESEyes*> EyeList;   // A8. Name src: OR PDB
    TESModel pTailModels[2];         // B0 male, female. Name src: OR PDB
    TESModel pHeadModelFiles[9];         // E0. Name src: OR PDB
    TESTexture pHeadTextureFiles[9];     // 1B8. Name src: OR PDB
    TESTexture ppBodyTextureFiles[2][5];  // 224 male, female. Name src: OR PDB
    FR2MatrixVTC<float> MeanFaceCoord[2][2]; // 29C. Name src: OR PDB
    UInt16 sFaceCoordNum;                  // 2FC. Name src: OR PDB
public:
    UInt8 pad2FE[2];                // 2FE. Name src: inferred
    SKILL_BONUS* GetSkillBonus(SInt32 auiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetRacePartTextureFile(UInt32 aeSex, SInt32 aePart)
    {
        if (aeSex > 5 || aePart >= 5)
            return 0;
        return ppBodyTextureFiles[0][aeSex + aePart].TextureName.m_data ? ppBodyTextureFiles[0][aeSex + aePart].TextureName.m_data : "";
    }
    FR2MatrixVTC<float> (*GetMeanFaceCoord())[2][2] { return &MeanFaceCoord; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSexFaceOffset(SEX aeSex) { return (&fClampFaceGeoValue)[aeSex]; }
    TESRace* GetVoiceRace(SEX sex);
    // Loads the race skin texture of a body part and the NPC's FaceGen copy of it.
    bool GetBodyTexture(NiPointer<class NiTexture>& apTexture, NiPointer<class NiTexture>& apFaceGen, class TESNPC* apNPC,
                      BIPED_OBJECT aiSlot);

protected:
    TESRace* pVoiceRace[2];          // 300 male, female. Name src: OR PDB
private:
    NiTArray<FaceGenUndo*> FaceGenUndoStates; // 308. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESAttributes* GetFemaleAttributes() { return &FemaleAttributes; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetRaceFlags() const { return Data.iFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESAttributes* GetMaleAttributes() { return &MaleAttributes; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESHair*>* GetHairList() { return &HairList; }
    char GetDefaultHairColor();
    UInt16 GetFaceCoordNum() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RACE_DATA* GetData() { return &Data; }
#ifdef VIBLIVION
private:
    BSStringT<char> cFormEditorID;
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESRace::SetDefaultHair(SEX aeSex, TESHair* apHair)
{
    pDefaultHair[aeSex] = apHair;
}

extern TESRace* pVampireRace;

#endif
