OldaleTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleTown_OnTransition
	.byte 0

OldaleTown_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	setflag FLAG_VISITED_OLDALE_TOWN
	call_if_unset FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_BlockWestEntrance
	call_if_unset FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_MoveMartEmployee
	call_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_SetOldaleState
	end

@ This script seems pointless because nothing uses VAR_OLDALE_TOWN_STATE
OldaleTown_EventScript_SetOldaleState::
	setvar VAR_OLDALE_TOWN_STATE, 1
	return

OldaleTown_EventScript_BlockWestEntrance::
	setobjectxyperm LOCALID_FOOTPRINTS_MAN, 1, 11
	setobjectmovementtype LOCALID_FOOTPRINTS_MAN, MOVEMENT_TYPE_FACE_LEFT
	return

OldaleTown_EventScript_MoveMartEmployee::
	setobjectxyperm LOCALID_OLDALE_MART_EMPLOYEE, 13, 14
	setobjectmovementtype LOCALID_OLDALE_MART_EMPLOYEE, MOVEMENT_TYPE_FACE_DOWN
	return

OldaleTown_EventScript_TownSign::
	msgbox OldaleTown_Text_TownSign, MSGBOX_SIGN
	end

OldaleTown_EventScript_Girl::
	msgbox OldaleTown_Text_SavingMyProgress, MSGBOX_NPC
	end

OldaleTown_EventScript_MartEmployee::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_ExplainPotion
	goto_if_set FLAG_TEMP_1, OldaleTown_EventScript_ExplainPotion
	setflag FLAG_TEMP_1
	playbgm MUS_FOLLOW_ME, FALSE
	msgbox OldaleTown_Text_IWorkAtPokemonMart, MSGBOX_DEFAULT
	closemessage
	switch VAR_FACING
	case DIR_SOUTH, OldaleTown_EventScript_GoToMartSouth
	case DIR_NORTH, OldaleTown_EventScript_GoToMartNorth
	case DIR_EAST, OldaleTown_EventScript_GoToMartEast
	end

OldaleTown_EventScript_GoToMartSouth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeSouth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerSouth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartNorth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeNorth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerNorth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartEast::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerEast
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeEast
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_ExplainPokemonMart::
	msgbox OldaleTown_Text_ThisIsAPokemonMart, MSGBOX_DEFAULT
	giveitem ITEM_POTION
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_BagIsFull
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_POTION_OLDALE
	fadedefaultbgm
	release
	end

OldaleTown_EventScript_ExplainPotion::
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

OldaleTown_Movement_EmployeeEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeSouth:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_Unknown1:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerEast:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerSouth:
	delay_16
	delay_16
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_Unknown2:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_EventScript_NuzlockeMan::
	lock
	faceplayer
	goto_if_set FLAG_NUZLOCKE, OldaleTown_EventScript_NuzlockeActive
	goto_if_set FLAG_NUZLOCKE_DECLINED, OldaleTown_EventScript_NuzlockeDeclined
	msgbox OldaleTown_Text_NuzlockeOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_NuzlockeAskDecline
	goto_if_unset FLAG_NUZLOCKE_TRACKED, OldaleTown_EventScript_NuzlockeUntracked
	goto_if_set FLAG_NUZLOCKE_BROKEN_WHITEOUT, OldaleTown_EventScript_NuzlockeBrokenWhiteout
	goto_if_set FLAG_NUZLOCKE_BROKEN_FAINT, OldaleTown_EventScript_NuzlockeBrokenFaint
	goto_if_set FLAG_NUZLOCKE_BROKEN_CATCH, OldaleTown_EventScript_NuzlockeBrokenCatch
	msgbox OldaleTown_Text_NuzlockeConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_NuzlockeLater
	checkitemspace ITEM_POKE_BALL, 50
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_NuzlockeBagFull
	setflag FLAG_NUZLOCKE
	playfanfare MUS_OBTAIN_BADGE
	message OldaleTown_Text_NuzlockeActivated
	waitmessage
	waitfanfare
	msgbox OldaleTown_Text_NuzlockeGifts, MSGBOX_DEFAULT
	giveitem ITEM_N_CANDY
	call_if_unset FLAG_FIRST_CENTER, OldaleTown_EventScript_NuzlockeGiveGRepel @ Else the nurse already gave it
	giveitem ITEM_POKE_BALL, 50
	call OldaleTown_EventScript_NuzlockeGiveBerries
	goto OldaleTown_EventScript_NuzlockeActive
	end

OldaleTown_EventScript_NuzlockeGiveGRepel::
	giveitem ITEM_G_REPEL
	return

@ One message for all of them, giveitem would show two boxes per berry
OldaleTown_EventScript_NuzlockeGiveBerries::
	additem ITEM_CHERI_BERRY, 99
	additem ITEM_CHESTO_BERRY, 99
	additem ITEM_PECHA_BERRY, 99
	additem ITEM_RAWST_BERRY, 99
	additem ITEM_ASPEAR_BERRY, 99
	additem ITEM_LEPPA_BERRY, 99
	additem ITEM_ORAN_BERRY, 99
	additem ITEM_PERSIM_BERRY, 99
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Text_NuzlockeBerries
	waitfanfare
	waitmessage
	waitbuttonpress
	return

OldaleTown_EventScript_NuzlockeActive::
	msgbox OldaleTown_Text_NuzlockeActive, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_NuzlockeAskDecline::
	msgbox OldaleTown_Text_NuzlockeAskDecline, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_NuzlockeLater
	setflag FLAG_NUZLOCKE_DECLINED
	goto OldaleTown_EventScript_NuzlockeDeclined
	end

OldaleTown_EventScript_NuzlockeDeclined::
	msgbox OldaleTown_Text_NuzlockeDeclined, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_NuzlockeLater::
	msgbox OldaleTown_Text_NuzlockeLater, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_NuzlockeBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_NuzlockeUntracked::
	msgbox OldaleTown_Text_NuzlockeUntracked, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_NuzlockeBrokenWhiteout::
	msgbox OldaleTown_Text_NuzlockeBrokenWhiteout, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_NuzlockeCheckFailed
	end

OldaleTown_EventScript_NuzlockeBrokenFaint::
	msgbox OldaleTown_Text_NuzlockeBrokenFaint, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_NuzlockeCheckFailed
	end

OldaleTown_EventScript_NuzlockeBrokenCatch::
	msgbox OldaleTown_Text_NuzlockeBrokenCatch, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_NuzlockeCheckFailed
	end

OldaleTown_EventScript_NuzlockeCheckFailed::
	msgbox OldaleTown_Text_NuzlockeCheckFailed, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_FootprintsMan::
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_NotBlockingPath
	msgbox OldaleTown_Text_DiscoveredFootprints, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

OldaleTown_EventScript_BlockedPath::
	lockall
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerStepBack
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_BackUp
	waitmovement 0
	msgbox OldaleTown_Text_WaitDontComeInHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_ReturnToOriginalPosition
	waitmovement 0
	releaseall
	end

OldaleTown_EventScript_NotBlockingPath::
	msgbox OldaleTown_Text_FinishedSketchingFootprints, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Rival::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_0x8009, 0
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger1::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger2::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger3::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_ShowRivalMessage::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, FEMALE, OldaleTown_EventScript_ShowBrendanMessage
	end

OldaleTown_EventScript_ShowMayMessage::
	msgbox OldaleTown_Text_MayLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_ShowBrendanMessage::
	msgbox OldaleTown_Text_BrendanLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_RivalFinish::
	closemessage
	call_if_eq VAR_0x8009, 0, OldaleTown_EventScript_DoExitMovement1
	call_if_eq VAR_0x8009, 1, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	removeobject LOCALID_OLDALE_RIVAL
	setvar VAR_OLDALE_RIVAL_STATE, 2
	setflag FLAG_HIDE_OLDALE_TOWN_RIVAL
	releaseall
	end

OldaleTown_EventScript_DoExitMovement1::
	goto_if_ne VAR_FACING, DIR_SOUTH, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_EventScript_DoExitMovement2::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_WatchRivalExit
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer2:
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer3:
	face_left
	step_end

OldaleTown_Movement_RivalExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OldaleTown_Movement_WatchRivalExit:
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerStepBack:
	delay_8
	walk_right
	step_end

OldaleTown_Movement_BackUp:
	walk_fast_up
	walk_in_place_faster_left
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

OldaleTown_Movement_ReturnToOriginalPosition:
	walk_down
	walk_left
	step_end

OldaleTown_Text_SavingMyProgress:
	.string "I want to take a rest, so I'm saving my\n"
	.string "progress.$"

OldaleTown_Text_IWorkAtPokemonMart:
	.string "Hi!\n"
	.string "I work at a POKéMON MART.\p"
	.string "Can I get you to come with me?$"

OldaleTown_Text_ThisIsAPokemonMart:
	.string "This is a POKéMON MART.\n"
	.string "Just look for our blue roof.\p"
	.string "We sell a variety of goods including\n"
	.string "POKé BALLS for catching POKéMON.\p"
	.string "Here, I'd like you to have this as\n"
	.string "a promotional item.$"

OldaleTown_Text_PotionExplanation:
	.string "A POTION can be used anytime, so it's\n"
	.string "even more useful than a POKéMON CENTER\l"
	.string "in certain situations.$"

OldaleTown_Text_NuzlockeOffer:
	.string "Ah, a young TRAINER with a bright\n"
	.string "look in the eyes.\p"
	.string "I walked all of HOENN once, when my\n"
	.string "beard was still black.\p"
	.string "Back then, some of us took an old vow.\n"
	.string "We called it the NUZLOCKE.\p"
	.string "In each place, only one POKéMON from\n"
	.string "your first battle may join you.\p"
	.string "And a POKéMON that faints has fought\n"
	.string "its last battle. You let it rest.\p"
	.string "It is a hard road. But no TRAINER ever\n"
	.string "loved a team more than we did.\p"
	.string "Will you take the NUZLOCKE vow?$"

OldaleTown_Text_NuzlockeConfirm:
	.string "Let me look at you and your POKéMON…\p"
	.string "Yes. You have walked with care so far,\n"
	.string "as if you knew the vow already.\p"
	.string "But the places where you have battled\n"
	.string "wild POKéMON are behind you now.\p"
	.string "They will not offer you a partner\n"
	.string "again.\p"
	.string "A vow is not a coat you can take off.\n"
	.string "Once spoken, it holds to the end.\p"
	.string "Do you give me your word?$"

OldaleTown_Text_NuzlockeActivated:
	.string "{PLAYER} took the NUZLOCKE vow!$"

OldaleTown_Text_NuzlockeGifts:
	.string "Then you do not walk alone. These\n"
	.string "served me well on my own journey.$"

OldaleTown_Text_NuzlockeBerries:
	.string "Obtained 99 each of the CHERI, CHESTO,\n"
	.string "PECHA, RAWST, ASPEAR, LEPPA, ORAN\l"
	.string "and PERSIM BERRIES!$"

OldaleTown_Text_NuzlockeActive:
	.string "I lost dear friends on my journey.\n"
	.string "I still remember every name.\p"
	.string "Take good care of yours, {PLAYER}.$"

OldaleTown_Text_NuzlockeAskDecline:
	.string "I see. It is no shame to say no.\p"
	.string "But I ask a TRAINER only once. Shall\n"
	.string "I never speak of the vow again?$"

OldaleTown_Text_NuzlockeDeclined:
	.string "Then travel with a light heart,\n"
	.string "{PLAYER}.\p"
	.string "HOENN is harsh enough without an old\n"
	.string "man's vow.$"

OldaleTown_Text_NuzlockeLater:
	.string "Take your time. I am here every day,\n"
	.string "rain or shine.\p"
	.string "But walk as if you had already given\n"
	.string "your word. I will be able to tell.$"

OldaleTown_Text_NuzlockeUntracked:
	.string "Hm… You were already on the road\n"
	.string "before I came to this town.\p"
	.string "I cannot tell how you have walked, and\n"
	.string "the vow allows no guesses.\p"
	.string "It can only be taken on a brand-new\n"
	.string "journey.$"

OldaleTown_Text_NuzlockeBrokenWhiteout:
	.string "Hm… I see it in your POKéMON's eyes.\n"
	.string "Your whole team has fallen before.$"

OldaleTown_Text_NuzlockeBrokenFaint:
	.string "Hm… One of your POKéMON fainted, and\n"
	.string "yet you sent it into battle again.$"

OldaleTown_Text_NuzlockeBrokenCatch:
	.string "Hm… Two of your POKéMON carry the\n"
	.string "scent of the same place.\p"
	.string "The vow allows only one.$"

OldaleTown_Text_NuzlockeCheckFailed:
	.string "I do not blame you. But the vow must\n"
	.string "be kept from the very first step.\p"
	.string "It can only be taken on a brand-new\n"
	.string "journey.$"

OldaleTown_Text_WaitDontComeInHere:
	.string "Aaaaah! Wait!\n"
	.string "Please don't come in here.\p"
	.string "I just discovered the footprints of\n"
	.string "a rare POKéMON!\p"
	.string "Wait until I finish sketching\n"
	.string "them, okay?$"

OldaleTown_Text_DiscoveredFootprints:
	.string "I just discovered the footprints of\n"
	.string "a rare POKéMON!\p"
	.string "Wait until I finish sketching\n"
	.string "them, okay?$"

OldaleTown_Text_FinishedSketchingFootprints:
	.string "I finished sketching the footprints of\n"
	.string "a rare POKéMON.\p"
	.string "But it turns out they were only my\n"
	.string "own footprints…$"

OldaleTown_Text_MayLetsGoBack:
	.string "MAY: {PLAYER}{KUN}!\n"
	.string "Over here!\l"
	.string "Let's hurry home!$"

OldaleTown_Text_BrendanLetsGoBack:
	.string "BRENDAN: I'm heading back to my dad's\n"
	.string "LAB now.\l"
	.string "{PLAYER}, you should hustle back, too.$"

OldaleTown_Text_TownSign:
	.string "OLDALE TOWN\n"
	.string "“Where things start off scarce.”$"

