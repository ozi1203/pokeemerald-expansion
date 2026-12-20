Muehlsteg_Haus_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Muehlsteg_Haus_Ankunft
	.byte 0

Muehlsteg_Haus_Heal::
	lock
	faceplayer
	msgbox Muehlsteg_Haus_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Muehlsteg_Haus_Text_Los, MSGBOX_DEFAULT
	release
	end

Muehlsteg_Haus_Ankunft::
	setrespawn HEAL_LOCATION_TAL_MUEHLSTEG_HAUS
	end

Muehlsteg_Haus_Hint::
	msgbox Muehlsteg_Haus_Text_Hint, MSGBOX_NPC
	end

Muehlsteg_Haus_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Muehlsteg_Haus_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"

Muehlsteg_Haus_Text_Hint:
	.string "Am blauen Bildschirm\n"
	.string "rechts kannst du dein Team\p"
	.string "wechseln.$"
