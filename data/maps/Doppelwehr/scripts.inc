Doppelwehr_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Doppelwehr_Steg
	.byte 0

Doppelwehr_Wache::
	msgbox Doppelwehr_Text_Wache, MSGBOX_NPC
	end

Doppelwehr_Karte::
	msgbox Doppelwehr_Text_Karte, MSGBOX_SIGN
	end

Doppelwehr_Sued::
	lockall
	goto_if_set FLAG_UNUSED_0x26D, Doppelwehr_SuedAlt
	playse SE_SWITCH
	delay 20
	setflag FLAG_UNUSED_0x26D
	msgbox Doppelwehr_Text_Sued, MSGBOX_DEFAULT
Doppelwehr_SuedAlt:
	msgbox Doppelwehr_Text_SuedAlt, MSGBOX_DEFAULT
	releaseall
	end

Doppelwehr_Nord::
	lockall
	goto_if_set FLAG_UNUSED_0x26E, Doppelwehr_NordAlt
	playse SE_SWITCH
	delay 20
	setflag FLAG_UNUSED_0x26E
	msgbox Doppelwehr_Text_Nord, MSGBOX_DEFAULT
Doppelwehr_NordAlt:
	msgbox Doppelwehr_Text_NordAlt, MSGBOX_DEFAULT
	releaseall
	end

Doppelwehr_Freund::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Doppelwehr_Rueck
	goto_if_ge VAR_TAL_JOURNAL, 3, Doppelwehr_Fertig
	goto_if_unset FLAG_UNUSED_0x26D, Doppelwehr_Messung
	goto_if_unset FLAG_UNUSED_0x26E, Doppelwehr_Messung
	msgbox Doppelwehr_Text_Drei, MSGBOX_DEFAULT
	goto_if_eq VAR_TAL_MILL, 2, Doppelwehr_Ruhig
	msgbox Doppelwehr_Text_Damals, MSGBOX_DEFAULT
	goto Doppelwehr_Wahl
Doppelwehr_Ruhig:
	msgbox Doppelwehr_Text_Ruhe, MSGBOX_DEFAULT
Doppelwehr_Wahl:
	msgbox Doppelwehr_Text_Wahl, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Doppelwehr_Nacht
	setvar VAR_TAL_FLUSS, 1
	msgbox Doppelwehr_Text_Nest, MSGBOX_DEFAULT
	goto Doppelwehr_Tor
Doppelwehr_Nacht:
	setvar VAR_TAL_FLUSS, 2
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	delay 45
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Doppelwehr_Text_Wache2, MSGBOX_DEFAULT
Doppelwehr_Tor:
	closemessage
	playse SE_M_WATERFALL
	setflag FLAG_UNUSED_0x26C
	removeobject 1
	setvar VAR_TAL_JOURNAL, 3
	call Doppelwehr_Bruecke
	special DrawWholeMapView
	special HealPlayerParty
	delay 44
	msgbox Doppelwehr_Text_Bruecke, MSGBOX_DEFAULT
	release
	end
Doppelwehr_Messung:
	msgbox Doppelwehr_Text_Messung, MSGBOX_DEFAULT
	release
	end
Doppelwehr_Fertig:
	msgbox Doppelwehr_Text_Fertig, MSGBOX_DEFAULT
	release
	end
Doppelwehr_Rueck:
	msgbox Doppelwehr_Text_R, MSGBOX_DEFAULT
	release
	end

Doppelwehr_Steg::
	goto_if_unset FLAG_UNUSED_0x26C, Doppelwehr_Fort
	call Doppelwehr_Bruecke
Doppelwehr_Fort:
	end

Doppelwehr_Bruecke::
	setmetatileinrange 14, 15, 15, 20, 26, FALSE, 3
	return

Doppelwehr_NICO::
	trainerbattle_single TRAINER_TAL_NICO, Doppelwehr_Text_NICOHallo, Doppelwehr_Text_NICOSieg
	msgbox Doppelwehr_Text_NICOTipp, MSGBOX_AUTOCLOSE
	end

Doppelwehr_Text_Wache:
	.string "Erst wenn der Überlauf\n"
	.string "frei ist. Such deinen\p"
	.string "Freund am südlichen Steg\n"
	.string "und sieh dir die zwei\p"
	.string "roten Schalter an.$"

Doppelwehr_Text_Karte:
	.string "DOPPELWEHR\p"
	.string "Rot am Südbecken, rot am\n"
	.string "Nordbecken. Das Wärterhaus\p"
	.string "ist im Nordosten.$"

Doppelwehr_Text_Sued:
	.string "Unter der Südklappe steckt\n"
	.string "ein abgerissenes Seil. Du\p"
	.string "ziehst es heraus. Der\n"
	.string "Haken schlägt dreimal ans\p"
	.string "Rohr.$"

Doppelwehr_Text_SuedAlt:
	.string "Der Schalter steht auf\n"
	.string "FREI. Bei der Kerbe steht\p"
	.string "ein Satz.\p"
	.string "Links kommt Wasser rein,\n"
	.string "rechts geht es raus.$"

Doppelwehr_Text_Nord:
	.string "Der Schieber klemmt. In\n"
	.string "der Führung steckt ein\p"
	.string "ganzes Büschel Haare. Noch\n"
	.string "warm.\p"
	.string "Du hebst das Gitter an.\n"
	.string "Kleine Pfoten huschen\p"
	.string "durch den Spalt.$"

Doppelwehr_Text_NordAlt:
	.string "Der Schalter steht auf\n"
	.string "FREI. Zwei Pfeile zeigen\p"
	.string "zum alten Steg.$"

Doppelwehr_Text_Drei:
	.string "Hörst du das? Die drei\n"
	.string "Töne! Das kommt aus dem\p"
	.string "Rohr. Die Kleinen folgen\n"
	.string "ihm bis ins Rad.\p"
	.string "Beide Schieber sind frei.\n"
	.string "Wenn wir alles auf einmal\p"
	.string "öffnen, spült es das Nest\n"
	.string "weg.$"

Doppelwehr_Text_Damals:
	.string "Du hast in der Mühle das\n"
	.string "Rad bewegt. Schaffen wir\p"
	.string "den Schieber auch zu\n"
	.string "zweit?$"

Doppelwehr_Text_Ruhe:
	.string "Du hattest in der Mühle\n"
	.string "recht. Manchmal muss man\p"
	.string "ihnen Zeit lassen.$"

Doppelwehr_Text_Wahl:
	.string "Erst den Seitenarm fürs\n"
	.string "Nest öffnen? Die Mühle\p"
	.string "hätte dann bis morgen kein\n"
	.string "Wasser.\p"
	.string "Wir könnten das Rad auch\n"
	.string "langsam anlaufen lassen.\p"
	.string "Dann müssten wir hier die\n"
	.string "ganze Nacht Wache halten.\p"
	.string "Was meinst du? Machen wir\n"
	.string "den Seitenarm auf?$"

Doppelwehr_Text_Nest:
	.string "Die ersten beiden sind\n"
	.string "durch. Da ist noch eins!\p"
	.string "Ich geh nachher zur Mühle\n"
	.string "und sag Bescheid. Diesmal\p"
	.string "erkläre ich es ihnen\n"
	.string "selbst.$"

Doppelwehr_Text_Wache2:
	.string "Kurz vor Sonnenaufgang\n"
	.string "krabbelt das letzte Junge\p"
	.string "unter dem Gitter hervor.\p"
	.string "Dein Freund ist an deiner\n"
	.string "Schulter eingeschlafen.\p"
	.string "Sein Stift hängt noch am\n"
	.string "Ohr.$"

Doppelwehr_Text_Bruecke:
	.string "Der Wartungssteg ist\n"
	.string "unten. Ich hab dein Team\p"
	.string "versorgt.\p"
	.string "Nela muss das hören. Sie\n"
	.string "leitet die Arena in\p"
	.string "Eichfurt, gleich hinter\n"
	.string "den Auen.$"

Doppelwehr_Text_Messung:
	.string "Da unten steckt was im\n"
	.string "Gitter! Mach beide roten\p"
	.string "Schieber frei. Einer ist\n"
	.string "links von mir, der andere\p"
	.string "hinter der zweiten Brücke.\p"
	.string "Ich halte das Seil. Komm\n"
	.string "dann zu mir zurück.$"

Doppelwehr_Text_Fertig:
	.string "Über den neuen Steg und\n"
	.string "nach Norden. Ich bring\p"
	.string "noch das Seil ins Haus.$"

Doppelwehr_Text_R:
	.string "Wenn wir nächstes Jahr\n"
	.string "wieder hier sind, messen\p"
	.string "wir alles noch einmal.\n"
	.string "Abgemacht?$"

Doppelwehr_Text_NICOHallo:
	.string "Du hältst dich gut auf den\n"
	.string "Bohlen. Auch im Kampf?$"

Doppelwehr_Text_NICOSieg:
	.string "Ich sollte mich am\n"
	.string "Geländer festhalten.$"

Doppelwehr_Text_NICOTipp:
	.string "Hinterm Haus ist ein\n"
	.string "trockener Platz zum\p"
	.string "Ausruhen.$"
