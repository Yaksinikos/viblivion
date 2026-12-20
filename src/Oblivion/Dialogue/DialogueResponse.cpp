// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/DialogueResponse.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include <time.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B8460 XB1.2.1 ? PC1.2 0x006B7E40 PC1.1 0x0069EEE0 PC1.0 0x0069EEE0 XB1.0 ?.
UInt16 DialogueResponse::GetSaveSize()
{
#ifdef VIBLIVION
    // ByteLength counts an absent string as zero, which is what a response without a voice name contributes.
    UInt8 voiceLength = (UInt8)cVoice.ByteLength();
#else
    UInt8 voiceLength = (UInt8)strlen(cVoice.m_data);
#endif
    UInt8 textLength = (UInt8)strlen(cText.m_data);
    UInt16 size = (UInt16)textLength + (UInt16)voiceLength;
    size += 10;
    return size;
}

// FUNCTION PC1.2.1 0x006B8390 XB1.2.1 ? PC1.2 0x006B7D70 PC1.1 0x0069F0D0 PC1.0 0x0069F0D0 XB1.0 ?.
DialogueResponse::DialogueResponse()
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006B83B0 XB1.2.1 0x82474048 PC1.2 0x006B7D90 PC1.1 0x0069F0F0 PC1.0 0x0069F0F0 XB1.0 ?.
DialogueResponse::DialogueResponse(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker,
                                   TESResponse* apResponse)
{
    if (apResponse)
    {
        cText.Set(apResponse->GetResponseText(), 0);
        eEmotion = (DIALOGUE_EMOTION)apResponse->Data.eEmotion;
        uiEmotion = apResponse->Data.iEmotionValue;
        apResponse->GetAudioFullPath(apSpeaker, apQuest, apTopic, apInfo, cVoice);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B84A0 XB1.2.1 0x824740F0 PC1.2 0x006B7E80 PC1.1 0x0069EF20 PC1.0 0x0069EF20 XB1.0 ?.
void DialogueResponse::SaveGame()
{
    UInt8 ctextLength = (UInt8)strlen(cText.m_data);
    pSaveLoadGame->SaveGameData(&ctextLength, 1);
    if (ctextLength)
        pSaveLoadGame->SaveGameData(this->cText.m_data, ctextLength);
#ifdef VIBLIVION
    // Same as in GetSaveSize: no voice name is a zero-length string, not a null pointer to count.
    UInt8 cvoiceLength = (UInt8)cVoice.ByteLength();
#else
    UInt8 cvoiceLength = (UInt8)strlen(cVoice.m_data);
#endif
    pSaveLoadGame->SaveGameData(&cvoiceLength, 1);
    if (cvoiceLength)
        pSaveLoadGame->SaveGameData(this->cVoice.m_data, cvoiceLength);
    pSaveLoadGame->SaveGameData(&eEmotion, 4);
    pSaveLoadGame->SaveGameData(&uiEmotion, 4);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B8280 XB1.2.1 0x824741E8 PC1.2 0x006B7C60 PC1.1 0x0069EFD0 PC1.0 0x0069EFD0 XB1.0 ?.
void DialogueResponse::LoadGame()
{
    char ptext[260];
    UInt8 ctextLength;
    pSaveLoadGame->LoadGameData(&ctextLength, 1);
    if (ctextLength)
    {
        memset(ptext, 0, sizeof(ptext));
        pSaveLoadGame->LoadGameData(ptext, ctextLength);
        cText.Set(ptext, 0);
    }
    else
        this->cText.Set("", 0);
    UInt8 cvoiceLength;
    pSaveLoadGame->LoadGameData(&cvoiceLength, 1);
    if (cvoiceLength)
    {
        memset(ptext, 0, sizeof(ptext));
        pSaveLoadGame->LoadGameData(ptext, cvoiceLength);
        cVoice.Set(ptext, 0);
    }
    else
        this->cVoice.Set("", 0);
    pSaveLoadGame->LoadGameData(&eEmotion, 4);
    pSaveLoadGame->LoadGameData(&uiEmotion, 4);
}
