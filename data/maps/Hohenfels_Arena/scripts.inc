Hohenfels_Arena_MapScripts::
	.byte 0

Hohenfels_Arena_KIM::
	trainerbattle_single TRAINER_TAL_KIM, Hohenfels_Arena_Text_KIMStart, Hohenfels_Arena_Text_KIMEnd
	msgbox Hohenfels_Arena_Text_KIMAfter, MSGBOX_AUTOCLOSE
	end

Hohenfels_Arena_OLE::
	trainerbattle_single TRAINER_TAL_OLE, Hohenfels_Arena_Text_OLEStart, Hohenfels_Arena_Text_OLEEnd
	msgbox Hohenfels_Arena_Text_OLEAfter, MSGBOX_AUTOCLOSE
	end

Hohenfels_Arena_Regeln::
	msgbox Hohenfels_Arena_Text_Regeln, MSGBOX_NPC
	end

Hohenfels_Arena_Klang0::
	playse SE_NOTE_C
	goto_if_ge VAR_TAL_CHIMES, 3, Hohenfels_Arena_Offen
	goto_if_not_defeated TRAINER_TAL_KIM, Hohenfels_Arena_Warte
	goto_if_not_defeated TRAINER_TAL_OLE, Hohenfels_Arena_Warte
	goto_if_ne VAR_TAL_CHIMES, 0, Hohenfels_Arena_Falsch
	addvar VAR_TAL_CHIMES, 1
	goto_if_eq VAR_TAL_CHIMES, 3, Hohenfels_Arena_Folge
	msgbox Hohenfels_Arena_Text_Klang0, MSGBOX_SIGN
	end

Hohenfels_Arena_Klang1::
	playse SE_NOTE_C_HIGH
	goto_if_ge VAR_TAL_CHIMES, 3, Hohenfels_Arena_Offen
	goto_if_not_defeated TRAINER_TAL_KIM, Hohenfels_Arena_Warte
	goto_if_not_defeated TRAINER_TAL_OLE, Hohenfels_Arena_Warte
	goto_if_ne VAR_TAL_CHIMES, 2, Hohenfels_Arena_Falsch
	addvar VAR_TAL_CHIMES, 1
	goto_if_eq VAR_TAL_CHIMES, 3, Hohenfels_Arena_Folge
	msgbox Hohenfels_Arena_Text_Klang1, MSGBOX_SIGN
	end

Hohenfels_Arena_Klang2::
	playse SE_NOTE_G
	goto_if_ge VAR_TAL_CHIMES, 3, Hohenfels_Arena_Offen
	goto_if_not_defeated TRAINER_TAL_KIM, Hohenfels_Arena_Warte
	goto_if_not_defeated TRAINER_TAL_OLE, Hohenfels_Arena_Warte
	goto_if_ne VAR_TAL_CHIMES, 1, Hohenfels_Arena_Falsch
	addvar VAR_TAL_CHIMES, 1
	goto_if_eq VAR_TAL_CHIMES, 3, Hohenfels_Arena_Folge
	msgbox Hohenfels_Arena_Text_Klang2, MSGBOX_SIGN
	end

Hohenfels_Arena_Offen::
	msgbox Hohenfels_Arena_Text_Offen, MSGBOX_SIGN
	end

Hohenfels_Arena_Warte::
	msgbox Hohenfels_Arena_Text_Warte, MSGBOX_SIGN
	end

Hohenfels_Arena_Falsch::
	setvar VAR_TAL_CHIMES, 0
	msgbox Hohenfels_Arena_Text_Falsch, MSGBOX_SIGN
	end

Hohenfels_Arena_Folge::
	playse SE_SUCCESS
	msgbox Hohenfels_Arena_Text_Folge, MSGBOX_SIGN
	end

Hohenfels_Arena_Mira::
	goto_if_set FLAG_BADGE01_GET, Hohenfels_Arena_Nachher
	goto_if_lt VAR_TAL_CHIMES, 3, Hohenfels_Arena_Leise
	goto_if_defeated TRAINER_TAL_MIRA, Hohenfels_Arena_Sieg
	trainerbattle_single TRAINER_TAL_MIRA, Hohenfels_Arena_Text_Start, Hohenfels_Arena_Text_Sieg, Hohenfels_Arena_Sieg, NO_MUSIC
	goto Hohenfels_Arena_Sieg
Hohenfels_Arena_Leise:
	msgbox Hohenfels_Arena_Text_Leise, MSGBOX_NPC
	end
Hohenfels_Arena_Essen:
	msgbox Hohenfels_Arena_Text_Besuch, MSGBOX_NPC
	end
Hohenfels_Arena_Nachher:
	goto_if_set FLAG_BADGE02_GET, Hohenfels_Arena_Essen
	msgbox Hohenfels_Arena_Text_Nachher, MSGBOX_NPC
	end

Hohenfels_Arena_Sieg::
	lockall
	setflag FLAG_BADGE01_GET
	special HealPlayerParty
	message Hohenfels_Arena_Text_Orden
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	msgbox Hohenfels_Arena_Text_Praegung, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	delay 32
	fadescreenswapbuffers FADE_FROM_BLACK
	playse SE_NOTE_C
	delay 20
	playse SE_NOTE_G
	delay 20
	playse SE_NOTE_C_HIGH
	msgbox Hohenfels_Arena_Text_Schluss, MSGBOX_DEFAULT
	setvar VAR_TAL_JOURNAL, 1
	msgbox Hohenfels_Arena_Text_Ende, MSGBOX_DEFAULT
	releaseall
	end

Hohenfels_Arena_Text_KIMStart:
	.string "Wir gießen hier jede\n"
	.string "Glocke von Hand. Auch die\p"
	.string "da oben.$"

Hohenfels_Arena_Text_KIMEnd:
	.string "Der Ton stimmt!$"

Hohenfels_Arena_Text_KIMAfter:
	.string "Merk dir den Anfang. Erst\n"
	.string "die linke Glocke.$"

Hohenfels_Arena_Text_OLEStart:
	.string "Mira hat mir sieben\n"
	.string "Versuche gegeben. Du\p"
	.string "kriegst so viele du\n"
	.string "brauchst.$"

Hohenfels_Arena_Text_OLEEnd:
	.string "Das ging schneller als bei\n"
	.string "mir.$"

Hohenfels_Arena_Text_OLEAfter:
	.string "Zum Schluss die Mitte. Den\n"
	.string "Rest hörst du selbst.$"

Hohenfels_Arena_Text_Regeln:
	.string "Kim und Ole prüfen dich.\n"
	.string "Sprich nach dem Kampf noch\p"
	.string "einmal mit ihnen.\p"
	.string "Dann bringst du die drei\n"
	.string "Glocken über den Schaltern\p"
	.string "zum Klingen. Die\n"
	.string "Reihenfolge zählt.$"

Hohenfels_Arena_Text_Klang0:
	.string "Die erste Glocke schwingt.$"

Hohenfels_Arena_Text_Klang1:
	.string "Die zweite Glocke stimmt\n"
	.string "ein.$"

Hohenfels_Arena_Text_Klang2:
	.string "Die zweite Glocke stimmt\n"
	.string "ein.$"

Hohenfels_Arena_Text_Offen:
	.string "Die drei Glocken schwingen\n"
	.string "im Einklang.$"

Hohenfels_Arena_Text_Warte:
	.string "Zuerst müssen dich beide\n"
	.string "Lehrlinge prüfen.$"

Hohenfels_Arena_Text_Falsch:
	.string "Der Ton bricht ab. Noch\n"
	.string "einmal von vorn.$"

Hohenfels_Arena_Text_Folge:
	.string "Der Dreiklang steht. Mira\n"
	.string "legt den Hammer aus der\p"
	.string "Hand.$"

Hohenfels_Arena_Text_Start:
	.string "Mira Voss. Gib mir noch\n"
	.string "einen Moment, die Form ist\p"
	.string "heiß.\p"
	.string "So. Zeig mir mal, was du\n"
	.string "machst, wenn dein erster\p"
	.string "Plan schiefgeht.$"

Hohenfels_Arena_Text_Sieg:
	.string "Ha! Da hab ich mich auf\n"
	.string "den nächsten Schlag\p"
	.string "verlassen. Gut gesehen.$"

Hohenfels_Arena_Text_Leise:
	.string "Hörst du, was fehlt? Frag\n"
	.string "meine beiden Lehrlinge.\p"
	.string "Die drei Schalter liegen\n"
	.string "zwischen euch und mir.$"

Hohenfels_Arena_Text_Nachher:
	.string "Wenn du Nela siehst, sag\n"
	.string "ihr, ich bringe den neuen\p"
	.string "Klöppel selbst vorbei.\n"
	.string "Diesmal höre ich erst zu.$"

Hohenfels_Arena_Text_Orden:
	.string "Du erhältst den Klangorden\n"
	.string "von Hohenfels!$"

Hohenfels_Arena_Text_Praegung:
	.string "Dreh den Klangorden um. In\n"
	.string "die Kerbe passt genau ein\p"
	.string "Name.\p"
	.string "Ich hab damals den von\n"
	.string "meinem ersten Partner\p"
	.string "eingeritzt. Schief, aber\n"
	.string "lesbar.$"

Hohenfels_Arena_Text_Schluss:
	.string "Kennst du das Signal? Drei\n"
	.string "Töne für die Schleusen in\p"
	.string "Eichfurt.\p"
	.string "Nela hat mir geschrieben,\n"
	.string "ich soll die Glocke\p"
	.string "stilllegen. Sie meint, sie\n"
	.string "lockt die Kleinen ans Rad.\p"
	.string "Der Ton kommt aber auch,\n"
	.string "wenn hier keiner arbeitet.\p"
	.string "Hier, nimm das alte\n"
	.string "Notenblatt.$"

Hohenfels_Arena_Text_Ende:
	.string "Zeig das Blatt deinem\n"
	.string "Freund im Archiv. Das Haus\p"
	.string "mit dem grünen Dach, links\n"
	.string "am Brunnen.$"


Hohenfels_Arena_Text_Besuch:
	.string "Ich hab sie ja wirklich\n"
	.string "lange warten lassen.\p"
	.string "Aber weißt du, was heute\n"
	.string "auf meinem Tisch lag? Ein\p"
	.string "einzelnes Paddel.\p"
	.string "Nela meint, jetzt schaff\n"
	.string "ich es sogar gegen die\p"
	.string "Strömung zu ihr.$"
