Route6_NorthEntrance_MapScripts::
	.byte 0

Route6_NorthEntrance_EventScript_Guard::
	msgbox Route6_NorthEntrance_Text_HiHowsItGoing, MSGBOX_NPC
	end

Route6_NorthEntrance_EventScript_RoadClosed::
	lockall
	msgbox Route6_NorthEntrance_Text_ThirstyOnGuardDuty, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_PLAYER, Route6_NorthEntrance_Movement_RoadClosed
	releaseall
	end

Route6_NorthEntrance_Movement_RoadClosed:
	walk_down
	step_end

Route6_NorthEntrance_Text_HiHowsItGoing:
	.string "Hi, how's it going?$"

Route6_NorthEntrance_Text_ThirstyOnGuardDuty:
	.string "I'm on guard duty.\n"
	.string "Gee, I'm thirsty, though!\p"
	.string "Oh, wait there, the road's closed.$"
