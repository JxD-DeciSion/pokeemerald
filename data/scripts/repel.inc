EventScript_RepelWoreOff::
	callnative Comfort_FindNextRepel
	goto_if_ne VAR_0x8004, ITEM_NONE, EventScript_RepelUseAnother
	msgbox Text_RepelWoreOff, MSGBOX_SIGN
	end

EventScript_RepelUseAnother:
	lockall
	bufferitemname STR_VAR_1, VAR_0x8004
	msgbox Text_RepelUseAnother, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, EventScript_RepelEnd
	callnative Comfort_UseNextRepel
	playse SE_REPEL
	waitse
EventScript_RepelEnd:
	releaseall
	end

Text_RepelWoreOff:
	.string "REPEL's effect wore off…$"

Text_RepelUseAnother:
	.string "REPEL's effect wore off…\n"
	.string "Use another {STR_VAR_1}?$"
