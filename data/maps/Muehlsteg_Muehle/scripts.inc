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
	lock
	faceplayer
	goto_if_set FLAG_UNUSED_0x268, Muehlsteg_Muehle_Rad
	msgbox Muehlsteg_Muehle_Text_Ohr, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Muehlsteg_Muehle_Bleib
	playse SE_SWITCH
	delay 30
	setvar VAR_TAL_MILL, 1
	msgbox Muehlsteg_Muehle_Text_Dreh, MSGBOX_DEFAULT
	goto Muehlsteg_Muehle_Los
Muehlsteg_Muehle_Bleib:
	setvar VAR_TAL_MILL, 2
	msgbox Muehlsteg_Muehle_Text_Ruhe, MSGBOX_DEFAULT
	delay 50
	msgbox Muehlsteg_Muehle_Text_Warten, MSGBOX_DEFAULT
Muehlsteg_Muehle_Los:
	playse SE_PUDDLE
	setflag FLAG_UNUSED_0x268
	msgbox Muehlsteg_Muehle_Text_Nord, MSGBOX_DEFAULT
	release
	end
Muehlsteg_Muehle_Rad:
	goto_if_set FLAG_BADGE02_GET, Muehlsteg_Muehle_Back
	msgbox Muehlsteg_Muehle_Text_Rad, MSGBOX_DEFAULT
	release
	end
Muehlsteg_Muehle_Back:
	msgbox Muehlsteg_Muehle_Text_Back, MSGBOX_DEFAULT
	release
	end


Muehlsteg_Muehle_Text_Suche:
	.string "Meine Tochter bindet immer\n"
	.string "ein blaues Band um ihre\p"
	.string "Briefe. Der letzte ging am\n"
	.string "zweiten Steg verloren.\p"
	.string "Der Bote hat ihn in eine\n"
	.string "Kiste westlich vom Bach\p"
	.string "gelegt.$"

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

Muehlsteg_Muehle_Text_Ohr:
	.string "Pst. Hörst du das? Ich\n"
	.string "dachte erst, die Achse\p"
	.string "quietscht.\p"
	.string "Da sitzen zwei Kleine\n"
	.string "zwischen den Schaufeln.\p"
	.string "Das Große kommt immer\n"
	.string "wieder zurück.\p"
	.string "Soll ich das Rad rückwärts\n"
	.string "drehen? Mit deiner Hilfe\p"
	.string "geht das.$"

Muehlsteg_Muehle_Text_Dreh:
	.string "Nur ein Stück. Stopp!\p"
	.string "Zwei nasse Nasen tauchen\n"
	.string "auf. Unter der Tür zieht\p"
	.string "sich eine Spur bis zum\n"
	.string "Bach.$"

Muehlsteg_Muehle_Text_Ruhe:
	.string "Warten? Meinst du, es holt\n"
	.string "sie allein?\p"
	.string "Du setzt dich auf einen\n"
	.string "Mehlsack. Erst nach einer\p"
	.string "Weile wird das Piepsen\n"
	.string "lauter.$"

Muehlsteg_Muehle_Text_Warten:
	.string "Da! Das Große hebt eins\n"
	.string "nach dem anderen an Land.\p"
	.string "Sogar der Bäcker hält die\n"
	.string "Luft an.$"

Muehlsteg_Muehle_Text_Nord:
	.string "Danke. Ich geh das Rad\n"
	.string "sichern. Der Weg zum\p"
	.string "Windgrat ist wieder frei.\p"
	.string "Wenn du in Hohenfels bist,\n"
	.string "frag mal nach dem Wehr. Wo\p"
	.string "ist unser Wasser hin?$"

Muehlsteg_Muehle_Text_Rad:
	.string "Beim ersten Mal hab ich\n"
	.string "die Bremse rausgenommen.\p"
	.string "Das mach ich kein zweites\n"
	.string "Mal.$"

Muehlsteg_Muehle_Text_Back:
	.string "Riechst du das? Seit\n"
	.string "gestern läuft das Rad\p"
	.string "wieder. Das erste Brot ist\n"
	.string "für euch.$"
