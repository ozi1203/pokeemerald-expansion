Quellgrund_MapScripts::
	.byte 0

Quellgrund_EventScript_Freund::
	goto_if_ge VAR_QUELLGRUND_SURVEY, 4, Quellgrund_EventScript_Freund_4
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellgrund_EventScript_Freund_3
	goto_if_ge VAR_QUELLGRUND_SURVEY, 2, Quellgrund_EventScript_Freund_2
	goto_if_ge VAR_QUELLGRUND_SURVEY, 1, Quellgrund_EventScript_Freund_1
	setvar VAR_QUELLGRUND_SURVEY, 1
	msgbox Quellgrund_Text_Freund_0, MSGBOX_NPC
	end

Quellgrund_Text_Freund_0:
	.string "Du willst zur Liga. Ich\n"
	.string "will wissen, wer nachts\p"
	.string "über die Brücke läuft.\n"
	.string "Hilfst du mir? Wacholder\p"
	.string "wartet im Quellwald. Geh\n"
	.string "nach Westen!$"

Quellgrund_EventScript_Freund_1:
	msgbox Quellgrund_Text_Freund_1, MSGBOX_NPC
	end

Quellgrund_Text_Freund_1:
	.string "Geh nach Westen über die\n"
	.string "Brücke. Hinter der Station\p"
	.string "liegt der Quellwald.$"

Quellgrund_EventScript_Freund_2:
	msgbox Quellgrund_Text_Freund_2, MSGBOX_NPC
	end

Quellgrund_Text_Freund_2:
	.string "Das Schild am Ostende der\n"
	.string "Brücke! Da habe ich die\p"
	.string "Spur gesehen.$"

Quellgrund_EventScript_Freund_3:
	msgbox Quellgrund_Text_Freund_3, MSGBOX_NPC
	end

Quellgrund_Text_Freund_3:
	.string "Zur Station! Zeig der\n"
	.string "Assistentin, was du am\p"
	.string "Bach entdeckt hast.$"

Quellgrund_EventScript_Freund_4:
	msgbox Quellgrund_Text_Freund_4, MSGBOX_NPC
	end

Quellgrund_Text_Freund_4:
	.string "Mein erster Eintrag im\n"
	.string "Feldbuch! Und dein Name\p"
	.string "steht gleich neben meinem.$"

Quellgrund_EventScript_Bruecke::
	goto_if_ge VAR_QUELLGRUND_SURVEY, 4, Quellgrund_EventScript_Bruecke_4
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellgrund_EventScript_Bruecke_3
	goto_if_ge VAR_QUELLGRUND_SURVEY, 2, Quellgrund_EventScript_Bruecke_2
	msgbox Quellgrund_Text_Bruecke_0, MSGBOX_SIGN
	end

Quellgrund_Text_Bruecke_0:
	.string "ALTE BACHBRÜCKE\n"
	.string "Nach Westen zur Station\p"
	.string "und zum Quellwald.$"

Quellgrund_EventScript_Bruecke_2:
	setvar VAR_QUELLGRUND_SURVEY, 3
	msgbox Quellgrund_Text_Bruecke_2, MSGBOX_SIGN
	end

Quellgrund_Text_Bruecke_2:
	.string "Im Lehm unter dem Schild\n"
	.string "siehst du zwei kleine\p"
	.string "Abdrücke vor jedem großen.\n"
	.string "Die Spur führt zum Wald!\p"
	.string "Berichte der Assistentin\n"
	.string "in der Station davon.$"

Quellgrund_EventScript_Bruecke_3:
	msgbox Quellgrund_Text_Bruecke_3, MSGBOX_SIGN
	end

Quellgrund_Text_Bruecke_3:
	.string "Zwei kleine Abdrücke vor\n"
	.string "jedem großen. Ab zur\p"
	.string "Forschungsstation!$"

Quellgrund_EventScript_Bruecke_4:
	msgbox Quellgrund_Text_Bruecke_4, MSGBOX_SIGN
	end

Quellgrund_Text_Bruecke_4:
	.string "Der Regen hat die Spuren\n"
	.string "fast verwischt.$"

Quellgrund_EventScript_Station::
	msgbox Quellgrund_Text_Station_0, MSGBOX_SIGN
	end

Quellgrund_Text_Station_0:
	.string "FORSCHUNGSSTATION\n"
	.string "Feldnotizen bitte bei der\p"
	.string "Assistentin abgeben.$"

Quellgrund_EventScript_Waldweg::
	msgbox Quellgrund_Text_Waldweg_0, MSGBOX_SIGN
	end

Quellgrund_Text_Waldweg_0:
	.string "QUELLWALD\n"
	.string "Dem Weg nach Westen\p"
	.string "folgen.$"

Quellgrund_EventScript_Nordweg::
	msgbox Quellgrund_Text_Nordweg_0, MSGBOX_SIGN
	end

Quellgrund_Text_Nordweg_0:
	.string "QUELLPFAD\n"
	.string "Wegen Steinschlag\p"
	.string "gesperrt.$"

Quellgrund_EventScript_Karl::
	msgbox Quellgrund_Text_Karl_0, MSGBOX_NPC
	end

Quellgrund_Text_Karl_0:
	.string "Den ersten Balken der\n"
	.string "Brücke habe ich mit meinem\p"
	.string "Vater gelegt.$"

Quellgrund_EventScript_Lale::
	msgbox Quellgrund_Text_Lale_0, MSGBOX_NPC
	end

Quellgrund_Text_Lale_0:
	.string "Deine Mutter hat dir noch\n"
	.string "etwas eingepackt. Sie tut\p"
	.string "nur so, als wäre es wenig.$"

Quellgrund_EventScript_Ida::
	msgbox Quellgrund_Text_Ida_0, MSGBOX_NPC
	end

Quellgrund_Text_Ida_0:
	.string "Vom Dach aus kann ich im\n"
	.string "Winter die Lichter von\p"
	.string "Hohenfels sehen.$"

Quellgrund_EventScript_Tom::
	msgbox Quellgrund_Text_Tom_0, MSGBOX_NPC
	end

Quellgrund_Text_Tom_0:
	.string "Der Nordweg ist dicht. Ich\n"
	.string "komme gerade vom Hang.$"

Quellgrund_EventScript_Selma::
	msgbox Quellgrund_Text_Selma_0, MSGBOX_NPC
	end

Quellgrund_Text_Selma_0:
	.string "Als der Bach zufror, sind\n"
	.string "wir bis zur Station\p"
	.string "geschlittert.$"

Quellgrund_EventScript_Milo::
	msgbox Quellgrund_Text_Milo_0, MSGBOX_NPC
	end

Quellgrund_Text_Milo_0:
	.string "Ich übe leise gehen. Hörst\n"
	.string "du mich noch?$"

Quellgrund_EventScript_Pia::
	msgbox Quellgrund_Text_Pia_0, MSGBOX_NPC
	end

Quellgrund_Text_Pia_0:
	.string "Wenn du mal in der Arena\n"
	.string "stehst, ruf vorher an!$"

Quellgrund_EventScript_Ben::
	msgbox Quellgrund_Text_Ben_0, MSGBOX_NPC
	end

Quellgrund_Text_Ben_0:
	.string "Kein einziger Biss. Aber\n"
	.string "mein Brot ist weg.$"

Quellgrund_EventScript_Rosa::
	msgbox Quellgrund_Text_Rosa_0, MSGBOX_NPC
	end

Quellgrund_Text_Rosa_0:
	.string "Vor Sonnenaufgang gehört\n"
	.string "die Brücke den Tieren.$"

Quellgrund_EventScript_Jan::
	msgbox Quellgrund_Text_Jan_0, MSGBOX_NPC
	end

Quellgrund_Text_Jan_0:
	.string "Früher stand das Dorf\n"
	.string "näher am Wasser. Dann kam\p"
	.string "das Hochwasser.$"

Quellgrund_EventScript_Kira::
	msgbox Quellgrund_Text_Kira_0, MSGBOX_NPC
	end

Quellgrund_Text_Kira_0:
	.string "Ich sammle Steine, die\n"
	.string "aussehen wie Berge. Der\p"
	.string "hier ist fast perfekt.$"
