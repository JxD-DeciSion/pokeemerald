DiglettsCave_NorthEntrance_MapScripts::
	.byte 0

DiglettsCave_NorthEntrance_EventScript_Hiker::
	msgbox DiglettsCave_NorthEntrance_RockTunnelPitchBlack, MSGBOX_NPC
	end

DiglettsCave_NorthEntrance_EventScript_ExitClosed::
	lockall
	msgbox DiglettsCave_NorthEntrance_Text_ExitClosed, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_PLAYER, DiglettsCave_NorthEntrance_Movement_ExitClosed
	releaseall
	end

DiglettsCave_NorthEntrance_Movement_ExitClosed:
	walk_up
	step_end

DiglettsCave_NorthEntrance_RockTunnelPitchBlack:
	.string "I went inside ROCK TUNNEL, but it's\n"
	.string "pitch-black and scary in there.\p"
	.string "If I could get a POKéMON to use\n"
	.string "FLASH and light it up…$"

DiglettsCave_NorthEntrance_Text_ExitClosed:
	.string "The exit to ROUTE 2 is boarded up.$"
