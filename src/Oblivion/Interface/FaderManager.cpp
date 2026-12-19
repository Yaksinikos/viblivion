// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/FaderManager.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include <math.h>
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "TESShared/BSString.h"
#include "TESShared/Renderer.h"
#include "TESShared/TES.h"
#include "TESShared/TESObject.h"

// GLOBAL PC1.2.1 0x00B3A6B0 XB1.2.1 0x82A66C60 PC1.2 0x00B3A6B0 PC1.1 0x00AFA8A0 PC1.0 0x00AE1350 XB1.0 ?. Name src: OR PDB
FaderManager* pFaderManager;


#include "TESShared/BSTimer.h"
#include "Oblivion/Interface/Interface.h"
// GLOBAL PC1.2.1 0x00B12DC0 XB1.2.1 ? PC1.2 0x00B12DC0 PC1.1 0x00AD39E0 PC1.0 0x00ABE3F0 XB1.0 ?. Name src: OR PDB
FADER_DATA FaderData[3] = {
    { true, { 0 }, "LetterBox.dds" },
    { true, { 0 }, "Black.dds" },
    { false, { 0 }, "Black.dds" },
};

class NiAVObject;

// FUNCTION PC1.2.1 0x00572DC0 XB1.2.1 ? PC1.2 0x00572CE0 PC1.1 0x00566060 PC1.0 0x00566240 XB1.0 ?.
FaderManager::FaderManager()
{
    pRootBelowMenus = 0;
    pRootAboveMenus = 0;
    for (SInt32 i = 0; i < 3; i++)
    {
        FaderData[i].bFadingIn = false;
        FaderData[i].pRoot = 0;
        FaderData[i].fAlpha = 0.0f;
    }
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
FaderManager::~FaderManager()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00572F60 XB1.2.1 0x822CBB30 PC1.2 0x00572E80 PC1.1 0x00566200 PC1.0 0x005663E0 XB1.0 ?.
void FaderManager::UpdateFaders(bool abUpdateLoading)
{
    for (SInt32 i = 0; i < 3; i++)
    {
        FADER_DATA* pFader = &FaderData[i];
        NiNode* pRoot = pFader->pRoot;
        if (!pRoot)
            continue;
        if (pFader->bFadingIn)
        {
            if (abUpdateLoading && i == 2)
                LoadingMenu::WaitForBar();
            if (pFader->fAlpha < 1.0f)
            {
                pFader->fAlpha = 1.0f / pFader->fFadeSpeed * appTimer.GetSeconds() + pFader->fAlpha;
                if (pFader->fAlpha > 1.0f)
                    pFader->fAlpha = 1.0f;
                NiBSLODNode::RecursiveSetMaterialAlpha(pFader->pRoot, pFader->fAlpha);
            }
        }
        else if (pFader->fAlpha <= 0.0f)
        {
            ((NiAVObject*)pRoot)->GetParent()->DetachChild((NiAVObject*)pRoot);
            pFader->pRoot = 0;
            pFader->fAlpha = 0.0f;
        }
        else
        {
            pFader->fAlpha = pFader->fAlpha - 1.0f / pFader->fFadeSpeed * appTimer.GetSeconds();
            if (pFader->fAlpha < 0.0f)
                pFader->fAlpha = 0.0f;
            NiBSLODNode::RecursiveSetMaterialAlpha(pRoot, pFader->fAlpha);
        }
    }
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005730B0 XB1.2.1 0x822CB318 PC1.2 0x00572FD0 PC1.1 0x00566310 PC1.0 0x005664F0 XB1.0 ?.
void FaderManager::AddRoot(NiNode* apNode, float afOneToOneDistance, bool abBelowMenus)
{
    NiNode* pnode = new NiNode(0);
    if (abBelowMenus)
    {
        pRootBelowMenus = pnode;
        pnode->SetName("FaderNode Below Menus");
    }
    else
    {
        pRootAboveMenus = pnode;
        pnode->SetName("FaderNode Above Menus");
        afOneToOneDistance = afOneToOneDistance - 20.0f;
    }
    NiDirectionalLight* plight = new NiDirectionalLight;
    plight->SetName("FaderNodeLight");
    plight->SetAmbientColor(NiColor(1.0f, 1.0f, 1.0f));
    plight->AttachAffectedNode(pnode);
    pnode->AttachChild(plight, true);
    NiVertexColorProperty* pvertexColor = new NiVertexColorProperty;
    pvertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    pvertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    pnode->AttachProperty(pvertexColor);
    float fscreenWidth = (float)Renderer::GetScreenWidth();
    float fscale = 1.0f;
    if ((float)Renderer::GetScreenHeight() / fscreenWidth != 0.75f)
        fscale = 1.3333334f;
    if (fscreenWidth != 1280.0f)
        fscale = 1280.0f / fscreenWidth * fscale;
    pnode->SetScale(fscale);
    NiPoint3 kPos(0.0f, afOneToOneDistance, 0.0f);
    pnode->SetTranslate(kPos);
    apNode->AttachChild(pnode, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005732D0 XB1.2.1 0x822CB588 PC1.2 0x005731F0 PC1.1 0x00566540 PC1.0 0x00566720 XB1.0 ?.
void FaderManager::CreateFader(FADER_ENUM aeFader, float afFadeSpeed)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread culls the menu roots this attaches to
#endif
    if (FaderData[aeFader].pRoot)
    {
        if (FaderData[aeFader].bFadingIn)
            return;
        RemoveFader(aeFader, true);
    }
    NiPoint3* pvertices = (NiPoint3*)FormHeap_Allocate(4 * sizeof(NiPoint3));
    NiPoint2* ptextures = (NiPoint2*)FormHeap_Allocate(4 * sizeof(NiPoint2));
    UInt16* pvertOrder = (UInt16*)FormHeap_Allocate(6 * sizeof(UInt16));
    float fhalfScreenWidth = Renderer::GetScreenWidth() * 0.5f;
    float fhalfScreenHeight = Renderer::GetScreenHeight() * 0.5f;
    float fLeft = -fhalfScreenWidth;
    pvertices[0] = NiPoint3(fLeft, 0.0f, fhalfScreenHeight);
    pvertices[1] = NiPoint3(fLeft, 0.0f, -fhalfScreenHeight);
    pvertices[2] = NiPoint3(fhalfScreenWidth, 0.0f, fhalfScreenHeight);
    pvertices[3] = NiPoint3(fhalfScreenWidth, 0.0f, -fhalfScreenHeight);
    ptextures[0] = NiPoint2(0.0f, 0.0f);
    ptextures[1] = NiPoint2(0.0f, 1.0f);
    ptextures[2] = NiPoint2(1.0f, 0.0f);
    ptextures[3] = NiPoint2(1.0f, 1.0f);
    pvertOrder[0] = 0;
    pvertOrder[1] = 1;
    pvertOrder[2] = 2;
    pvertOrder[3] = 2;
    pvertOrder[4] = 1;
    pvertOrder[5] = 3;
    FaderData[aeFader].pRoot = new NiNode(0);
    FaderData[aeFader].pRoot->SetName(FaderData[aeFader].pFaderTextureFilename);
    NiAlphaProperty* palphaProp = new NiAlphaProperty;
    palphaProp->SetAlphaBlending(true);
    FaderData[aeFader].pRoot->AttachProperty(palphaProp);
    NiTriShape* ptri = new NiTriShape(4, pvertices, 0, 0, ptextures, 1, NiGeometryData::NBT_METHOD_NONE, 2, pvertOrder);
    FaderData[aeFader].pRoot->AttachChild(ptri, true);
    BSStringT<char> textureFilename;
    textureFilename.SPrintF("Data\\Textures\\Menus\\Faders\\%s", FaderData[aeFader].pFaderTextureFilename);
    ptri->SetName(textureFilename.m_data);
    NiPointer<NiSourceTexture> ptexture = NiSourceTexture::Create(textureFilename.m_data, NiSourceTexture::ms_kDefaultPrefs, true);
    NiTexturingProperty* ptextureProp = new NiTexturingProperty;
    ptextureProp->SetBaseTexture(ptexture);
    ptri->AttachProperty(ptextureProp);
    NiMaterialProperty* pmaterial = new NiMaterialProperty;
    pmaterial->SetEmissiveColor(NiColor::BLACK);
    pmaterial->SetAmbientColor(NiColor::WHITE);
    ptri->AttachProperty(pmaterial);
    ptri->GetModelData()->GetBound().ComputeFromData(4, pvertices);
    NiBSLODNode::RecursiveSetMaterialAlpha(FaderData[aeFader].pRoot, 0.0f);
    NiNode* pparent = pRootAboveMenus;
    if (FaderData[aeFader].bBelowMenus)
        pparent = pRootBelowMenus;
    pparent->AttachChild(FaderData[aeFader].pRoot, true);
    pparent->UpdateEffects();
    pparent->UpdateProperties();
    pparent->Update(0.0f, false);
    FaderData[aeFader].fFadeSpeed = afFadeSpeed;
    FaderData[aeFader].bFadingIn = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00572EC0 XB1.2.1 0x822CBA60 PC1.2 0x00572DE0 PC1.1 0x00566160 PC1.0 0x00566340 XB1.0 ?.
void FaderManager::RemoveFader(FADER_ENUM aeFader, bool abForce)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread culls the menu roots this detaches from
#endif
    NiNode* pRoot = FaderData[aeFader].pRoot;
    FADER_DATA* pFader = &FaderData[aeFader];
    if (pRoot)
    {
        if (!abForce && !bClosingAllSupportMenus)
        {
            pFader->bFadingIn = false;
            return;
        }
        ((NiAVObject*)pRoot)->GetParent()->DetachChild((NiAVObject*)pRoot);
        pFader->fAlpha = 0.0f;
        pFader->pRoot = 0;
        tes->ShowLoadingMenu(false, 0, 0);
    }
}

#ifdef VIBLIVION
// Quit with the Rest/Wait menu open: WinMain frees the menu scene graph (Main::FreeMenuRootNode) before
// Interface::Free. That deletes the fader nodes but leaves FaderData[].pRoot pointing at them, and
// ~SleepWaitMenu then calls RemoveFader, which calls DetachChild through the deleted node's null parent.
void FaderManager::ReleaseFaders()
{
    for (SInt32 i = 0; i < 3; i++)
    {
        FADER_DATA* pFader = &FaderData[i];
        NiNode* pRoot = pFader->pRoot;
        pFader->pRoot = 0;
        pFader->fAlpha = 0.0f;
        pFader->bFadingIn = false;
        if (pRoot && ((NiAVObject*)pRoot)->GetParent())
            ((NiAVObject*)pRoot)->GetParent()->DetachChild((NiAVObject*)pRoot);
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00572DF0 XB1.2.1 ? PC1.2 0x00572D10 PC1.1 0x00566090 PC1.0 0x00566270 XB1.0 ?.
bool FaderManager::IsFadingIn(FADER_ENUM aeFader)
{
    FADER_DATA* pfd = &FaderData[aeFader];
    if (pfd->pRoot && pfd->bFadingIn && pfd->fAlpha < 1.0f)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00572E30 XB1.2.1 ? PC1.2 0x00572D50 PC1.1 0x005660D0 PC1.0 0x005662B0 XB1.0 ?.
bool FaderManager::IsFaderVisible(FADER_ENUM aeFader)
{
    FADER_DATA* pfd = &FaderData[aeFader];
    if (pfd->pRoot && pfd->bFadingIn && pfd->fAlpha == 1.0f)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00572E70 XB1.2.1 ? PC1.2 0x00572D90 PC1.1 0x00566110 PC1.0 0x005662F0 XB1.0 ?.
bool FaderManager::IsFaderActive(FADER_ENUM aeFader)
{
    FADER_DATA* pfd = &FaderData[aeFader];
    if (pfd->pRoot && pfd->bFadingIn)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00572EA0 XB1.2.1 ? PC1.2 0x00572DC0 PC1.1 0x00566140 PC1.0 0x00566320 XB1.0 ?.
float FaderManager::GetFaderAlpha(FADER_ENUM aeFader)
{
    return FaderData[aeFader].fAlpha;
}
