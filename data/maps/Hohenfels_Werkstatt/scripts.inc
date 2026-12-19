Hohenfels_Werkstatt_MapScripts::
	.byte 0

Hohenfels_Werkstatt_Guss::
	lock
	faceplayer
	goto_if_eq VAR_TAL_BELL, 2, Hohenfels_Werkstatt_Fertig
	goto_if_eq VAR_TAL_BELL, 1, Hohenfels_Werkstatt_Ton
	msgbox Hohenfels_Werkstatt_Text_Suche, MSGBOX_DEFAULT
	release
	end
Hohenfels_Werkstatt_Ton:
	playse SE_NOTE_G
	delay 20
	playse SE_NOTE_C_HIGH
	msgbox Hohenfels_Werkstatt_Text_Klang, MSGBOX_DEFAULT
	giveitem ITEM_METAL_COAT
	goto_if_eq VAR_RESULT, FALSE, Hohenfels_Werkstatt_Ende
	setvar VAR_TAL_BELL, 2
Hohenfels_Werkstatt_Fertig:
	msgbox Hohenfels_Werkstatt_Text_Ende, MSGBOX_DEFAULT
Hohenfels_Werkstatt_Ende:
	release
	end

Hohenfels_Werkstatt_Text_Suche:
	.string "Meine Mutter hat im Westen\n"
	.string "des Windgrats eine Glocke\p"
	.string "aufgehängt. Ich frage\n"
	.string "mich, ob sie noch klingt.$"

Hohenfels_Werkstatt_Text_Klang:
	.string "Genau die zwei Töne! Dann\n"
	.string "hat sie den Sturm\p"
	.string "überstanden. Danke.$"

Hohenfels_Werkstatt_Text_Ende:
	.string "Auf dem Pass hört man sie\n"
	.string "bis weit ins Tal.$"
