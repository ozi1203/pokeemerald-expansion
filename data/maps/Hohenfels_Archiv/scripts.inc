Hohenfels_Archiv_MapScripts::
	.byte 0

Hohenfels_Archiv_Freund::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Hohenfels_Archiv_Nachher
	goto_if_ge VAR_TAL_JOURNAL, 2, Hohenfels_Archiv_Weg
	goto_if_unset FLAG_BADGE01_GET, Hohenfels_Archiv_Vor
	msgbox Hohenfels_Archiv_Text_Rand, MSGBOX_DEFAULT
	playse SE_NOTE_G
	delay 20
	goto_if_eq VAR_TAL_RELIC, 0, Hohenfels_Archiv_Neu
	msgbox Hohenfels_Archiv_Text_Auge, MSGBOX_DEFAULT
Hohenfels_Archiv_Neu:
	msgbox Hohenfels_Archiv_Text_SpurNeu, MSGBOX_DEFAULT
	setvar VAR_TAL_JOURNAL, 2
	setflag FLAG_UNUSED_0x269
	release
	end
Hohenfels_Archiv_Vor:
	msgbox Hohenfels_Archiv_Text_Vorher, MSGBOX_DEFAULT
	release
	end
Hohenfels_Archiv_Weg:
	msgbox Hohenfels_Archiv_Text_Weg, MSGBOX_DEFAULT
	release
	end
Hohenfels_Archiv_Nachher:
	msgbox Hohenfels_Archiv_Text_Da, MSGBOX_DEFAULT
	release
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
	.string "Ein Ordner mit 999 Seiten.\n"
	.string "Auf dem Rücken steht:\p"
	.string "Kurze Zusammenfassung.$"

Hohenfels_Archiv_Text_Rand:
	.string "Du hast gewonnen! Zeig mal\n"
	.string "her. Warte, mit der\p"
	.string "anderen Hand halte ich die\n"
	.string "Seite fest.\p"
	.string "Das Notenblatt passt genau\n"
	.string "in die Lücke. Siehst du\p"
	.string "den blassen Strich?$"

Hohenfels_Archiv_Text_Auge:
	.string "Und dieses Auge am Rand.\n"
	.string "Genau wie am Baum im\p"
	.string "Quellwald. Heb das Blatt\n"
	.string "gut auf!$"

Hohenfels_Archiv_Text_SpurNeu:
	.string "Das ist ein Wasserlauf.\n"
	.string "Unter den Gleisen. Der\p"
	.string "sollte seit vierzig Jahren\n"
	.string "zugeschüttet sein.\p"
	.string "Ich meld uns am Nordtor\n"
	.string "an. Dann treffen wir uns\p"
	.string "am Wehr vor Eichfurt. Du\n"
	.string "nimmst den Schieferweg.$"

Hohenfels_Archiv_Text_Weg:
	.string "Links an der Arena vorbei,\n"
	.string "dann nach Norden. Ich\p"
	.string "bring die Zeichnung mit.$"

Hohenfels_Archiv_Text_Da:
	.string "Die sechs Seiten waren nie\n"
	.string "weg. Die Leute hatten sie\p"
	.string "bei der Arbeit dabei. Wie\n"
	.string "wir.$"
