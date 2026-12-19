Quellwald_MapScripts::
	.byte 0

Quellwald_EventScript_Wacholder::
	goto_if_ge VAR_QUELLGRUND_SURVEY, 4, Quellwald_EventScript_Wacholder_4
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellwald_EventScript_Wacholder_3
	goto_if_ge VAR_QUELLGRUND_SURVEY, 2, Quellwald_EventScript_Wacholder_2
	setvar VAR_QUELLGRUND_SURVEY, 2
	msgbox Quellwald_Text_Wacholder_0, MSGBOX_NPC
	end

Quellwald_Text_Wacholder_0:
	.string "Psst! Hörst du das? Seit\n"
	.string "wir hier reden, ist es\p"
	.string "ganz still geworden.\n"
	.string "Sieh dir das Schild am\p"
	.string "Ostende der Brücke an. Im\n"
	.string "Lehm darunter bleiben\p"
	.string "Spuren zurück.$"

Quellwald_EventScript_Wacholder_2:
	msgbox Quellwald_Text_Wacholder_2, MSGBOX_NPC
	end

Quellwald_Text_Wacholder_2:
	.string "Schau am Schild direkt\n"
	.string "östlich der Brücke nach.$"

Quellwald_EventScript_Wacholder_3:
	msgbox Quellwald_Text_Wacholder_3, MSGBOX_NPC
	end

Quellwald_Text_Wacholder_3:
	.string "Bring deine Beobachtung\n"
	.string "zur Assistentin in der\p"
	.string "Station.$"

Quellwald_EventScript_Wacholder_4:
	msgbox Quellwald_Text_Wacholder_4, MSGBOX_NPC
	end

Quellwald_Text_Wacholder_4:
	.string "Morgen sehen wir nach, ob\n"
	.string "sich die Spur wiederholt.\p"
	.string "Einmal ist kein Muster.$"

Quellwald_EventScript_Beobachterin::
	msgbox Quellwald_Text_Beobachterin_0, MSGBOX_NPC
	end

Quellwald_Text_Beobachterin_0:
	.string "Ich zähle die Rufe. Du\n"
	.string "darfst gern mitmachen. Nur\p"
	.string "bitte ganz leise!$"

Quellwald_EventScript_Lichtung::
	msgbox Quellwald_Text_Lichtung_0, MSGBOX_SIGN
	end

Quellwald_Text_Lichtung_0:
	.string "QUELLWALD\n"
	.string "Beobachtungslichtung.\p"
	.string "Bitte leise gehen.$"
