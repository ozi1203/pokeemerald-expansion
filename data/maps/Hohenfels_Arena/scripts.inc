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
Hohenfels_Arena_Nachher:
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
	fadescreen 1
	delay 32
	fadescreen 0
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
	.string "Hier in der Gießerei gibt\n"
	.string "es drei Glocken. Sprich\p"
	.string "mit Kim und Ole und\n"
	.string "besiege sie beide.\p"
	.string "Sie verraten dir, in\n"
	.string "welcher Reihenfolge du die\p"
	.string "drei Schalter an der\n"
	.string "Querstrebe drücken musst.$"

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
	.string "Wenn ich den Hammer\n"
	.string "absetze, höre ich, wo das\p"
	.string "Metall nachgibt. Dafür\n"
	.string "muss ich leise sein.\p"
	.string "Mal hören, wie du kämpfst.$"

Hohenfels_Arena_Text_Sieg:
	.string "Ich habe den letzten\n"
	.string "Schlag kommen sehen. Nur\p"
	.string "zu spät.$"

Hohenfels_Arena_Text_Leise:
	.string "Hörst du, was fehlt? Frag\n"
	.string "meine beiden Lehrlinge.\p"
	.string "Die drei Schalter liegen\n"
	.string "zwischen euch und mir.$"

Hohenfels_Arena_Text_Nachher:
	.string "Du darfst jederzeit\n"
	.string "wiederkommen. Nächstes Mal\p"
	.string "zeige ich dir, wie man so\n"
	.string "einen Orden gießt.$"

Hohenfels_Arena_Text_Orden:
	.string "Du erhältst den Klangorden\n"
	.string "von Hohenfels!$"

Hohenfels_Arena_Text_Praegung:
	.string "Dreh ihn um. Die Kerbe da\n"
	.string "lasse ich immer frei.\p"
	.string "Wenn du weißt, wem du den\n"
	.string "ersten Sieg verdankst,\p"
	.string "ritze den Namen ein.$"

Hohenfels_Arena_Text_Schluss:
	.string "Mira zieht eine vergilbte\n"
	.string "Karte aus ihrer Schürze.\p"
	.string "Wacholder hat dich\n"
	.string "geschickt, oder? Gib das\p"
	.string "deinem Freund im Archiv.\p"
	.string "Es ist die Melodie der\n"
	.string "alten Glocke. Unten steht\p"
	.string "ein Datum. Der Sommer, in\n"
	.string "dem der Bach versiegte.$"

Hohenfels_Arena_Text_Ende:
	.string "KAPITEL 1\p"
	.string "Was der Bach behält\p"
	.string "Ende des ersten Kapitels.\n"
	.string "Du kannst im Tal bleiben\p"
	.string "und weiterspielen.$"
