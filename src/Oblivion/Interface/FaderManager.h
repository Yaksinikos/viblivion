// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/FaderManager.h).
#ifndef OBLIVION_INTERFACE_FADERMANAGER_H
#define OBLIVION_INTERFACE_FADERMANAGER_H

#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum FADER_ENUM
{
    FADER_LETTER_BOX = 0,
    FADER_BLACK_UNDER_MENUS = 1,
    FADER_TO_BLACK = 2,
    FADER_COUNT = 3,
};

class NiNode;

// One screen fade.
// Type location src: inferred.
// CLASS FADER_DATA. Name src: OR PDB
struct FADER_DATA
{
    bool bBelowMenus;           // 00 Name src: OR PDB. Name src: OR PDB
    UInt8 pad01[3];             // 01. Name src: inferred
    char* pFaderTextureFilename; // 04 Name src: OR PDB. Name src: OR PDB
    bool bFadingIn;             // 08. Name src: OR PDB
    UInt8 pad09[3];             // 09. Name src: inferred
    float fFadeSpeed;           // 0C. Name src: OR PDB
    NiNode* pRoot;              // 10. Name src: OR PDB
    float fAlpha;               // 14. Name src: OR PDB
};

extern FADER_DATA FaderData[3];

// Drives the three full-screen faders.
// Type location src: OR PDB.
// CLASS FaderManager. Name src: OR PDB
class FaderManager
{
public:
    // FUNCTION PC1.2.1 0x00572DC0 XB1.2.1 ? PC1.2 0x00572CE0 PC1.1 0x00566060 PC1.0 0x00566240 XB1.0 ?.
    FaderManager();
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~FaderManager();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00572F60 XB1.2.1 0x822CBB30 PC1.2 0x00572E80 PC1.1 0x00566200 PC1.0 0x005663E0 XB1.0 ?.
    void UpdateFaders(bool abUpdateLoading);
    // Removes a fader, at once or after it fades out.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00572EC0 XB1.2.1 0x822CBA60 PC1.2 0x00572DE0 PC1.1 0x00566160 PC1.0 0x00566340 XB1.0 ?.
    void RemoveFader(FADER_ENUM aeFader, bool abForce);
    // Starts a fader fading in over a time.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005732D0 XB1.2.1 0x822CB588 PC1.2 0x005731F0 PC1.1 0x00566540 PC1.0 0x00566720 XB1.0 ?.
    void CreateFader(FADER_ENUM aeFader, float afFadeSpeed);
#ifdef VIBLIVION
    // Shutdown only: detaches every fader node and forgets it, before the menu scene graph that holds
    // the fader roots is freed. A menu still open at quit (Rest/Wait) removes its fader in its destructor.
    void ReleaseFaders();
#endif
    // Whether a fader is showing and fully faded in.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00572E30 XB1.2.1 ? PC1.2 0x00572D50 PC1.1 0x005660D0 PC1.0 0x005662B0 XB1.0 ?.
    bool IsFaderVisible(FADER_ENUM auiFader);
    // Whether a fader is showing and fading in but not yet fully faded in.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00572DF0 XB1.2.1 ? PC1.2 0x00572D10 PC1.1 0x00566090 PC1.0 0x00566270 XB1.0 ?.
    bool IsFadingIn(FADER_ENUM auiFader);
    // Whether a fader is showing and fading in.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00572E70 XB1.2.1 ? PC1.2 0x00572D90 PC1.1 0x00566110 PC1.0 0x005662F0 XB1.0 ?.
    bool IsFaderActive(FADER_ENUM auiFader);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00572EA0 XB1.2.1 ? PC1.2 0x00572DC0 PC1.1 0x00566140 PC1.0 0x00566320 XB1.0 ?.
    float GetFaderAlpha(FADER_ENUM auiFader);
    // Builds a lit fader node under a menu root.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005730B0 XB1.2.1 0x822CB318 PC1.2 0x00572FD0 PC1.1 0x00566310 PC1.0 0x005664F0 XB1.0 ?.
    void AddRoot(NiNode* apNode, float afOneToOneDistance, bool abBelowMenus);

private:
    NiNode* pRootBelowMenus;              // 00 "FaderNode Below Menus". Name src: OR PDB
    NiNode* pRootAboveMenus;              // 04 "FaderNode Above Menus". Name src: OR PDB
};

// GLOBAL PC1.2.1 0x00B3A6B0 XB1.2.1 0x82A66C60 PC1.2 0x00B3A6B0 PC1.1 0x00AFA8A0 PC1.0 0x00AE1350 XB1.0 ?. Name src: OR PDB
extern FaderManager* pFaderManager;

#endif
