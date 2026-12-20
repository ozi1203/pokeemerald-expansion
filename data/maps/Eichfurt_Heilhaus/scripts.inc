Eichfurt_Heilhaus_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Eichfurt_Heilhaus_Ankunft
	.byte 0

Eichfurt_Heilhaus_Heal::
	lock
	faceplayer
	msgbox Eichfurt_Heilhaus_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Eichfurt_Heilhaus_Text_Los, MSGBOX_DEFAULT
	release
	end

Eichfurt_Heilhaus_Ankunft::
	setrespawn HEAL_LOCATION_TAL_EICHFURT_HEILHAUS
	end

Eichfurt_Heilhaus_Hint::
	msgbox Eichfurt_Heilhaus_Text_Hint, MSGBOX_NPC
	end

Eichfurt_Heilhaus_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Eichfurt_Heilhaus_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"

Eichfurt_Heilhaus_Text_Hint:
	.string "Am blauen Bildschirm\n"
	.string "rechts kannst du dein Team\p"
	.string "wechseln.$"
