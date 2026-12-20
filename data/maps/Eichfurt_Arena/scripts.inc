Eichfurt_Arena_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Eichfurt_Arena_Pegel
	.byte 0

Eichfurt_Arena_Lehre::
	msgbox Eichfurt_Arena_Text_Lehre, MSGBOX_NPC
	end

Eichfurt_Arena_KAI::
	trainerbattle_single TRAINER_TAL_KAI, Eichfurt_Arena_Text_KAIHallo, Eichfurt_Arena_Text_KAISieg
	msgbox Eichfurt_Arena_Text_KAITipp, MSGBOX_AUTOCLOSE
	end

Eichfurt_Arena_FEE::
	trainerbattle_single TRAINER_TAL_FEE, Eichfurt_Arena_Text_FEEHallo, Eichfurt_Arena_Text_FEESieg
	msgbox Eichfurt_Arena_Text_FEETipp, MSGBOX_AUTOCLOSE
	end

Eichfurt_Arena_Pegel::
	call Eichfurt_Arena_Stege
	end

Eichfurt_Arena_Stege::
	goto_if_lt VAR_TAL_PEGEL, 1, Eichfurt_Arena_Fertig
	setmetatileinrange 4, 15, 5, 16, 44, FALSE, 3
	setmetatile 6, 18, 43, TRUE
	goto_if_lt VAR_TAL_PEGEL, 2, Eichfurt_Arena_Fertig
	setmetatileinrange 8, 12, 11, 13, 44, FALSE, 3
	setmetatile 6, 11, 43, TRUE
	goto_if_lt VAR_TAL_PEGEL, 3, Eichfurt_Arena_Fertig
	setmetatileinrange 12, 7, 13, 8, 44, FALSE, 3
	setmetatile 13, 10, 43, TRUE
Eichfurt_Arena_Fertig:
	return

Eichfurt_Arena_Einlass::
	lockall
	goto_if_ne VAR_TAL_PEGEL, 0, Eichfurt_Arena_Ruhe
	playse SE_SWITCH
	delay 20
	playse SE_M_WATERFALL
	setvar VAR_TAL_PEGEL, 1
	call Eichfurt_Arena_Stege
	special DrawWholeMapView
	delay 30
	msgbox Eichfurt_Arena_Text_Einlass, MSGBOX_DEFAULT
	releaseall
	end

Eichfurt_Arena_Quer::
	lockall
	goto_if_ne VAR_TAL_PEGEL, 1, Eichfurt_Arena_Ruhe
	goto_if_not_defeated TRAINER_TAL_KAI, Eichfurt_Arena_Warte
	playse SE_SWITCH
	delay 20
	playse SE_M_WATERFALL
	setvar VAR_TAL_PEGEL, 2
	call Eichfurt_Arena_Stege
	special DrawWholeMapView
	delay 30
	msgbox Eichfurt_Arena_Text_Quer, MSGBOX_DEFAULT
	releaseall
	end

Eichfurt_Arena_Ober::
	lockall
	goto_if_ne VAR_TAL_PEGEL, 2, Eichfurt_Arena_Ruhe
	goto_if_not_defeated TRAINER_TAL_FEE, Eichfurt_Arena_Warte
	playse SE_SWITCH
	delay 20
	playse SE_M_WATERFALL
	setvar VAR_TAL_PEGEL, 3
	call Eichfurt_Arena_Stege
	special DrawWholeMapView
	delay 30
	msgbox Eichfurt_Arena_Text_Ober, MSGBOX_DEFAULT
	releaseall
	end

Eichfurt_Arena_Warte::
	msgbox Eichfurt_Arena_Text_Warte, MSGBOX_DEFAULT
	releaseall
	end

Eichfurt_Arena_Ruhe::
	msgbox Eichfurt_Arena_Text_Ruhe, MSGBOX_DEFAULT
	releaseall
	end

Eichfurt_Arena_Nela::
	goto_if_set FLAG_BADGE02_GET, Eichfurt_Arena_Danach
	goto_if_unset FLAG_BADGE01_GET, Eichfurt_Arena_Sperre
	goto_if_lt VAR_TAL_JOURNAL, 3, Eichfurt_Arena_Sperre
	goto_if_lt VAR_TAL_PEGEL, 3, Eichfurt_Arena_Sperre
	goto_if_not_defeated TRAINER_TAL_KAI, Eichfurt_Arena_Sperre
	goto_if_not_defeated TRAINER_TAL_FEE, Eichfurt_Arena_Sperre
	goto_if_defeated TRAINER_TAL_NELA, Eichfurt_Arena_Sieg
	trainerbattle_single TRAINER_TAL_NELA, Eichfurt_Arena_Text_Start, Eichfurt_Arena_Text_End, Eichfurt_Arena_Sieg, NO_MUSIC
	goto Eichfurt_Arena_Sieg
Eichfurt_Arena_Sperre:
	msgbox Eichfurt_Arena_Text_Sperre, MSGBOX_NPC
	end
Eichfurt_Arena_Danach:
	msgbox Eichfurt_Arena_Text_Besuch, MSGBOX_NPC
	end

Eichfurt_Arena_Sieg::
	lockall
	goto_if_set FLAG_BADGE02_GET, Eichfurt_Arena_Schon
	setflag FLAG_BADGE02_GET
	setvar VAR_TAL_JOURNAL, 4
	special HealPlayerParty
	message Eichfurt_Arena_Text_Orden
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	msgbox Eichfurt_Arena_Text_Nela, MSGBOX_DEFAULT
	goto_if_eq VAR_TAL_FLUSS, 2, Eichfurt_Arena_Wache
	msgbox Eichfurt_Arena_Text_Nest, MSGBOX_DEFAULT
	goto Eichfurt_Arena_Koda
Eichfurt_Arena_Wache:
	msgbox Eichfurt_Arena_Text_Stern, MSGBOX_DEFAULT
Eichfurt_Arena_Koda:
	closemessage
	fadescreen 1
	delay 36
	playse SE_NOTE_G
	delay 18
	playse SE_NOTE_E
	delay 24
	fadescreen 0
	msgbox Eichfurt_Arena_Text_Fenster, MSGBOX_DEFAULT
	goto_if_eq VAR_TAL_RELIC, 0, Eichfurt_Arena_Feld
	msgbox Eichfurt_Arena_Text_Rinde, MSGBOX_DEFAULT
Eichfurt_Arena_Feld:
	msgbox Eichfurt_Arena_Text_Buch, MSGBOX_DEFAULT
	playse SE_SUCCESS
	msgbox Eichfurt_Arena_Text_Titel, MSGBOX_DEFAULT
	msgbox Eichfurt_Arena_Text_Tal, MSGBOX_DEFAULT
Eichfurt_Arena_Schon:
	releaseall
	end

Eichfurt_Arena_Text_Lehre:
	.string "Drei rote Räder. Am\n"
	.string "Einlass fängst du an.\p"
	.string "Danach über die Stege.\p"
	.string "Dreh erst, wenn dir die\n"
	.string "Wache auf der Insel das\p"
	.string "Zeichen gibt. Die Stege\n"
	.string "bleiben unten.$"

Eichfurt_Arena_Text_KAIHallo:
	.string "Weißt du, wie tief es hier\n"
	.string "ist? Ich auch nicht mehr.$"

Eichfurt_Arena_Text_KAISieg:
	.string "Freigabe für den\n"
	.string "Querkanal!$"

Eichfurt_Arena_Text_KAITipp:
	.string "Das rote Rad rechts von\n"
	.string "mir legt den Querkanal\p"
	.string "frei.$"

Eichfurt_Arena_Text_FEEHallo:
	.string "Wenn du hier verlierst,\n"
	.string "kommst du trockenen Fußes\p"
	.string "wieder her.$"

Eichfurt_Arena_Text_FEESieg:
	.string "Mach den Oberlauf auf!$"

Eichfurt_Arena_Text_FEETipp:
	.string "Dreh am Rad oben links.\n"
	.string "Nela steht auf der letzten\p"
	.string "Insel.$"

Eichfurt_Arena_Text_Einlass:
	.string "Der Einlass schließt.\n"
	.string "Links taucht eine Treppe\p"
	.string "aus dem Wasser.$"

Eichfurt_Arena_Text_Quer:
	.string "Das Wasser schießt unter\n"
	.string "den Bohlen hindurch. Der\p"
	.string "Querkanal ist frei.$"

Eichfurt_Arena_Text_Ober:
	.string "Die Pegel stehen gleich.\n"
	.string "Der letzte Steg rastet\p"
	.string "ein.$"

Eichfurt_Arena_Text_Warte:
	.string "Die Wache auf dieser Insel\n"
	.string "muss dir erst die Freigabe\p"
	.string "geben. Sprich sie an.$"

Eichfurt_Arena_Text_Ruhe:
	.string "Das Rad ist verriegelt.\n"
	.string "Die Lampe daneben brennt.$"

Eichfurt_Arena_Text_Start:
	.string "Mit sechzehn hab ich das\n"
	.string "erste Mal die Schleusen\p"
	.string "bedient. Ich dachte, wenn\n"
	.string "hier Wasser fehlt, lass\p"
	.string "ich einfach mehr rein.\p"
	.string "Zwei Straßen weiter\n"
	.string "standen sie dann auf den\p"
	.string "Tischen.\p"
	.string "Also. Zeig mir, was du\n"
	.string "machst, wenn es plötzlich\p"
	.string "eng wird.$"

Eichfurt_Arena_Text_End:
	.string "Du hast den richtigen\n"
	.string "Moment abgewartet. Der\p"
	.string "Steg gehört dir.$"

Eichfurt_Arena_Text_Sperre:
	.string "Erst müssen alle drei\n"
	.string "Lampen brennen. Dann\p"
	.string "gehört die nächste Schicht\n"
	.string "dir.$"

Eichfurt_Arena_Text_Besuch:
	.string "Die Mühle läuft. Über den\n"
	.string "alten Kanal kommt genug\p"
	.string "Wasser an.\p"
	.string "Und falls Mira fragt, ja,\n"
	.string "ich komme zum Essen.$"

Eichfurt_Arena_Text_Orden:
	.string "Du erhältst den\n"
	.string "Schilforden von Eichfurt!$"

Eichfurt_Arena_Text_Nela:
	.string "Hörst du das Rohr? Genau\n"
	.string "dieses Geräusch hat Mira\p"
	.string "immer der Glocke\n"
	.string "zugeschrieben. Und ich hab\p"
	.string "ihr die Schuld gegeben.\p"
	.string "Seit dem Tunnelbau zieht\n"
	.string "der alte Kanal Luft. Wir\p"
	.string "haben ihn heute wieder\n"
	.string "geflutet. Deine Spuren\p"
	.string "haben uns gezeigt, wo wir\n"
	.string "graben mussten.$"

Eichfurt_Arena_Text_Nest:
	.string "Der Seitenarm bleibt\n"
	.string "offen. Der Müller will\p"
	.string "sogar den Steg dahin\n"
	.string "bauen. Du hast ihm wohl\p"
	.string "Eindruck gemacht.$"

Eichfurt_Arena_Text_Stern:
	.string "Deine Nachtwache haben wir\n"
	.string "übernommen. Ab heute\p"
	.string "stehen immer zwei von uns\n"
	.string "am Gitter. Mit Kaffee,\p"
	.string "versteht sich.$"

Eichfurt_Arena_Text_Fenster:
	.string "Zwei Kiesel tippen gegen\n"
	.string "die Scheibe.\p"
	.string "Dein Freund steht draußen\n"
	.string "auf dem Steg. Er hält sein\p"
	.string "Feldbuch ans Fenster.$"

Eichfurt_Arena_Text_Rinde:
	.string "Zwischen den Seiten liegt\n"
	.string "ein grünes Blatt. Du\p"
	.string "greifst in die Tasche.\n"
	.string "Deins ist noch da.$"

Eichfurt_Arena_Text_Buch:
	.string "Tag eins. Quellgrund. Zwei\n"
	.string "Abdrücke im Lehm.\p"
	.string "Darunter steht jetzt in\n"
	.string "krakeliger Schrift:\p"
	.string "Heute sind beide wieder zu\n"
	.string "Hause.$"

Eichfurt_Arena_Text_Titel:
	.string "KAPITEL 1\p"
	.string "Was der Bach behält\p"
	.string "Zwei Orden. Ein voller\n"
	.string "Rucksack. Und noch immer\p"
	.string "fünf Staaten, die du nur\n"
	.string "von der Karte kennst.$"

Eichfurt_Arena_Text_Tal:
	.string "Ende des ersten Kapitels.\p"
	.string "Du kannst das Tal weiter\n"
	.string "erkunden und speichern.\p"
	.string "Dein Freund wartet am Steg\n"
	.string "in Eichfurt.$"
