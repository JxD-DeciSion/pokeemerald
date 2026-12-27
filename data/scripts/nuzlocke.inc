EventScript_NuzlockeReplaced::
	lockall
	playse SE_PC_LOGIN
	msgbox Text_NuzlockeReplaced, MSGBOX_DEFAULT
	releaseall
	end

EventScript_NuzlockeLost::
	lockall
	msgbox Text_NuzlockeLost, MSGBOX_DEFAULT
	releaseall
	end

Text_NuzlockeReplaced:
	.string "None of your POKéMON can battle.\p"
	.string "{STR_VAR_1} came from your BOXES\n"
	.string "to join you!$"

Text_NuzlockeLost:
	.string "You have no POKéMON left that can\n"
	.string "battle. Your NUZLOCKE is over…\p"
	.string "Your POKéMON have recovered. From now\n"
	.string "on, you play without its rules.$"
