Quellgrund_Home_2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Quellgrund_Home_2F_Start
	.byte 0

Quellgrund_Home_2F_Plan::
	msgbox Quellgrund_Home_2F_Text_Plan, MSGBOX_SIGN
	end

Quellgrund_Home_2F_Start::
	map_script_2 VAR_TAL_INTRO, 0, Quellgrund_Home_2F_Morgen
	.2byte 0

Quellgrund_Home_2F_Morgen::
	lockall
	setvar VAR_TAL_INTRO, 1
	setrespawn HEAL_LOCATION_TAL_QUELLGRUND_HOME
	playse SE_NOTE_G
	delay 18
	playse SE_NOTE_E
	msgbox Quellgrund_Home_2F_Text_Morgen, MSGBOX_DEFAULT
	releaseall
	end

Quellgrund_Home_2F_Text_Plan:
	.string "An der Karte hängt eine\n"
	.string "Fahrkarte nach Hohenfels.\p"
	.string "Auf der Rückseite die\n"
	.string "Handschrift zweier Kinder.\p"
	.string "Du wirst Champion. Ich\n"
	.string "werde Professor.\p"
	.string "Wer zuerst aufgibt, muss\n"
	.string "dem anderen ein Haus am\p"
	.string "See kaufen.$"

Quellgrund_Home_2F_Text_Morgen:
	.string "Zwei kleine Steine treffen\n"
	.string "dein Fenster.\p"
	.string "Unten ruft dein Freund:\n"
	.string "Bist du wach? Ich hab was\p"
	.string "an der Brücke gefunden!\p"
	.string "Ich warte vor deinem Haus!$"
