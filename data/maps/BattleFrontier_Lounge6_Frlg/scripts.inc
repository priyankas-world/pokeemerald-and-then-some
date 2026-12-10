BattleFrontier_Lounge6_Frlg_MapScripts::
	.byte 0

BattleFrontier_Lounge6_Frlg_EventScript_Trader::
	lock
	faceplayer
	ingame_trade INGAME_TRADE_SKITTY, BattleFrontier_Lounge6_Text_WouldYouLikeToTrade, BattleFrontier_Lounge6_EventScript_DeclineTrade, BattleFrontier_Lounge6_EventScript_NotRequestedMon, BattleFrontier_Lounge6_Text_PromiseIllBeGoodToIt
	release
	end

BattleFrontier_Lounge6_Frlg_EventScript_TradeCompleted::
	msgbox BattleFrontier_Lounge6_Frlg_Text_MeowthSoMuchCuterThanImagined, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge6_Frlg_Text_MeowthSoMuchCuterThanImagined:
	.string "Giggle!\n"
	.string "A MEOWTH is so much cuter than I had\l"
	.string "imagined. I'm delighted!$"
