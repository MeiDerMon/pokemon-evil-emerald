PetalburgCanopy_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, PetalburgCanopy_OnResume
	.byte 0

PetalburgCanopy_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, PetalburgCanopy_EventScript_TryRemoveStatic
	end

PetalburgCanopy_EventScript_TryRemoveStatic::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_GASTLY
	return

PetalburgCanopy_Static::
	lock
	faceplayer
	playse SE_PIN
	applymovement LOCALID_GASTLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_GASTLY, Common_Movement_Delay48
	waitmovement 0
	waitse
	playmoncry SPECIES_GASTLY, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_GASTLY, 10, ITEM_GENGARITE
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Common_EventScript_RemoveStaticPokemon
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Common_EventScript_RemoveStaticPokemon
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Common_EventScript_RemoveStaticPokemon
	release
	end
