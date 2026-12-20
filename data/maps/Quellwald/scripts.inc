Quellwald_MapScripts::
	.byte 0

Quellwald_Leise::
	msgbox Quellwald_Text_Leise, MSGBOX_NPC
	end

Quellwald_Wald::
	msgbox Quellwald_Text_Wald, MSGBOX_SIGN
	end

Quellwald_Lulu::
	msgbox Quellwald_Text_Lulu, MSGBOX_SIGN
	end

Quellwald_Wacholder::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, Quellwald_Abschied
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellwald_Begegnung
	setvar VAR_QUELLGRUND_SURVEY, 2
	msgbox Quellwald_Text_Lehm, MSGBOX_DEFAULT
	release
	end
Quellwald_Abschied:
	msgbox Quellwald_Text_Abschied, MSGBOX_DEFAULT
	release
	end
Quellwald_Begegnung:
	msgbox Quellwald_Text_Zwei, MSGBOX_DEFAULT
Quellwald_Auswahl:
	closemessage
	delay 12
	multichoicegrid 1, 3, MULTI_TAL_PARTNERS, 3, FALSE
	goto_if_eq VAR_RESULT, 0, Quellwald_Wahl0
	goto_if_eq VAR_RESULT, 1, Quellwald_Wahl1
	goto_if_eq VAR_RESULT, 2, Quellwald_Wahl2
	goto_if_eq VAR_RESULT, 3, Quellwald_Wahl3
	goto_if_eq VAR_RESULT, 4, Quellwald_Wahl4
	goto_if_eq VAR_RESULT, 5, Quellwald_Wahl5
	goto_if_eq VAR_RESULT, 6, Quellwald_Wahl6
	goto_if_eq VAR_RESULT, 7, Quellwald_Wahl7
	goto_if_eq VAR_RESULT, 8, Quellwald_Wahl8
	msgbox Quellwald_Text_Zeit, MSGBOX_DEFAULT
	release
	end

Quellwald_Wahl0::
	showmonpic SPECIES_TURTWIG, 10, 2
	playmoncry SPECIES_TURTWIG, 0
	msgbox Quellwald_Text_Portrait0, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage0, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_TURTWIG, 6, move1=MOVE_LEAFAGE, move2=MOVE_TACKLE, move3=MOVE_WITHDRAW, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 0
	goto Quellwald_Partner

Quellwald_Wahl1::
	showmonpic SPECIES_FENNEKIN, 10, 2
	playmoncry SPECIES_FENNEKIN, 0
	msgbox Quellwald_Text_Portrait1, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage1, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_FENNEKIN, 6, move1=MOVE_EMBER, move2=MOVE_SCRATCH, move3=MOVE_TAIL_WHIP, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 1
	goto Quellwald_Partner

Quellwald_Wahl2::
	showmonpic SPECIES_PIPLUP, 10, 2
	playmoncry SPECIES_PIPLUP, 0
	msgbox Quellwald_Text_Portrait2, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage2, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_PIPLUP, 6, move1=MOVE_WATER_GUN, move2=MOVE_POUND, move3=MOVE_GROWL, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 2
	goto Quellwald_Partner

Quellwald_Wahl3::
	showmonpic SPECIES_EEVEE, 10, 2
	playmoncry SPECIES_EEVEE, 0
	msgbox Quellwald_Text_Portrait3, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage3, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_EEVEE, 6, move1=MOVE_QUICK_ATTACK, move2=MOVE_BITE, move3=MOVE_TAIL_WHIP, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 3
	goto Quellwald_Partner

Quellwald_Wahl4::
	showmonpic SPECIES_ROCKRUFF, 10, 2
	playmoncry SPECIES_ROCKRUFF, 0
	msgbox Quellwald_Text_Portrait4, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage4, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_ROCKRUFF, 6, move1=MOVE_ROCK_THROW, move2=MOVE_TACKLE, move3=MOVE_LEER, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 4
	goto Quellwald_Partner

Quellwald_Wahl5::
	showmonpic SPECIES_ZORUA, 10, 2
	playmoncry SPECIES_ZORUA, 0
	msgbox Quellwald_Text_Portrait5, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage5, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_ZORUA, 6, move1=MOVE_SNARL, move2=MOVE_SCRATCH, move3=MOVE_FAKE_TEARS, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 5
	goto Quellwald_Partner

Quellwald_Wahl6::
	showmonpic SPECIES_RALTS, 10, 2
	playmoncry SPECIES_RALTS, 0
	msgbox Quellwald_Text_Portrait6, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage6, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_RALTS, 6, move1=MOVE_CONFUSION, move2=MOVE_DISARMING_VOICE, move3=MOVE_GROWL, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 6
	goto Quellwald_Partner

Quellwald_Wahl7::
	showmonpic SPECIES_GOOMY, 10, 2
	playmoncry SPECIES_GOOMY, 0
	msgbox Quellwald_Text_Portrait7, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage7, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_GOOMY, 6, move1=MOVE_ABSORB, move2=MOVE_TACKLE, move3=MOVE_WATER_GUN, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 7
	goto Quellwald_Partner

Quellwald_Wahl8::
	showmonpic SPECIES_SNORUNT, 10, 2
	playmoncry SPECIES_SNORUNT, 0
	msgbox Quellwald_Text_Portrait8, MSGBOX_DEFAULT
	msgbox Quellwald_Text_Frage8, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Zurueck
	hidemonpic
	givemon SPECIES_SNORUNT, 6, move1=MOVE_POWDER_SNOW, move2=MOVE_BITE, move3=MOVE_LEER, move4=MOVE_NONE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, Quellwald_Fehler
	setvar VAR_STARTER_MON, 8
	goto Quellwald_Partner

Quellwald_Zurueck::
	hidemonpic
	goto Quellwald_Auswahl

Quellwald_Fehler::
	msgbox Quellwald_Text_Fehler, MSGBOX_DEFAULT
	release
	end

Quellwald_Partner::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_B_DASH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	special SetUnlockedPokedexFlags
	special EnableNationalPokedex
	setvar VAR_QUELLGRUND_SURVEY, 4
	setrespawn HEAL_LOCATION_TAL_QUELLGRUND_HOME
	playfanfare MUS_OBTAIN_ITEM
	message Quellwald_Text_Wir
	waitmessage
	waitfanfare
	msgbox Quellwald_Text_Name, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Quellwald_Tasche
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
Quellwald_Tasche:
	additem ITEM_POKE_BALL, 12
	additem ITEM_POTION, 6
	special HealPlayerParty
	msgbox Quellwald_Text_Ausruestung, MSGBOX_DEFAULT
	release
	end

Quellwald_Text_Leise:
	.string "Halt mal kurz still. Die\n"
	.string "Blätter am oberen Pfad\p"
	.string "rascheln gegen den Wind.\p"
	.string "Wacholder wartet links an\n"
	.string "der Quelle.$"

Quellwald_Text_Wald:
	.string "QUELLWALD\p"
	.string "Im Schutzgebiet bleiben\n"
	.string "die Bälle im Rucksack.$"

Quellwald_Text_Lulu:
	.string "In den Stein geritzt: LULU\n"
	.string "WAR HIER.\p"
	.string "Darunter, viel kleiner:\n"
	.string "Aber nur ganz kurz.$"

Quellwald_Text_Lehm:
	.string "Psst. Da unten am Wasser.\p"
	.string "Gestern war das Kleine\n"
	.string "allein. Heute früh war es\p"
	.string "fort.\p"
	.string "Sieh bitte unter dem\n"
	.string "Schild am rechten Ende der\p"
	.string "Dorfbrücke nach. Dann komm\n"
	.string "wieder her.$"

Quellwald_Text_Abschied:
	.string "Ich bleibe bei den\n"
	.string "Kleinen. Schau dir den\p"
	.string "Pfosten am oberen Waldpfad\n"
	.string "an, ehe du gehst.$"

Quellwald_Text_Zwei:
	.string "Nebeneinander? Dann hat es\n"
	.string "endlich Anschluss\p"
	.string "gefunden.\p"
	.string "Ich glaube, heute sucht\n"
	.string "noch jemand Gesellschaft.\p"
	.string "Neun Gäste aus unseren\n"
	.string "Stationen verbringen den\p"
	.string "Sommer hier. Schau, wer zu\n"
	.string "dir passt.$"

Quellwald_Text_Zeit:
	.string "Wir bleiben hier. Komm\n"
	.string "wieder, wenn du so weit\p"
	.string "bist.$"

Quellwald_Text_Portrait0:
	.string "Chelast - Pflanze\p"
	.string "Wenn die Sonne wandert,\n"
	.string "rückt es den ganzen Morgen\p"
	.string "mit seinem Blatt\n"
	.string "hinterher.\p"
	.string "Geduldig. Steckt viel ein.$"

Quellwald_Text_Frage0:
	.string "Mit Chelast aufbrechen?$"

Quellwald_Text_Portrait1:
	.string "Fynx - Feuer\p"
	.string "Es hat eben einen Ast vor\n"
	.string "dich gelegt. Der nächste\p"
	.string "gehört ihm. So geht das\n"
	.string "Spiel.\p"
	.string "Schnell und\n"
	.string "fernkampfstark.$"

Quellwald_Text_Frage1:
	.string "Mit Fynx aufbrechen?$"

Quellwald_Text_Portrait2:
	.string "Plinfa - Wasser\p"
	.string "Gestern hat es mich aus\n"
	.string "dem Bach gezogen. Der ging\p"
	.string "mir bis zum Knöchel.\p"
	.string "Stolz und ausdauernd.$"

Quellwald_Text_Frage2:
	.string "Mit Plinfa aufbrechen?$"

Quellwald_Text_Portrait3:
	.string "Evoli - Normal\p"
	.string "Unsere Schritte kann es\n"
	.string "längst auseinanderhalten.\p"
	.string "Bei deinen spitzt es die\n"
	.string "Ohren.\p"
	.string "Viele Entwicklungswege.$"

Quellwald_Text_Frage3:
	.string "Mit Evoli aufbrechen?$"

Quellwald_Text_Portrait4:
	.string "Wuffels - Gestein\p"
	.string "Der zerkaute Riemen an\n"
	.string "meinem Rucksack? Ja. Das\p"
	.string "war die Begrüßung.\p"
	.string "Mutig. Greift direkt an.$"

Quellwald_Text_Frage4:
	.string "Mit Wuffels aufbrechen?$"

Quellwald_Text_Portrait5:
	.string "Zorua - Unlicht\p"
	.string "Ich war mir sicher, ich\n"
	.string "hätte gestern zwei\p"
	.string "Assistenten eingestellt.\p"
	.string "Täuscht seine Gegner.$"

Quellwald_Text_Frage5:
	.string "Mit Zorua aufbrechen?$"

Quellwald_Text_Portrait6:
	.string "Trasla - Psycho und Fee\p"
	.string "Es hält Abstand, solange\n"
	.string "du aufgeregt bist. Atme\p"
	.string "einmal tief durch. Siehst\n"
	.string "du?\p"
	.string "Sensibel. Braucht Zeit.$"

Quellwald_Text_Frage6:
	.string "Mit Trasla aufbrechen?$"

Quellwald_Text_Portrait7:
	.string "Viscora - Drache\p"
	.string "Links am Ärmel ist es noch\n"
	.string "feucht. Da saß es den\p"
	.string "ganzen Weg hierher.\p"
	.string "Zäh. Wächst mit der Reise.$"

Quellwald_Text_Frage7:
	.string "Mit Viscora aufbrechen?$"

Quellwald_Text_Portrait8:
	.string "Schneppke - Eis\p"
	.string "Das Fenster in der Station\n"
	.string "ist von innen vereist. Wir\p"
	.string "wissen endlich, warum.\p"
	.string "Wendig und vielseitig.$"

Quellwald_Text_Frage8:
	.string "Mit Schneppke aufbrechen?$"

Quellwald_Text_Fehler:
	.string "In deinem Team ist kein\n"
	.string "Platz mehr.$"

Quellwald_Text_Wir:
	.string "Ganz vorsichtig berührt\n"
	.string "dein neuer Partner deine\p"
	.string "Hand.$"

Quellwald_Text_Name:
	.string "Möchtest du einen\n"
	.string "Spitznamen geben?$"

Quellwald_Text_Ausruestung:
	.string "Zwölf Bälle und sechs\n"
	.string "Tränke. Der Pokédex liegt\p"
	.string "obenauf.\p"
	.string "Mit B kannst du laufen.\n"
	.string "Unter KARTE findest du\p"
	.string "dein Feldbuch.\p"
	.string "Nimm den Nordweg im Dorf.\n"
	.string "Über Mühlsteg geht es nach\p"
	.string "Hohenfels.$"

Quellwald_Rinde::
	lockall
	goto_if_set FLAG_BADGE02_GET, Quellwald_Wieder
	goto_if_ge VAR_TAL_RELIC, 1, Quellwald_Feder
	goto_if_unset FLAG_SYS_POKEMON_GET, Quellwald_Spalt
	playse SE_SHINY
	msgbox Quellwald_Text_Kreis, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_WHITE
	setmetatileinrange 17, 7, 21, 7, 38, TRUE
	setmetatileinrange 17, 8, 18, 8, 39, TRUE
	setmetatileinrange 20, 8, 21, 8, 39, TRUE
	special DrawWholeMapView
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 48
	msgbox Quellwald_Text_Staub, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	call Quellwald_ZurueckBild
	special DrawWholeMapView
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_TAL_RELIC, 1
	msgbox Quellwald_Text_Blatt, MSGBOX_DEFAULT
	releaseall
	end
Quellwald_Feder:
	msgbox Quellwald_Text_Feucht, MSGBOX_DEFAULT
	releaseall
	end
Quellwald_Spalt:
	msgbox Quellwald_Text_Holz, MSGBOX_DEFAULT
	releaseall
	end
Quellwald_Wieder:
	goto_if_ge VAR_TAL_RELIC, 2, Quellwald_Feder
	msgbox Quellwald_Text_Fluss, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Quellwald_Nass
	setvar VAR_TAL_RELIC, 2
Quellwald_Nass:
	releaseall
	end

Quellwald_ZurueckBild::
	setmetatile 17, 7, 1, 0
	setmetatile 18, 7, 3, 0
	setmetatile 19, 7, 3, 0
	setmetatile 20, 7, 3, 0
	setmetatile 21, 7, 3, 0
	setmetatile 17, 8, 5, 0
	setmetatile 18, 8, 5, 0
	setmetatile 20, 8, 4, 0
	setmetatile 21, 8, 5, 0
	return

Quellwald_Text_Kreis:
	.string "Ein Blatt trudelt vom\n"
	.string "Boden zurück an den Ast.\p"
	.string "Dein Partner legt den Kopf\n"
	.string "schief. Für einen Moment\p"
	.string "hörst du den Bach ganz\n"
	.string "nah.$"

Quellwald_Text_Staub:
	.string "Die Bäume sind weg. An\n"
	.string "deinen Schuhen klebt\p"
	.string "Staub.\p"
	.string "Eine Stimme flüstert\n"
	.string "hinter dir.\p"
	.string "Hier war doch Wasser.$"

Quellwald_Text_Blatt:
	.string "Ein grünes Blatt steckt in\n"
	.string "deiner Tasche. Es ist\p"
	.string "nass.$"

Quellwald_Text_Feucht:
	.string "Die Kerbe sieht aus wie\n"
	.string "ein kleines, offenes Auge.$"

Quellwald_Text_Holz:
	.string "Etwas raschelt in der\n"
	.string "Rinde. Allein kommst du da\p"
	.string "wohl nicht weiter.$"

Quellwald_Text_Fluss:
	.string "Ein Blatt segelt ganz\n"
	.string "langsam zu Boden. Diesmal\p"
	.string "bleibt es liegen.\p"
	.string "In der Rinde steckt ein\n"
	.string "Samenkorn.$"
