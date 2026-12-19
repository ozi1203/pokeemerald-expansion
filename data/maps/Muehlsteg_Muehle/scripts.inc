Muehlsteg_Muehle_MapScripts::
	.byte 0

Muehlsteg_Muehle_Brief::
	lock
	faceplayer
	goto_if_eq VAR_TAL_LETTER, 2, Muehlsteg_Muehle_Dank
	goto_if_eq VAR_TAL_LETTER, 1, Muehlsteg_Muehle_Band
	msgbox Muehlsteg_Muehle_Text_Suche, MSGBOX_DEFAULT
	release
	end
Muehlsteg_Muehle_Band:
	msgbox Muehlsteg_Muehle_Text_Post, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 2
	goto_if_eq VAR_RESULT, FALSE, Muehlsteg_Muehle_End
	setvar VAR_TAL_LETTER, 2
Muehlsteg_Muehle_Dank:
	msgbox Muehlsteg_Muehle_Text_Dank, MSGBOX_DEFAULT
Muehlsteg_Muehle_End:
	release
	end

Muehlsteg_Muehle_Brot::
	msgbox Muehlsteg_Muehle_Text_Brot, MSGBOX_NPC
	end

Muehlsteg_Muehle_Text_Suche:
	.string "Meine Tochter bindet immer\n"
	.string "ein blaues Band um ihre\p"
	.string "Briefe. Der letzte ist im\n"
	.string "Süden am zweiten Steg\p"
	.string "verloren gegangen.\p"
	.string "In einer Kiste westlich\n"
	.string "vom Weg, sagt der Bote.$"

Muehlsteg_Muehle_Text_Post:
	.string "Diese Schrift würde ich\n"
	.string "überall erkennen.\p"
	.string "Sie kommt nach Hause! Sag,\n"
	.string "hast du noch Platz in\p"
	.string "deinem Rucksack?$"

Muehlsteg_Muehle_Text_Dank:
	.string "Ich muss das Gästezimmer\n"
	.string "lüften. Und den Ofen\p"
	.string "anheizen. Und... ach, komm\n"
	.string "her!$"

Muehlsteg_Muehle_Text_Brot:
	.string "Alle reden von den Glocken\n"
	.string "in Hohenfels. Für mich\p"
	.string "klingt die Mühle besser.$"
