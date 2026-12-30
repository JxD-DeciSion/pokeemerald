UndergroundPath_SouthEntrance_MapScripts::
	.byte 0

UndergroundPath_SouthEntrance_EventScript_Woman::
	msgbox UndergroundPath_SouthEntrance_Text_PeopleLoseThingsInTheDarkness, MSGBOX_NPC
	end

UndergroundPath_SouthEntrance_EventScript_PathClosed::
	lockall
	msgbox UndergroundPath_SouthEntrance_Text_PathClosed, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_PLAYER, UndergroundPath_SouthEntrance_Movement_PathClosed
	releaseall
	end

UndergroundPath_SouthEntrance_Movement_PathClosed:
	walk_down
	step_end

UndergroundPath_SouthEntrance_Text_PeopleLoseThingsInTheDarkness:
	.string "People often lose things in the\n"
	.string "darkness of the UNDERGROUND PATH.$"

UndergroundPath_SouthEntrance_Text_PathClosed:
	.string "A sign says, “The UNDERGROUND PATH\n"
	.string "is closed for repairs.”$"
