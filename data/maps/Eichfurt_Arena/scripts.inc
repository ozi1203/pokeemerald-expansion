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
	setmetatile 3, 11, 43, TRUE
	goto_if_lt VAR_TAL_PEGEL, 3, Eichfurt_Arena_Fertig
	setmetatileinrange 12, 7, 13, 8, 44, FALSE, 3
	setmetatile 13, 10, 43, TRUE
	setmetatile 16, 10, 43, TRUE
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
	fadescreenswapbuffers FADE_TO_BLACK
	delay 36
	playse SE_NOTE_G
	delay 18
	playse SE_NOTE_E
	delay 24
	fadescreenswapbuffers FADE_FROM_BLACK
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
	.string "Früher hab ich Nela hier\n"
	.string "unterrichtet. Ihre erste\p"
	.string "Prüfung? Ich sag nur, das\n"
	.string "Sofa war hin.\p"
	.string "Probier das Rad am\n"
	.string "Eingang. Rot gibt Wasser\p"
	.string "dazu, Blau lässt es ab.\p"
	.string "Auf den Inseln steht der\n"
	.string "Zulauf immer links. Deine\p"
	.string "Gegner lesen den Pegel ab.$"

Eichfurt_Arena_Text_KAIHallo:
	.string "Das Brett hier war vorhin\n"
	.string "noch trocken. Da, wo du\p"
	.string "jetzt stehst.$"

Eichfurt_Arena_Text_KAISieg:
	.string "Pegel zu hoch! Schon\n"
	.string "wieder nasse Füße.$"

Eichfurt_Arena_Text_KAITipp:
	.string "Guck mal, mein Schuh\n"
	.string "schwimmt. Lass ein wenig\p"
	.string "Wasser ab.\p"
	.string "Der Abfluss ist rechts.$"

Eichfurt_Arena_Text_FEEHallo:
	.string "Die Schicht hat gerade\n"
	.string "erst angefangen und ich\p"
	.string "hab schon drei Paar Socken\n"
	.string "durch.$"

Eichfurt_Arena_Text_FEESieg:
	.string "Der Schwimmer hängt unten\n"
	.string "fest. Uns fehlt Wasser!$"

Eichfurt_Arena_Text_FEETipp:
	.string "Der Steg da oben liegt auf\n"
	.string "dem Grund. Den kriegen wir\p"
	.string "nur mit mehr Wasser hoch.\p"
	.string "Der Zulauf ist links.$"

Eichfurt_Arena_Text_Einlass:
	.string "Der Schwimmer steigt.\n"
	.string "Links von dir hebt sich\p"
	.string "ein Steg aus dem Wasser.$"

Eichfurt_Arena_Text_Quer:
	.string "Der Pegel sinkt bis zur\n"
	.string "Kerbe. Die Bohlen im\p"
	.string "Querkanal liegen frei.$"

Eichfurt_Arena_Text_Ober:
	.string "Die Pegel stehen gleich.\n"
	.string "Der letzte Steg rastet\p"
	.string "ein.$"

Eichfurt_Arena_Text_Warte:
	.string "Die Wache auf dieser Insel\n"
	.string "muss dir erst die Freigabe\p"
	.string "geben. Sprich sie an.$"

Eichfurt_Arena_Text_Ruhe:
	.string "Die Räder sind verriegelt.\n"
	.string "Das Licht brennt.$"

Eichfurt_Arena_Text_Start:
	.string "Hat dir meine Lehrerin die\n"
	.string "Geschichte mit dem Sofa\p"
	.string "erzählt?\p"
	.string "Ich war sechzehn. Hier\n"
	.string "fehlte Wasser, also hab\p"
	.string "ich den Zulauf geöffnet.\p"
	.string "Zwei Straßen weiter saß\n"
	.string "mein Bruder plötzlich auf\p"
	.string "dem Schrank.\p"
	.string "Seitdem seh ich erst nach,\n"
	.string "wer am anderen Ende sitzt.\p"
	.string "Und du?$"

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
	.string "Das Pfeifen im Rohr. Mira\n"
	.string "dachte, es wäre ihre\p"
	.string "Glocke. Ich auch.\p"
	.string "Seit dem Tunnelbau zieht\n"
	.string "der alte Kanal Luft. Wir\p"
	.string "haben die Stelle gefunden.\p"
	.string "Die ganze Zeit hab ich\n"
	.string "Mira Briefe geschrieben.\p"
	.string "Ich hätte einfach mal\n"
	.string "rübergehen sollen.$"

Eichfurt_Arena_Text_Nest:
	.string "Der Seitenarm bleibt\n"
	.string "offen. Der Müller will\p"
	.string "sogar einen Steg bauen.\p"
	.string "Du hast ihn wohl\n"
	.string "beeindruckt.$"

Eichfurt_Arena_Text_Stern:
	.string "Für die Nachtwache haben\n"
	.string "sich schon vier Leute\p"
	.string "gemeldet. Zwei aus der\n"
	.string "Gießerei.\p"
	.string "Mira bringt den Kaffee.\n"
	.string "Das hat sie sich nicht\p"
	.string "nehmen lassen.$"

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
	.string "Unten hat er noch etwas\n"
	.string "dazugekritzelt.\p"
	.string "Heute sind beide wieder zu\n"
	.string "Hause.$"

Eichfurt_Arena_Text_Titel:
	.string "KAPITEL 1\p"
	.string "Was der Bach behält\p"
	.string "Zwei Orden. Die ersten\n"
	.string "beiden auf dem Weg zum\p"
	.string "Champion.\p"
	.string "Und noch fünf Staaten, die\n"
	.string "du nur von der Karte\p"
	.string "kennst.$"

Eichfurt_Arena_Text_Tal:
	.string "Ende des ersten Kapitels.\p"
	.string "Du kannst das Tal weiter\n"
	.string "erkunden und speichern.\p"
	.string "Dein Freund wartet am Steg\n"
	.string "in Eichfurt.$"

Eichfurt_Arena_Hoch::
	lockall
	goto_if_ne VAR_TAL_PEGEL, 1, Eichfurt_Arena_Ruhe
	goto_if_not_defeated TRAINER_TAL_KAI, Eichfurt_Arena_Warte
	playse SE_SWITCH
	delay 12
	playse SE_PUDDLE
	msgbox Eichfurt_Arena_Text_Hoch, MSGBOX_DEFAULT
	releaseall
	end

Eichfurt_Arena_Tief::
	lockall
	goto_if_ne VAR_TAL_PEGEL, 2, Eichfurt_Arena_Ruhe
	goto_if_not_defeated TRAINER_TAL_FEE, Eichfurt_Arena_Warte
	playse SE_SWITCH
	delay 12
	playse SE_PUDDLE
	msgbox Eichfurt_Arena_Text_Tief, MSGBOX_DEFAULT
	releaseall
	end

Eichfurt_Arena_Text_Hoch:
	.string "Eine Welle schwappt über\n"
	.string "deine Schuhe. Das Ventil\p"
	.string "springt zurück.\p"
	.string "Noch mehr Wasser und Kai\n"
	.string "muss schwimmen.$"

Eichfurt_Arena_Text_Tief:
	.string "Ein hohles Glucksen. Die\n"
	.string "Kette am Steg hängt jetzt\p"
	.string "ganz locker.\p"
	.string "Du drehst das Rad zurück.\n"
	.string "Wie kriegst du den Steg\p"
	.string "nach oben?$"
