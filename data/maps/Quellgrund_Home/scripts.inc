Quellgrund_Home_MapScripts::
	.byte 0

Quellgrund_Home_EventScript_Mutter::
	goto_if_ge VAR_QUELLGRUND_SURVEY, 4, Quellgrund_Home_EventScript_Mutter_4
	msgbox Quellgrund_Home_Text_Mutter_0, MSGBOX_NPC
	end

Quellgrund_Home_Text_Mutter_0:
	.string "Dein Freund war schon\n"
	.string "zweimal hier. Er wartet\p"
	.string "vor dem Haus auf dich.\n"
	.string "Und lass die nassen Schuhe\p"
	.string "unten!$"

Quellgrund_Home_EventScript_Mutter_4:
	msgbox Quellgrund_Home_Text_Mutter_4, MSGBOX_NPC
	end

Quellgrund_Home_Text_Mutter_4:
	.string "Dein Freund ist gerade vor\n"
	.string "Freude durch den halben\p"
	.string "Ort gerannt!$"
