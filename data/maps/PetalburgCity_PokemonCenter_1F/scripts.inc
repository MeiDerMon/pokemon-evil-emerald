PetalburgCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

PetalburgCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_PETALBURG_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

PetalburgCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_PETALBURG_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_FatMan::
	msgbox PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Woman::
	lock
	faceplayer
	msgbox PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, IsStarterInParty
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo::
	call_if_eq VAR_STARTER_MON, 0, PetalburgCity_PokemonCenter_1F_EventScript_SayAronType
	call_if_eq VAR_STARTER_MON, 1, PetalburgCity_PokemonCenter_1F_EventScript_SayWeedleType
	call_if_eq VAR_STARTER_MON, 2, PetalburgCity_PokemonCenter_1F_EventScript_SayRaltsType
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayAronType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_AronIsSteelType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayWeedleType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_WeedleIsBugType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayRaltsType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_RaltsIsPsychicType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem:
	.string "That PC-based POKéMON Storage\n"
	.string "System…\p"
	.string "Whoever made it must be some kind\n"
	.string "of a scientific wizard!$"

PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP:
	.string "When my POKéMON ate an\n"
	.string "ORAN BERRY, it regained HP!$"

PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon:
	.string "There are many types of POKéMON.\p"
	.string "All types have their strengths and\n"
	.string "weaknesses against other types.\p"
	.string "Depending on the types of POKéMON,\n"
	.string "a battle could be easy or hard.$"

PetalburgCity_PokemonCenter_1F_Text_AronIsSteelType:
	.string "For example, your ARON\n"
	.string "is a STEEL and ROCK type.\p"
	.string "It's strong against the ICE and\n"
	.string "FAIRY types.\p"
	.string "But, it's weak against FIGHTING-\n"
	.string "and GROUND-type POKéMON.$"

PetalburgCity_PokemonCenter_1F_Text_WeedleIsBugType:
	.string "For example, your WEEDLE\n"
	.string "is a BUG and FIGHTING type.\p"
	.string "It's strong against the ROCK and\n"
	.string "STEEL types.\p"
	.string "But, it's weak against FLYING-type\n"
	.string "POKéMON.$"

PetalburgCity_PokemonCenter_1F_Text_RaltsIsPsychicType:
	.string "For example, your RALTS\n"
	.string "is a PSYCHIC and FAIRY type.\p"
	.string "It's strong against the FIGHTING\n"
	.string "and DRAGON types.\p"
	.string "But, it's weak against STEEL-type\n"
	.string "and GHOST-type POKéMON.$"

