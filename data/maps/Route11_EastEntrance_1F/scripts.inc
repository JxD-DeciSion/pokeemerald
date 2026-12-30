Route11_EastEntrance_1F_MapScripts::
	.byte 0

Route11_EastEntrance_1F_EventScript_TopGuard::
	msgbox Route11_EastEntrance_1F_Text_ManInLavenderRatesNames, MSGBOX_NPC
	end

Route11_EastEntrance_1F_EventScript_BottomGuard::
	msgbox Route11_EastEntrance_1F_Text_RockTunnelToReachLavender, MSGBOX_NPC
	end

Route11_EastEntrance_1F_EventScript_RoadClosed::
	lockall
	msgbox Route11_EastEntrance_1F_Text_Route12Closed, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_PLAYER, Route11_EastEntrance_1F_Movement_RoadClosed
	releaseall
	end

Route11_EastEntrance_1F_Movement_RoadClosed:
	walk_left
	step_end

Route11_EastEntrance_1F_Text_ManInLavenderRatesNames:
	.string "Don't you think it's hard to think\n"
	.string "up good names for POKéMON?\p"
	.string "Especially if you've caught a\n"
	.string "whole bunch?\p"
	.string "In LAVENDER TOWN, there's a man\n"
	.string "who rates POKéMON nicknames.\p"
	.string "He can even help you rename your\n"
	.string "POKéMON, too.$"

Route11_EastEntrance_1F_Text_RockTunnelToReachLavender:
	.string "If you're aiming to reach LAVENDER\n"
	.string "TOWN, take ROCK TUNNEL.\p"
	.string "You can get to ROCK TUNNEL from\n"
	.string "CERULEAN CITY.$"

Route11_EastEntrance_1F_Text_Route12Closed:
	.string "Hold it there!\n"
	.string "ROUTE 12 is closed.\p"
	.string "A sleeping POKéMON is blocking the\n"
	.string "whole road!$"
