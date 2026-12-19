Hohenfels_Archiv_MapScripts::
	.byte 0

Hohenfels_Archiv_Freund::
	goto_if_set FLAG_BADGE01_GET, Hohenfels_Archiv_Nachher
	msgbox Hohenfels_Archiv_Text_Vorher, MSGBOX_NPC
	end
Hohenfels_Archiv_Nachher:
	msgbox Hohenfels_Archiv_Text_Spur, MSGBOX_NPC
	end

Hohenfels_Archiv_Ordner::
	msgbox Hohenfels_Archiv_Text_Ordner, MSGBOX_SIGN
	end

Hohenfels_Archiv_Text_Vorher:
	.string "Die Aufzeichnungen reichen\n"
	.string "hundert Winter zurück.\p"
	.string "Jemand hat sechs Seiten\n"
	.string "herausgetrennt.\p"
	.string "Du hast heute eine Arena\n"
	.string "vor dir. Ich habe noch elf\p"
	.string "Regale.$"

Hohenfels_Archiv_Text_Spur:
	.string "Ich habe deine Karte ans\n"
	.string "Fenster gehalten. Unter\p"
	.string "den Noten ist eine zweite\n"
	.string "Linie.\p"
	.string "Sie führt über die Grenze.$"

Hohenfels_Archiv_Text_Ordner:
	.string "Ein Ordner mit 34.725\n"
	.string "Einträgen. Auf dem Rücken\p"
	.string "steht: Kleiner Testimport.$"
