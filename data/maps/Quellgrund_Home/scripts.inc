Quellgrund_Home_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Quellgrund_Home_Ankunft
	.byte 0

Quellgrund_Home_Ankunft::
	setrespawn HEAL_LOCATION_TAL_QUELLGRUND_HOME
	end

Quellgrund_Home_Mama::
	goto_if_set FLAG_SYS_POKEMON_GET, Quellgrund_Home_Rast
	msgbox Quellgrund_Home_Text_Frueh, MSGBOX_NPC
	end

Quellgrund_Home_Rast::
	lock
	faceplayer
	msgbox Quellgrund_Home_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Quellgrund_Home_Text_Los, MSGBOX_DEFAULT
	release
	end

Quellgrund_Home_Text_Frueh:
	.string "Den ersten Stein habe ich\n"
	.string "noch für Hagel gehalten.\p"
	.string "Sag ihm bitte, dass wir\n"
	.string "eine Klingel haben.$"

Quellgrund_Home_Text_Bank:
	.string "Den Beutel kannst du hier\n"
	.string "lassen. Ich schau mal nach\p"
	.string "deinem Team.\p"
	.string "Und du setzt dich jetzt\n"
	.string "erst mal hin.$"

Quellgrund_Home_Text_Los:
	.string "Die sind schon wieder an\n"
	.string "der Tür. Nimm dir noch ein\p"
	.string "Brot mit!$"
