Quellgrund_Station_MapScripts::
	.byte 0

Quellgrund_Station_EventScript_Assistenz::
	goto_if_ge VAR_QUELLGRUND_SURVEY, 4, Quellgrund_Station_EventScript_Assistenz_4
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellgrund_Station_EventScript_Assistenz_3
	goto_if_ge VAR_QUELLGRUND_SURVEY, 2, Quellgrund_Station_EventScript_Assistenz_2
	msgbox Quellgrund_Station_Text_Assistenz_0, MSGBOX_NPC
	end

Quellgrund_Station_Text_Assistenz_0:
	.string "Wacholder ist im Wald. Geh\n"
	.string "von hier aus weiter nach\p"
	.string "Westen.$"

Quellgrund_Station_EventScript_Assistenz_2:
	msgbox Quellgrund_Station_Text_Assistenz_2, MSGBOX_NPC
	end

Quellgrund_Station_Text_Assistenz_2:
	.string "Die Brücke liegt östlich\n"
	.string "der Station. Prüfe das\p"
	.string "Schild am anderen Ufer.$"

Quellgrund_Station_EventScript_Assistenz_3:
	setvar VAR_QUELLGRUND_SURVEY, 4
	msgbox Quellgrund_Station_Text_Assistenz_3, MSGBOX_NPC
	end

Quellgrund_Station_Text_Assistenz_3:
	.string "Die kleinen Abdrücke sind\n"
	.string "tiefer. Das Kleine ist\p"
	.string "wohl gesprungen!\n"
	.string "Ich trage euch beide ins\p"
	.string "Feldbuch ein. Erzähl es\n"
	.string "deinem Freund!$"

Quellgrund_Station_EventScript_Assistenz_4:
	msgbox Quellgrund_Station_Text_Assistenz_4, MSGBOX_NPC
	end

Quellgrund_Station_Text_Assistenz_4:
	.string "Eure erste Beobachtung ist\n"
	.string "eingetragen. Sag es deinem\p"
	.string "Freund!$"

Quellgrund_Station_EventScript_Kartograf::
	msgbox Quellgrund_Station_Text_Kartograf_0, MSGBOX_NPC
	end

Quellgrund_Station_Text_Kartograf_0:
	.string "Auf meinen Karten ist der\n"
	.string "Bach immer gerade. Er weiß\p"
	.string "leider nichts davon.$"
