RusturfRavine_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, RusturfRavine_OnResume
	.byte 0

RusturfRavine_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, RusturfRavine_EventScript_TryRemoveStatic
	end

RusturfRavine_EventScript_TryRemoveStatic::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_MAGBY
	removeobject LOCALID_ELEKID
	return

RusturfRavine_Static::
	lockall
	applymovement LOCALID_MAGBY, Common_Movement_FacePlayer
	applymovement LOCALID_ELEKID, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAGBY, Common_Movement_ExclamationMark
	applymovement LOCALID_ELEKID, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAGBY, Common_Movement_Delay48
	applymovement LOCALID_ELEKID, Common_Movement_Delay48
	waitmovement 0
	waitse
	playmoncry SPECIES_MAGBY, CRY_MODE_ENCOUNTER
	playmoncry SPECIES_ELEKID, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_MAGBY, 13, ITEM_MAGMARIZER, SPECIES_ELEKID, 13, ITEM_ELECTIRIZER
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, RusturfRavine_EventScript_RemoveStatic
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, RusturfRavine_EventScript_RemoveStatic
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, RusturfRavine_EventScript_RemoveStatic
	releaseall
	end

RusturfRavine_EventScript_RemoveStatic::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MAGBY
	removeobject LOCALID_ELEKID
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

@ No battle yet: DESIGN.md allows no static without a partner except Gastly, and this ledge has no way in.
RusturfRavine_Static_Late::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
	waitmoncry
	release
	end
