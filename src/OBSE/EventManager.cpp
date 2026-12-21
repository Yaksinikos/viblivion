#include "OBSE/obse_prefix.h"
#include <list>
#include <stdarg.h>
#include "OBSE/EventManager.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/GameObjects.h"
#include "OBSE/ThreadLocal.h"
#include "OBSE/common/ICriticalSection.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/GameOSDepend.h"
#include "OBSE/InventoryReference.h"
#include "OBSE/GameData.h"
#include "Oblivion/AI/HighProcess.h"
#include "OBSE/Hooks.h"

namespace EventManager {

void __stdcall HandleEventForCallingObject(UInt32 id, TESObjectREFR* callingObj, void* arg0, void* arg1);

static ICriticalSection s_criticalSection;

//////////////////////
// Event definitions
/////////////////////

// Hook routines need to be forward declared so they can be used in EventInfo structs.
// ###TODO: Would be nice to move hooks out into a separate file
static void  InstallHook();
static void  InstallActivateHook();
static void  InstallOnVampireFeedHook();
static void  InstallOnSkillUpHook();
static void  InstallModPCSHook();
static void  InstallMapMarkerHook();
static void  InstallOnSpellCastHook();
static void  InstallOnFallImpactHook();
static void  InstallOnDrinkPotionHook();
static void  InstallOnEatIngredientHook();
static void	 InstallOnActorEquipHook();
static void  InstallOnHealthDamageHook();
static void  InstallOnMeleeAttackHook();
static void  InstallOnMeleeReleaseHook();
static void  InstallOnBowAttackHook();
static void  InstallOnBowReleaseHook();
static void  InstallOnBlockHook();
static void  InstallOnRecoilHook();
static void  InstallOnStaggerHook();
static void  InstallOnDodgeHook();
static void  InstallOnSoulTrapHook();
static void	 InstallIniHook();
static void  InstallOnRaceSelectionCompleteHook();
static void  InstallOnQuestCompleteHook();
static void  InstallOnMagicCastHook();
static void  InstallOnMagicApplyHook();
static void  InstallSwimmingBreathHook();

enum {
	kEventMask_OnActivate		= 0xFFFFFFFF,		// special case as OnActivate has no event mask
};

// hook installers
static EventHookInstaller s_MainEventHook = InstallHook;
static EventHookInstaller s_ActivateHook = InstallActivateHook;
static EventHookInstaller s_VampireHook = InstallOnVampireFeedHook;
static EventHookInstaller s_SkillUpHook = InstallOnSkillUpHook;
static EventHookInstaller s_ModPCSHook = InstallModPCSHook;
static EventHookInstaller s_MapMarkerHook = InstallMapMarkerHook;
static EventHookInstaller s_SpellScrollHook = InstallOnSpellCastHook;
static EventHookInstaller s_FallImpactHook = InstallOnFallImpactHook;
static EventHookInstaller s_DrinkHook = InstallOnDrinkPotionHook;
static EventHookInstaller s_EatIngredHook = InstallOnEatIngredientHook;
static EventHookInstaller s_ActorEquipHook = InstallOnActorEquipHook;
static EventHookInstaller s_HealthDamageHook = InstallOnHealthDamageHook;
static EventHookInstaller s_MeleeAttackHook = InstallOnMeleeAttackHook;
static EventHookInstaller s_MeleeReleaseHook = InstallOnMeleeReleaseHook;
static EventHookInstaller s_BowAttackHook = InstallOnBowAttackHook;
static EventHookInstaller s_BowReleaseHook = InstallOnBowReleaseHook;
static EventHookInstaller s_BlockHook = InstallOnBlockHook;
static EventHookInstaller s_RecoilHook = InstallOnRecoilHook;
static EventHookInstaller s_StaggerHook = InstallOnStaggerHook;
static EventHookInstaller s_DodgeHook = InstallOnDodgeHook;
static EventHookInstaller s_SoulTrapHook = InstallOnSoulTrapHook;
static EventHookInstaller s_IniHook = InstallIniHook;
static EventHookInstaller s_OnRaceSelectionCompleteHook = InstallOnRaceSelectionCompleteHook;
static EventHookInstaller s_OnQuestCompleteHook = InstallOnQuestCompleteHook;
static EventHookInstaller s_OnMagicCastHook = InstallOnMagicCastHook;
static EventHookInstaller s_OnMagicApplyHook = InstallOnMagicApplyHook;
static EventHookInstaller s_OnWaterDiveSurfaceHook = InstallSwimmingBreathHook;


// event handler param lists
static UInt8 kEventParams_GameEvent[2] =
{
	Script::eVarType_Ref, Script::eVarType_Ref
};

static UInt8 kEventParams_OneRef[1] =
{
	Script::eVarType_Ref,
};

static UInt8 kEventParams_GameMGEFEvent[2] =
{
	// MGEF gets converted to effect code when passed to scripts
	Script::eVarType_Ref, Script::eVarType_Integer
};

static UInt8 kEventParams_OneString[1] =
{
	Script::eVarType_String
};

static UInt8 kEventParams_OneInteger[1] =
{
	Script::eVarType_Integer
};

static UInt8 kEventParams_TwoIntegers[2] =
{
	Script::eVarType_Integer, Script::eVarType_Integer
};

static UInt8 kEventParams_OneFloat_OneRef[2] =
{
	 Script::eVarType_Float, Script::eVarType_Ref
};

static UInt8 kEventParams_OneRef_OneInt[2] =
{
	Script::eVarType_Ref, Script::eVarType_Integer
};

static UInt8 kEventParams_OneArray[1] =
{
	Script::eVarType_Array
};

///////////////////////////
// internal functions
//////////////////////////

void __stdcall HandleEvent(UInt32 id, void * arg0, void * arg1);
void __stdcall HandleGameEvent(UInt32 eventMask, TESObjectREFR* source, TESForm* object);

// last event sent, to drop the duplicates the game raises for one action
static TESObjectREFR* s_lastObj = NULL;
static TESForm* s_lastTarget = NULL;
static UInt32 s_lastEvent = NULL;

// OnHitWith is raised more than once per hit
static TESObjectREFR* s_lastOnHitWithActor = NULL;
static TESForm* s_lastOnHitWithWeapon = NULL;

// OnHit likewise
static TESObjectREFR* s_lastOnHitVictim = NULL;
static TESForm* s_lastOnHitAttacker = NULL;

// OBSE patched each event source when a handler first registered for it. The game calls OBSEHooks directly
// instead, so there is nothing to install.
static void InstallHook() {}
static void InstallActivateHook() {}
static void InstallOnVampireFeedHook() {}
static void InstallOnSkillUpHook() {}
static void InstallModPCSHook() {}
static void InstallMapMarkerHook() {}
static void InstallOnSpellCastHook() {}
static void InstallOnFallImpactHook() {}
static void InstallOnDrinkPotionHook() {}
static void InstallOnEatIngredientHook() {}
static void InstallOnActorEquipHook() {}
static void InstallOnHealthDamageHook() {}
// bit (1 << action) set for actions with handlers registered (Actor::SetAnimAction reports only these)
static UInt32 s_registeredActions = 0;
static void InstallOnMeleeAttackHook() { s_registeredActions |= 1 << ANIM_ACTION_ATTACK; }
static void InstallOnMeleeReleaseHook() { s_registeredActions |= 1 << ANIM_ACTION_ATTACK_FOLLOW_THROUGH; }
static void InstallOnBowAttackHook() { s_registeredActions |= 1 << ANIM_ACTION_ATTACK_BOW; }
static void InstallOnBowReleaseHook() { s_registeredActions |= 1 << ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED; }
static void InstallOnBlockHook() { s_registeredActions |= 1 << ANIM_ACTION_BLOCK; }
static void InstallOnRecoilHook() { s_registeredActions |= 1 << ANIM_ACTION_RECOIL; }
static void InstallOnStaggerHook() { s_registeredActions |= 1 << ANIM_ACTION_STAGGER; }
static void InstallOnDodgeHook() { s_registeredActions |= 1 << ANIM_ACTION_DODGE; }
static void InstallOnSoulTrapHook() {}
static void InstallIniHook() {}
static void InstallOnRaceSelectionCompleteHook() {}
static void InstallOnQuestCompleteHook() {}
static void InstallOnMagicCastHook() {}
static void InstallOnMagicApplyHook() {}
// swim breath handling runs once a dive/surface handler is registered or an override is set
static bool s_swimBreathHooked = false;
static void InstallSwimmingBreathHook() { s_swimBreathHooked = true; }

// max swim breath and breath state overrides (Set/GetActorMaxSwimBreath, OverrideActorSwimBreath)
typedef std::map<UInt32,float> MaxBreathOverrideMapT;	// by ref ID: the actor may be deleted
MaxBreathOverrideMapT s_MaxSwimmingBreathOverrideMap;

void SetActorMaxSwimBreath(Actor* actor, float nuMax)
{
	MaxBreathOverrideMapT::iterator it = s_MaxSwimmingBreathOverrideMap.find(actor->GetFormID());
	if (nuMax > 0)
		s_MaxSwimmingBreathOverrideMap[actor->GetFormID()] = nuMax;
	else if (it != s_MaxSwimmingBreathOverrideMap.end())
		s_MaxSwimmingBreathOverrideMap.erase(it);
}

enum
{
	kActorSwimBreath_IsUnderWater	= 1,	 // we'll treat the boolean as a flag for more compact code
	// the rest are possible override states
	kActorSwimBreath_CanBreath		= 1 << 1, // forces code to think the actor can breath
	kActorSwimBreath_NoBreath		= 2 << 1, // forces the code to think the actor cannot breath
	kActorSwimBreath_NoTick			= 3 << 1, // stops 'curBreath' changing each frame underwater, still damages health below 0
	kActorSwimBreath_SkipBreath		= 4 << 1, // completely skips breath code (BreathMenu not included)
	kActorSwimBreath_SkipBreath2	= 5 << 1, // completely skips breath code (BreathMenu included)
};
typedef std::map<UInt32,UInt32> ActorSwimmingBreathMapT;	// by ref ID
ActorSwimmingBreathMapT s_ActorSwimmingBreathMap;

bool SetActorSwimBreathOverride(Actor* actor, UInt32 state)
{
	if (state >= 0 && state < 4)
	{
		ActorSwimmingBreathMapT::iterator it = s_ActorSwimmingBreathMap.find(actor->GetFormID());
		if (it != s_ActorSwimmingBreathMap.end())
		{
			it->second = ((it->second & kActorSwimBreath_IsUnderWater) | (state << 1));
			return true;
		}
		s_ActorSwimmingBreathMap.insert(ActorSwimmingBreathMapT::value_type(actor->GetFormID(), state << 1));
		s_swimBreathHooked = true;
		return true;
	}
	return false;
}

UInt32 EventIDForMask(UInt32 eventMask)
{
	switch (eventMask) {
		case kEventMask_OnActivate:
			return kEventID_OnActivate;
		case ScriptEventMask::kEvent_OnHit:
			return kEventID_OnHit;
		case ScriptEventMask::kEvent_OnHitWith:
			return kEventID_OnHitWith;
		case ScriptEventMask::kEvent_OnMagicEffectHit:
			return kEventID_OnMagicEffectHit;
		case ScriptEventMask::kEvent_OnActorEquip:
			return kEventID_OnActorEquip;
		case ScriptEventMask::kEvent_OnDeath:
			return kEventID_OnDeath;
		case ScriptEventMask::kEvent_OnMurder:
			return kEventID_OnMurder;
		case ScriptEventMask::kEvent_OnKnockout:
			return kEventID_OnKnockout;
		case ScriptEventMask::kEvent_OnActorUnequip:
			return kEventID_OnActorUnequip;
		case ScriptEventMask::kEvent_OnAlarm_Trespass:
			return kEventID_OnAlarm_Trespass;
		case ScriptEventMask::kEvent_OnAlarm_Steal:
			return kEventID_OnAlarm_Steal;
		case ScriptEventMask::kEvent_OnAlarm_Attack:
			return kEventID_OnAlarm_Attack;
		case ScriptEventMask::kEvent_OnAlarm_Pickpocket:
			return kEventID_OnAlarm_Pickpocket;
		case ScriptEventMask::kEvent_OnAlarm_Murder:
			return kEventID_OnAlarm_Murder;
		case ScriptEventMask::kEvent_OnPackageStart:
			return kEventID_OnPackageStart;
		case ScriptEventMask::kEvent_OnPackageDone:
			return kEventID_OnPackageDone;
		case ScriptEventMask::kEvent_OnPackageChange:
			return kEventID_OnPackageChange;
		case ScriptEventMask::kEvent_OnStartCombat:
			return kEventID_OnStartCombat;
		default:
			return kEventID_INVALID;
	}
}

UInt32 EventIDForMessage(UInt32 msgID)
{
	switch (msgID) {
		case OBSEMessagingInterface::kMessage_LoadGame:
			return kEventID_LoadGame;
		case OBSEMessagingInterface::kMessage_SaveGame:
			return kEventID_SaveGame;
		case OBSEMessagingInterface::kMessage_ExitGame:
			return kEventID_ExitGame;
		case OBSEMessagingInterface::kMessage_ExitGame_Console:
			return kEventID_QQQ;
		case OBSEMessagingInterface::kMessage_ExitToMainMenu:
			return kEventID_ExitToMainMenu;
		case OBSEMessagingInterface::kMessage_PostLoadGame:
			return kEventID_PostLoadGame;
		case OBSEMessagingInterface::kMessage_GameInitialized:
			_MESSAGE("kMessage_GameInitialized Unhandled"); //FIXME
		default:
			return kEventID_INVALID;
	}
}

typedef std::vector<EventInfo*> EventInfoList;
static EventInfoList s_eventInfos;

UInt32 EventManager::EventIDForString(const char* eventStr)
{
	std::string name(eventStr);
	MakeLower(name);
	eventStr = name.c_str();
	UInt32 numEventInfos = s_eventInfos.size ();
	for (UInt32 i = 0; i < numEventInfos; i++) {
		if (!strcmp(eventStr, s_eventInfos[i]->name.c_str())) {
			return i;
		}
	}

	return kEventID_INVALID;
}

bool EventCallback::Equals(const EventCallback& rhs) const
{
	return (script == rhs.script &&
		object == rhs.object &&
		source == rhs.source &&
		callingObj == rhs.callingObj);
}

typedef std::list<EventCallback>	CallbackList;

bool RemoveHandler(UInt32 id, EventCallback& handler);
bool RemoveHandler(UInt32 id, Script* fnScript);

class EventHandlerCaller : public InternalFunctionCaller
{
public:
	EventHandlerCaller(Script* script, EventInfo* eventInfo, void* arg0, void* arg1, TESObjectREFR* callingObj = NULL, bool ignoreNull = false)
		: InternalFunctionCaller(script, callingObj), m_eventInfo(eventInfo)
	{
		UInt8 numArgs = 2;

		if (!arg1 && !ignoreNull)
			numArgs = 1;
		if (!arg0 && !ignoreNull)
			numArgs = 0;
//TODO Rewrite this awful mess
		//ignoreNull used only for key and control events
		SetArgs(numArgs, arg0, arg1);
	}

	virtual bool ValidateParam(UserFunctionParam* param, UInt8 paramIndex)
	{
		return param->varType == m_eventInfo->paramTypes[paramIndex];
	}

	virtual bool PopulateArgs(ScriptEventList* eventList, FunctionInfo* info) {
		// make sure we've got the same # of args as expected by event handler
		DynamicParamInfo& dParams = info->ParamInfo();
		if (dParams.NumParams() != m_eventInfo->numParams || dParams.NumParams() > 2) {
			ShowRuntimeError(m_script, "Number of arguments to function script does not match those expected for event");
			return false;
		}

		return InternalFunctionCaller::PopulateArgs(eventList, info);
	}

private:
	EventInfo		* m_eventInfo;
};

// stack of event names pushed when handler invoked, popped when handler returns
// used by GetCurrentEventName
std::stack<std::string> s_eventStack;

// some events are best deferred until Tick() invoked rather than being handled immediately
// this stores info about such an event. Currently unused.
struct DeferredCallback
{
	DeferredCallback(CallbackList::iterator& _iter, TESObjectREFR* _callingObj, void* _arg0, void* _arg1, EventInfo* _eventInfo)
		: iterator(_iter), callingObj(_callingObj), arg0(_arg0), arg1(_arg1), eventInfo(_eventInfo) { }

	CallbackList::iterator	iterator;
	TESObjectREFR			* callingObj;
	void					* arg0;
	void					* arg1;
	EventInfo				* eventInfo;
};

std::list<DeferredCallback> s_deferredCallbacks;

void __stdcall HandleEventForCallingObject(UInt32 id, TESObjectREFR* callingObj, void* arg0, void* arg1)
{
	// nothing registered: the common case, no lock taken
	if (id >= s_eventInfos.size() || !s_eventInfos[id]->callbacks || s_eventInfos[id]->callbacks->empty())
		return;
	ScopedLock lock(s_criticalSection);
	bool ignoreNull = false;
	EventInfo* eventInfo = s_eventInfos[id];
	if (eventInfo->callbacks) {
		for (CallbackList::iterator iter = eventInfo->callbacks->begin(); iter != eventInfo->callbacks->end(); ) {
			if (iter->IsRemoved()) {
				if (!iter->IsInUse()) {
					iter = eventInfo->callbacks->erase(iter);
				}
				else {
					++iter;
				}

				continue;
			}
			if (id == kEventID_EventKey || id == kEventID_EventControl) {
				ignoreNull = true;
				if ((arg0 != iter->source && (intptr_t)iter->source != -1) || arg1 != iter->object && (intptr_t)iter->object != -1) {
					++iter;
					continue;
				}
			}
			else {
				// Check filters
				if (iter->source) {
					// special-case - check the source filter against the second arg, the attacker
					if (id == kEventID_OnHealthDamage) {
						if ((TESObjectREFR*)arg1 != iter->source) {
							++iter;
							continue;
						}
					}
					else if (!((TESObjectREFR*)arg0 == iter->source)) {
						++iter;
						continue;
					}
				}

				if (iter->callingObj && !(callingObj == iter->callingObj)) {
					++iter;
					continue;
				}

				if (iter->object) {
					if (id == kEventID_OnMagicEffectHit) {
						EffectSetting* setting = OBLIVION_CAST(iter->object, TESForm, EffectSetting);
						if (setting && (UInt32)setting->GetEffectID() != (UInt32)(uintptr_t)arg1) {
							++iter;
							continue;
						}
					}
					else if (!(iter->object == (TESForm*)arg1)) {
						++iter;
						continue;
					}
				}
			}
			if (GetCurrentThreadId() != g_mainThreadID) {
				// avoid potential issues with invoking handlers outside of main thread by deferring event handling
				if (!iter->IsRemoved()) {
					iter->SetInUse(true);
					s_deferredCallbacks.push_back(DeferredCallback(iter, callingObj, arg0, arg1, eventInfo));
					++iter;
				}
			}
			else {
				// handle immediately
				bool bWasInUse = iter->IsInUse();
				iter->SetInUse(true);
				s_eventStack.push(eventInfo->name);
				if (iter->script) {
					ScriptToken* result = UserFunctionManager::Call(EventHandlerCaller(iter->script, eventInfo, arg0, arg1, callingObj, ignoreNull));
					// result is unused
					delete result;
				}
				else {
					iter->eventFunction(arg0,arg1, callingObj); //TODO there is no validation of parameters. Add it.
					//TODO actually restructure this entire mess.
				}

				s_eventStack.pop();
				iter->SetInUse(bWasInUse);

				// it's possible the handler decided to remove itself, so take care of that, being careful
				// not to remove a callback that is needed for deferred invocation
				if (!bWasInUse && iter->IsRemoved()) {
					iter = eventInfo->callbacks->erase(iter);
				}
				else {
					++iter;
				}

			}
		}
	}
}

void __stdcall HandleEvent(UInt32 id, void * arg0, void * arg1)
{
	// initial implementation didn't support a calling object; pass through to impl which does
	HandleEventForCallingObject(id, NULL, arg0, arg1);
}

////////////////
// public API
///////////////

std::string GetCurrentEventName()
{
	ScopedLock lock(s_criticalSection);

	return s_eventStack.empty() ? "" : s_eventStack.top();
}

bool SetHandler(const char* eventName, EventCallback& handler)
{
	ScopedLock lock(s_criticalSection);

	UInt32 id = EventIDForString (eventName);
	if (kEventID_INVALID == id)
	{
		// have to assume registering for a user-defined event which has not been used before this point
		id = s_eventInfos.size();
		s_eventInfos.push_back (new EventInfo (eventName, kEventParams_OneArray, 1));
	}

	if (id < s_eventInfos.size()) {
		EventInfo* info = s_eventInfos[id];
		// is hook installed for this event type?
		if (info->installHook) {
			if (*(info->installHook)) {
				// if this hook is used by more than one event type, prevent it being installed a second time
				(*info->installHook)();
				*(info->installHook) = NULL;
			}
			// mark event as having had its hook installed
			info->installHook = NULL;
		}

		if (!info->callbacks) {
			info->callbacks = new CallbackList();
		}
		else {
			// if an existing handler matches this one exactly, don't duplicate it
			for (CallbackList::iterator iter = info->callbacks->begin(); iter != info->callbacks->end(); ++iter) {
				if (iter->Equals(handler)) {
					// may be re-adding a previously removed handler, so clear the Removed flag
					iter->SetRemoved(false);
					return false;
				}
			}
		}
		info->callbacks->push_back(handler);
		return true;
	}
	else {
		return false; 
	}
}

bool EventHandlerExist(const char*  ev, EventCallback& handler){
	ScopedLock lock(s_criticalSection);

	UInt32 eventType = EventIDForString(ev);
	bool found = false;
	if (eventType < s_eventInfos.size() && s_eventInfos[eventType]->callbacks) {
		CallbackList* callbacks = s_eventInfos[eventType]->callbacks;
		for (CallbackList::iterator iter = callbacks->begin(); iter != callbacks->end(); ++iter ) {
			if (iter->Equals(handler)) {
				found = true;
				break;
			}
		}
	}
	return found;
}


bool RemoveHandler(const char* id, EventCallback& handler)
{
	ScopedLock lock(s_criticalSection);
	//TODO remove event type if custom and not having an handler anymore
	UInt32 eventType = EventIDForString(id);
	bool bRemovedAtLeastOne = false;
	if (eventType < s_eventInfos.size() && s_eventInfos[eventType]->callbacks) {
		CallbackList* callbacks = s_eventInfos[eventType]->callbacks;
		for (CallbackList::iterator iter = callbacks->begin(); iter != callbacks->end(); ) {
			if (iter->script == handler.script) {
				bool bMatches = true;
				if (eventType == kEventID_EventControl || eventType == kEventID_EventKey) {
					if (handler.object != (TESObjectREFR*)-1 && handler.object != iter->object) {
						bMatches = false;
					}

					if (handler.source != (TESObjectREFR*)-1 && handler.source != iter->source) {
						bMatches = false;
					}
				}
				else {
					if (eventType == kEventID_OnHealthDamage) {
						if (handler.callingObj && handler.callingObj != iter->object) {	// OnHealthDamage special-casing
							bMatches = false;
						}
					}
					else if (handler.object && handler.object != iter->object) {
						bMatches = false;
					}

					if (handler.source && handler.source != iter->source) {
						bMatches = false;
					}
				}
				if (bMatches) {
					if (iter->IsInUse()) {
						// this handler is currently active, flag it for later removal
						iter->SetRemoved(true);
						++iter;
					}
					else {
						iter = callbacks->erase(iter);
					}

					bRemovedAtLeastOne = true;
				}
				else {
					++iter;
				}
			}
			else {
				++iter;
			}
		}
	}
	
	return bRemovedAtLeastOne;
}

// the game raises events on extra lists that may not belong to a reference (inventory items)
bool TryGetReference(TESObjectREFR* refr)
{
	bool bIsRefr = false;
#ifdef _WIN32
	__try
#endif
	{
		// GameEvent derives the ref from an extra list, which may not belong to a ref at all.
		// The form map vouches for the pointer before RTTI reads its vtable: only Windows catches the fault.
		bIsRefr = refr && LookupFormByID(refr->GetFormID()) == refr && dynamic_cast<TESObjectREFR*>((TESForm*)refr) != NULL;
	}
#ifdef _WIN32
	__except(EXCEPTION_EXECUTE_HANDLER)
	{
		bIsRefr = false;
	}
#endif

	return bIsRefr;
}

static bool IsHighProcessActor(Actor* actor)
{
	return actor && dynamic_cast<HighProcess*>(actor->GetCurrentAIProcess()) != NULL;
}

void __stdcall HandleGameEvent(UInt32 eventMask, TESObjectREFR* source, TESForm* object)
{
	if (!TryGetReference(source)) {
		return;
	}

	ScopedLock lock(s_criticalSection);

	// ScriptEventList can be marked more than once per event, cheap check to prevent sending duplicate events to scripts
	if (source != s_lastObj || object != s_lastTarget || eventMask != s_lastEvent) {
		s_lastObj = source;
		s_lastEvent = eventMask;
		s_lastTarget = object;
	}
	else {
		// duplicate event, ignore it
		return;
	}

	UInt32 eventID = EventIDForMask(eventMask);
	if (eventID != kEventID_INVALID) {
		// special-case OnMagicEffectHit
		if (eventID == kEventID_OnMagicEffectHit) {
			EffectSetting* setting = OBLIVION_CAST(object, TESForm, EffectSetting);
			HandleEvent(eventID, source, setting ? (void*)(uintptr_t)setting->GetEffectID() : 0);
			// also send OnMagicEffectHit2, for OBME plugin support
			HandleEvent(kEventID_OnMagicEffectHit2, source, setting);
		}
		else if (eventID == kEventID_OnHitWith) {
			// special check for OnHitWith, since it gets called redundantly
			if (source != s_lastOnHitWithActor || object != s_lastOnHitWithWeapon) {
				s_lastOnHitWithActor = source;
				s_lastOnHitWithWeapon = object;
				HandleEvent(eventID, source, object);
			}
		}
		else if (eventID == kEventID_OnHit) {
			if (source != s_lastOnHitVictim || object != s_lastOnHitAttacker) {
				s_lastOnHitVictim = source;
				s_lastOnHitAttacker = object;
				HandleEvent(eventID, source, object);
			}
		}
		else
			HandleEvent(eventID, source, object);
	}
}

void HandleOBSEMessage(UInt32 msgID, void* data)
{
	UInt32 eventID = EventIDForMessage(msgID);
	if (eventID != kEventID_INVALID)
		HandleEvent(eventID, data, NULL);
}

bool DispatchUserDefinedEvent (const char* eventName, Script* sender, UInt32 argsArrayId, const char* senderName)
{
	ScopedLock lock(s_criticalSection);

	// does an EventInfo entry already exist for this event?
	UInt32 eventID = EventIDForString (eventName);
	if (eventID < kEventID_UserDefinedMIN) {
		_MESSAGE("User Dispatch for internal event not supported");
		return false;
	}
	if (kEventID_INVALID == eventID)
	{
		// The event isn't found, event should not be created by Dispatch but only on Set. 
		//TODO maybe defer the dispatch for unregistered events to avoid possible loss of events 
		_MESSAGE("Dispatch on unregistered event %s. Ignoring", eventName);
		return false;
	}

	// get or create args array
	if (argsArrayId == 0) //Still should be avoided to be deleted. 
		argsArrayId = g_ArrayMap.Create (kDataType_String, false, sender ?  sender->GetModIndex () : 0xFF);
	else if (!g_ArrayMap.Exists (argsArrayId) || g_ArrayMap.GetKeyType (argsArrayId) != kDataType_String)
		return false;

	// populate args array
	g_ArrayMap.SetElementString (argsArrayId, "eventName", eventName);
	if (nullptr == senderName  && sender != nullptr)
		senderName = GetNthModName(sender->GetModIndex ());
	else if (senderName == nullptr) {
		senderName = "OBSE";
	}
	g_ArrayMap.SetElementString (argsArrayId, "eventSender", senderName);

	// dispatch
	HandleEvent (eventID, (void*)(uintptr_t)argsArrayId, NULL);
	return true;
}

EventInfo::~EventInfo()
{
	if (callbacks) {
		delete callbacks;
		callbacks = NULL;
	}
}

void Tick()
{
	ScopedLock lock(s_criticalSection);

	// handle deferred events, Verify used or not used?
	if (s_deferredCallbacks.size()) {
		std::list< std::list<DeferredCallback>::iterator > s_removedCallbacks;

		std::list<DeferredCallback>::iterator iter = s_deferredCallbacks.begin();
		while (iter != s_deferredCallbacks.end()) {
			if (!iter->iterator->IsRemoved()) {
				s_eventStack.push(iter->eventInfo->name);
				if (iter->iterator->script) {
					ScriptToken* result = UserFunctionManager::Call(
						EventHandlerCaller(iter->iterator->script, iter->eventInfo, iter->arg0, iter->arg1, iter->callingObj));
					// result is unused
					delete result;
				}
				else {
					iter->iterator->eventFunction(iter->arg0, iter->arg1, iter->callingObj); //TODO param validation
				}
				s_eventStack.pop();

				if (iter->iterator->IsRemoved()) {
					s_removedCallbacks.push_back(iter);
					++iter;
				}
				else {
					iter = s_deferredCallbacks.erase(iter);
				}
			}
		}

		// get rid of any handlers removed during processing above
		while (s_removedCallbacks.size()) {
			(*s_removedCallbacks.begin())->eventInfo->callbacks->erase(iter->iterator);
			s_removedCallbacks.pop_front();
		}

		s_deferredCallbacks.clear();
	}


	// cleanup temporary hook data
	for (MaxBreathOverrideMapT::iterator itr = s_MaxSwimmingBreathOverrideMap.begin(); itr != s_MaxSwimmingBreathOverrideMap.end();)
	{
		if (!IsHighProcessActor(dynamic_cast<Actor*>(LookupFormByID(itr->first))) && itr->first != 0x14)
			itr = s_MaxSwimmingBreathOverrideMap.erase(itr);						// remove the actor from the map if not in high process
		else
			itr++;
	}

	for (ActorSwimmingBreathMapT::iterator itr = s_ActorSwimmingBreathMap.begin(); itr != s_ActorSwimmingBreathMap.end();)
	{
		if (!IsHighProcessActor(dynamic_cast<Actor*>(LookupFormByID(itr->first))) && itr->first != 0x14)
			itr = s_ActorSwimmingBreathMap.erase(itr);
		else
			itr++;
	}

	s_lastObj = NULL;
	s_lastTarget = NULL;
	s_lastEvent = NULL;
	s_lastOnHitWithActor = NULL;
	s_lastOnHitWithWeapon = NULL;
	s_lastOnHitVictim = NULL;
	s_lastOnHitAttacker = NULL;
}

void Init()
{
#define EVENT_INFO(name, params, hookInstaller) s_eventInfos.push_back (new EventInfo (name, params, params ? sizeof(params) : 0, hookInstaller));

	EVENT_INFO("onhit", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onhitwith", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onmagiceffecthit", kEventParams_GameMGEFEvent, &s_MainEventHook)
	EVENT_INFO("onactorequip", kEventParams_GameEvent, &s_ActorEquipHook)
	EVENT_INFO("ondeath", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onmurder", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onknockout", kEventParams_OneRef, &s_MainEventHook)
	EVENT_INFO("onactorunequip", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onalarm trespass", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onalarm steal", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onalarm attack", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onalarm pickpocket", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onalarm murder", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onpackagechange", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onpackagestart", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onpackagedone", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onstartcombat", kEventParams_GameEvent, &s_MainEventHook)
	EVENT_INFO("onmagiceffecthit2", kEventParams_GameEvent, &s_MainEventHook)

	EVENT_INFO("onactivate", kEventParams_GameEvent, &s_ActivateHook)
	EVENT_INFO("onvampirefeed", NULL, &s_VampireHook)
	EVENT_INFO("onskillup", kEventParams_OneInteger, &s_SkillUpHook)
	EVENT_INFO("onscriptedskillup", kEventParams_TwoIntegers, &s_ModPCSHook)
	EVENT_INFO("onmapmarkeradd", kEventParams_OneRef, &s_MapMarkerHook)
	EVENT_INFO("onspellcast", kEventParams_GameEvent, &s_SpellScrollHook)
	EVENT_INFO("onscrollcast", kEventParams_GameEvent, &s_SpellScrollHook)
	EVENT_INFO("onfallimpact", kEventParams_OneRef, &s_FallImpactHook)
	EVENT_INFO("onactordrop", kEventParams_GameEvent, NULL)
	EVENT_INFO("ondrinkpotion", kEventParams_GameEvent, &s_DrinkHook)
	EVENT_INFO("oneatingredient", kEventParams_GameEvent, &s_EatIngredHook)
	EVENT_INFO("onnewgame", NULL, NULL)
	EVENT_INFO("onhealthdamage", kEventParams_OneFloat_OneRef, &s_HealthDamageHook)
	EVENT_INFO("onsoultrap", kEventParams_GameEvent, &s_SoulTrapHook)
	EVENT_INFO("onraceselectioncomplete", NULL, &s_OnRaceSelectionCompleteHook)

	EVENT_INFO("onattack", kEventParams_OneRef, &s_MeleeAttackHook)
	EVENT_INFO("onrelease", kEventParams_OneRef, &s_MeleeReleaseHook)
	EVENT_INFO("onbowattack", kEventParams_OneRef, &s_BowAttackHook)
	EVENT_INFO("onbowarrowattach", kEventParams_OneRef, &s_BowReleaseHook)	// undocumented, not hugely useful
	EVENT_INFO("onblock", kEventParams_OneRef, &s_BlockHook)
	EVENT_INFO("onrecoil", kEventParams_OneRef, &s_RecoilHook)
	EVENT_INFO("onstagger", kEventParams_OneRef, &s_StaggerHook)
	EVENT_INFO("ondodge", kEventParams_OneRef, &s_DodgeHook)

	EVENT_INFO("onenchant", kEventParams_OneRef, NULL)
	EVENT_INFO("oncreatespell", kEventParams_OneRef, NULL)
	EVENT_INFO("oncreatepotion", kEventParams_OneRef_OneInt, NULL)

	EVENT_INFO("onquestcomplete", kEventParams_OneRef, &s_OnQuestCompleteHook)
	EVENT_INFO("onmagiccast", kEventParams_GameEvent, &s_OnMagicCastHook)
	EVENT_INFO("onmagicapply", kEventParams_GameEvent, &s_OnMagicApplyHook)
	EVENT_INFO("onwatersurface", kEventParams_OneRef, &s_OnWaterDiveSurfaceHook)
	EVENT_INFO("onwaterdive", kEventParams_OneRef, &s_OnWaterDiveSurfaceHook)

	EVENT_INFO("loadgame", kEventParams_OneString, NULL)
	EVENT_INFO("savegame", kEventParams_OneString, NULL)
	EVENT_INFO("exitgame", NULL, NULL)
	EVENT_INFO("mainmenu", NULL, NULL)
	EVENT_INFO("qqq", NULL, NULL)
	EVENT_INFO("postloadgame", kEventParams_OneInteger, NULL)
	EVENT_INFO("saveini", kEventParams_OneInteger, &s_IniHook)
	EVENT_INFO("OnKeyEvent", kEventParams_TwoIntegers, nullptr)
	EVENT_INFO("OnControlEvent", kEventParams_TwoIntegers, nullptr)
	ASSERT (kEventID_InternalMAX == s_eventInfos.size());

#undef EVENT_INFO
}


};	// namespace

// The game's event calls (OBSE/Hooks.h), in place of OBSE's patches.

// offset of the extra list inside a reference: the game raises events on extra lists, OBSE took the owner from it
static ptrdiff_t s_extraListOffset = -1;

void OBSEHooks::GameEvent(UInt32 eventMask, ExtraDataList* extra, TESForm* target)
{
	if (!extra)
		return;
	if (s_extraListOffset < 0)
	{
		if (!pPlayer)
			return;
		s_extraListOffset = (char*)pPlayer->GetExtra() - (char*)(TESObjectREFR*)pPlayer;
	}
	// no handler for the event: skip the owner lookup (SetActionFlag runs often)
	auto hasHandlers = [](UInt32 id) {
		return id < EventManager::s_eventInfos.size() && EventManager::s_eventInfos[id]->callbacks && !EventManager::s_eventInfos[id]->callbacks->empty();
	};
	UInt32 id = EventManager::EventIDForMask(eventMask);
	if (!hasHandlers(id) && !(id == EventManager::kEventID_OnMagicEffectHit && hasHandlers(EventManager::kEventID_OnMagicEffectHit2)))
		return;
	TESObjectREFR* source = (TESObjectREFR*)((char*)extra - s_extraListOffset);
	// OnActorEquip comes from here as OnEquip; OBSE's equip hook filtered repeats (HandleEventFilter)
	EventManager::HandleGameEvent(eventMask, source, target);
}

void OBSEHooks::Activate(TESObjectREFR* activated, TESObjectREFR* activator)
{
	EventManager::HandleGameEvent(EventManager::kEventMask_OnActivate, activated, activator);
}

void OBSEHooks::SkillUp(UInt32 actorValue)
{
	EventManager::HandleEvent(EventManager::kEventID_OnSkillUp, (void*)(uintptr_t)actorValue, NULL);
}

void OBSEHooks::ScriptedSkillUp(UInt32 actorValue, SInt32 amount)
{
	EventManager::HandleEvent(EventManager::kEventID_OnScriptedSkillUp, (void*)(uintptr_t)actorValue, (void*)(intptr_t)amount);
}

void OBSEHooks::QuestComplete(TESForm* quest)
{
	EventManager::HandleEvent(EventManager::kEventID_OnQuestComplete, quest, NULL);
}

namespace PluginAPI {
	bool DispatchEvent(const char* eventName, const char* sender, UInt32 arrayId) {
		if (EventManager::s_eventInfos.empty()) return false;
		return EventManager::DispatchUserDefinedEvent(eventName, nullptr, arrayId, sender);
	}
	/*
		If you want to register an handler for a native event, register the event info with  RegisterEventNative before calling this or registering the event in scripts
	*/
	bool RegisterEvent(const char* eventName, EventManager::EventFunc func, void* arg0 , void* arg1, TESObjectREFR* refr) {
		if (EventManager::s_eventInfos.empty()) return false;
		if (eventName== nullptr || func == nullptr) return false;
		EventManager::EventCallback event(func, (TESObjectREFR*)arg0, (TESObjectREFR*)arg1, refr);
		return  EventManager::SetHandler(eventName, event);
	}
	bool UnRegisterEvent(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr) { 
		if (EventManager::s_eventInfos.empty()) return false;
		if (eventName == nullptr || func == nullptr) return false;
		EventManager::EventCallback event(func, (TESObjectREFR*)arg0, (TESObjectREFR*)arg1, refr);
		return  EventManager::RemoveHandler(eventName, event);
	}
	bool IsEventRegistered(const char* eventName, EventManager::EventFunc func, void* arg0, void* arg1, TESObjectREFR* refr) {
		if (EventManager::s_eventInfos.empty()) return false;
		if (eventName == nullptr || func == nullptr) return false;
		EventManager::EventCallback event(func, (TESObjectREFR*)arg0, (TESObjectREFR*)arg1, refr);
		return  EventManager::EventHandlerExist(eventName, event);

	}
	
	HandleEventFunc  GetHandleGameEventFuncAddress() {
		return EventManager::HandleGameEvent;
	}

	bool RegisterEventNative(PluginEventInfo* info) {
		if (EventManager::s_eventInfos.empty()) return false;
		EventManager::EventInfo* event = new EventManager::EventInfo(info->name, info->paramTypes, info->numParams, &info->installer);
		EventManager::s_eventInfos.push_back(event);
		return true;
	}
}

// ---- event sources added for the native port (OBSE's EventManager hooks)

#include "OBSE/Access.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/GamePlayFormulas.h"

static void* FloatArg(float f)
{
	void* p = NULL;
	memcpy(&p, &f, sizeof(f));
	return p;
}

void OBSEHooks::VampireFeed()
{
	EventManager::HandleEvent(EventManager::kEventID_OnVampireFeed, NULL, NULL);
}

void OBSEHooks::MapMarkerAdd(TESObjectREFR* marker)
{
	EventManager::HandleEvent(EventManager::kEventID_OnMapMarkerAdd, marker, NULL);
}

void OBSEHooks::SpellCast(Actor* caster)
{
	MagicItem* item = caster ? caster->GetCurrentSpell() : NULL;
	TESForm* itemForm = item ? dynamic_cast<TESForm*>(item) : NULL;
	if (itemForm) {
		UInt32 eventID = dynamic_cast<EnchantmentItem*>(item) ? EventManager::kEventID_OnScrollCast : EventManager::kEventID_OnSpellCast;
		EventManager::HandleEvent(eventID, (TESObjectREFR*)caster, itemForm);
	}
}

void OBSEHooks::FallImpact(Actor* actor)
{
	EventManager::HandleEvent(EventManager::kEventID_OnFallImpact, (TESObjectREFR*)actor, NULL);
}

void OBSEHooks::DrinkPotion(Actor* actor, TESForm* potion)
{
	EventManager::HandleEvent(EventManager::kEventID_OnDrinkPotion, (TESObjectREFR*)actor, potion);
}

void OBSEHooks::EatIngredient(Actor* actor, TESForm* ingredient)
{
	EventManager::HandleEvent(EventManager::kEventID_OnEatIngredient, (TESObjectREFR*)actor, ingredient);
}

void OBSEHooks::HealthDamage(Actor* actor, Actor* attacker, float damage)
{
	EventManager::HandleEventForCallingObject(EventManager::kEventID_OnHealthDamage, (TESObjectREFR*)actor, FloatArg(damage), (TESObjectREFR*)attacker);
}

void OBSEHooks::ActionChange(Actor* actor, SInt32 action)
{
	// the events cover ANIM_ACTION_ATTACK through ANIM_ACTION_DODGE in order
	if (action < ANIM_ACTION_ATTACK || action > ANIM_ACTION_DODGE || !(EventManager::s_registeredActions & (1 << action)))
		return;
	EventManager::HandleEvent(EventManager::kEventID_OnMeleeAttack + (action - ANIM_ACTION_ATTACK), (TESObjectREFR*)actor, NULL);
}

// soul gem most recently filled by ItemChange::SetSoul
static ItemChange* s_lastSoulGemEntry = NULL;
static ExtraDataList* s_lastSoulGemExtra = NULL;

void OBSEHooks::SoulGemFilled(ItemChange* entry, ExtraDataList* extra)
{
	s_lastSoulGemEntry = entry;
	s_lastSoulGemExtra = extra;
}

void OBSEHooks::SoulTrap(Actor* trapped)
{
	// temp ref for the player's newly filled gem, valid for this frame
	TESObjectREFR* gem = NULL;
	if (s_lastSoulGemEntry && pPlayer) {
		InventoryReference::Data data(InvUtil::EntryType(s_lastSoulGemEntry), s_lastSoulGemEntry, s_lastSoulGemExtra);
		gem = InventoryReference::CreateInventoryRef(pPlayer, data, false)->GetRef();
	}
	s_lastSoulGemEntry = NULL;
	s_lastSoulGemExtra = NULL;
	EventManager::HandleEvent(EventManager::kEventID_OnSoulTrap, (TESObjectREFR*)trapped, gem);
}

void OBSEHooks::SaveIni(bool written)
{
	// the ini is also written at exit, when no script can run
	if (!appMain || OBSEAccess::Main_bQuitGame(appMain))
		return;
	EventManager::HandleEvent(EventManager::kEventID_SaveIni, (void*)(uintptr_t)(written ? 1 : 0), NULL);
}

void OBSEHooks::RaceSelectionComplete()
{
	EventManager::HandleEvent(EventManager::kEventID_OnRaceSelectionComplete, NULL, NULL);
}

static TESObjectREFR* CasterRef(MagicCaster* caster)
{
	if (!caster)
		return NULL;
	TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(caster);
	return ref ? ref : caster->GetCasterStatsObject();
}

static TESObjectREFR* TargetRef(MagicTarget* target)
{
	if (!target)
		return NULL;
	TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(target);
	return ref ? ref : target->GetTargetStatsObject();
}

void OBSEHooks::MagicCast(MagicCaster* caster, MagicItem* spell, MagicTarget* target)
{
	TESForm* form = spell ? dynamic_cast<TESForm*>(spell) : NULL;
	if (form)
		EventManager::HandleEventForCallingObject(EventManager::kEventID_OnMagicCast, CasterRef(caster), form, TargetRef(target));
}

void OBSEHooks::MagicApply(MagicTarget* target, MagicCaster* caster, MagicItem* spell)
{
	TESForm* form = spell ? dynamic_cast<TESForm*>(spell) : NULL;
	if (form)
		EventManager::HandleEventForCallingObject(EventManager::kEventID_OnMagicApply, TargetRef(target), form, CasterRef(caster));
}

float __stdcall EventManager::GetActorMaxSwimBreath(Actor* actor)
{
	MaxBreathOverrideMapT::iterator it = s_MaxSwimmingBreathOverrideMap.find(actor->GetFormID());
	if (it != s_MaxSwimmingBreathOverrideMap.end())
		return it->second;
	return GamePlayFormulas::SwimBreathTime((SInt32)actor->GetActorValue(ActorValue::ENDURANCE));
}

float OBSEHooks::MaxSwimBreath(Actor* actor, float vanilla)
{
	if (EventManager::s_MaxSwimmingBreathOverrideMap.empty())
		return vanilla;
	auto it = EventManager::s_MaxSwimmingBreathOverrideMap.find(actor->GetFormID());
	return it != EventManager::s_MaxSwimmingBreathOverrideMap.end() ? it->second : vanilla;
}

SInt32 OBSEHooks::SwimBreath(Actor* actor, bool canBreathe, bool isUnderWater, float& maxBreath)
{
	using namespace EventManager;
	if (!s_swimBreathHooked)
		return kSwimBreath_Vanilla;
	auto it = s_ActorSwimmingBreathMap.find(actor->GetFormID());
	// events only once the actor's previous state is known
	if (it != s_ActorSwimmingBreathMap.end() && (it->second & kActorSwimBreath_IsUnderWater) != (UInt32)isUnderWater)
		HandleEvent(kEventID_OnWaterSurface + (isUnderWater ? 1 : 0), (TESObjectREFR*)actor, NULL);
	UInt32& state = s_ActorSwimmingBreathMap[actor->GetFormID()];
	state = (state & ~kActorSwimBreath_IsUnderWater) | (isUnderWater ? 1 : 0);

	SInt32 mode;
	if (actor == pPlayer && PlayerCharacter::IsGodMode())
		mode = kSwimBreath_CanBreathe;
	else if (state > 1) {
		switch (state & ~kActorSwimBreath_IsUnderWater) {
			case kActorSwimBreath_CanBreath:	mode = kSwimBreath_CanBreathe; break;
			case kActorSwimBreath_NoBreath:		mode = kSwimBreath_NoBreath; break;
			case kActorSwimBreath_NoTick:		mode = kSwimBreath_NoTick; break;
			case kActorSwimBreath_SkipBreath:	mode = kSwimBreath_Skip; break;
			case kActorSwimBreath_SkipBreath2:	mode = kSwimBreath_SkipMenu; break;
			default:							mode = canBreathe ? kSwimBreath_CanBreathe : kSwimBreath_NoBreath; break;
		}
	}
	else
		mode = canBreathe ? kSwimBreath_CanBreathe : kSwimBreath_NoBreath;
	// handlers may have changed the max breath
	maxBreath = MaxSwimBreath(actor, GamePlayFormulas::SwimBreathTime((SInt32)actor->GetActorValue(ActorValue::ENDURANCE)));
	return mode;
}

void OBSEHooks::ItemCreated(UInt32 kind, TESForm* form, bool isNew)
{
	switch (kind) {
		case kCreated_Enchanted:
			g_LastEnchantedItem = form;
			EventManager::HandleEvent(EventManager::kEventID_OnEnchant, form, NULL);
			break;
		case kCreated_Spell:
			g_LastCreatedSpell = form;
			EventManager::HandleEvent(EventManager::kEventID_OnCreateSpell, form, NULL);
			break;
		case kCreated_Potion:
			g_LastCreatedPotion = form;
			if (isNew)
				g_LastUniqueCreatedPotion = form;
			EventManager::HandleEvent(EventManager::kEventID_OnCreatePotion, form, (void*)(uintptr_t)(isNew ? 1 : 0));
			break;
	}
}
