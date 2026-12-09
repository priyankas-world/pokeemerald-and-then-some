BattleFrontier_OutsideWest_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_OutsideWest_OnTransition
	.byte 0

BattleFrontier_OutsideWest_Frlg_EventScript_FerryAttendant::
	lock
	faceplayer
	msgbox BattleFrontier_OutsideWest_Text_MayISeeYourTicket, MSGBOX_DEFAULT
	checkitem ITEM_SS_TICKET
	goto_if_eq VAR_RESULT, FALSE, BattleFrontier_OutsideWest_Frlg_EventScript_NoSSTicket
	message BattleFrontier_OutsideWest_Frlg_Text_WhereWouldYouLikeToGo
	waitmessage
	setvar VAR_0x8004, SEAGALLOP_NAVEL_ROCK
	multichoice 20, 8, MULTI_SEAGALLOP_VERMILION, FALSE
	switch VAR_RESULT
	case 0, EventScript_SailToVermilionCity
	case 1, EventScript_CancelSail
	case MULTI_B_PRESSED, EventScript_CancelSail
	end

BattleFrontier_OutsideWest_Frlg_EventScript_NoSSTicket::
	msgbox BattleFrontier_OutsideWest_Frlg_Text_MustHaveTicketToBoard, MSGBOX_DEFAULT
	release
	end

BattleFrontier_OutsideWest_Frlg_Text_MustHaveTicketToBoard:
	.string "{COLOR DARK_GRAY}{PLAYER} doesn't have the TICKET…\p"
	.string "{COLOR RED}I'm terribly sorry.\p"
	.string "You must have a TICKET to board\n"
	.string "the ferry.$"

BattleFrontier_OutsideWest_Frlg_Text_WhereWouldYouLikeToGo:
	.string "{COLOR DARK_GRAY}{PLAYER} flashed the TICKET.\p"
	.string "{COLOR RED}Perfect! That's all you need!\p"
	.string "And where would you like to go?$"
