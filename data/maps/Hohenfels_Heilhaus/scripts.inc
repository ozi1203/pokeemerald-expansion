Hohenfels_Heilhaus_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hohenfels_Heilhaus_Ankunft
	.byte 0

Hohenfels_Heilhaus_Heal::
	lock
	faceplayer
	msgbox Hohenfels_Heilhaus_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Hohenfels_Heilhaus_Text_Los, MSGBOX_DEFAULT
	release
	end

Hohenfels_Heilhaus_Ankunft::
	setrespawn HEAL_LOCATION_TAL_HOHENFELS_HEILHAUS
	end

Hohenfels_Heilhaus_Hint::
	msgbox Hohenfels_Heilhaus_Text_Hint, MSGBOX_NPC
	end

Hohenfels_Heilhaus_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Hohenfels_Heilhaus_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"

Hohenfels_Heilhaus_Text_Hint:
	.string "Am blauen Bildschirm\n"
	.string "rechts kannst du dein Team\p"
	.string "wechseln.$"
