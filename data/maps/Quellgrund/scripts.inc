Quellgrund_MapScripts::
	.byte 0

Quellgrund_Station::
	msgbox Quellgrund_Text_Station, MSGBOX_SIGN
	end

Quellgrund_Norden::
	msgbox Quellgrund_Text_Norden, MSGBOX_SIGN
	end

Quellgrund_Wacht::
	msgbox Quellgrund_Text_Wacht, MSGBOX_NPC
	end

Quellgrund_Karl::
	msgbox Quellgrund_Text_Karl, MSGBOX_NPC
	end

Quellgrund_Lale::
	msgbox Quellgrund_Text_Lale, MSGBOX_NPC
	end

Quellgrund_Ida::
	msgbox Quellgrund_Text_Ida, MSGBOX_NPC
	end

Quellgrund_Tom::
	msgbox Quellgrund_Text_Tom, MSGBOX_NPC
	end

Quellgrund_Selma::
	msgbox Quellgrund_Text_Selma, MSGBOX_NPC
	end

Quellgrund_Milo::
	msgbox Quellgrund_Text_Milo, MSGBOX_NPC
	end

Quellgrund_Pia::
	msgbox Quellgrund_Text_Pia, MSGBOX_NPC
	end

Quellgrund_Ben::
	msgbox Quellgrund_Text_Ben, MSGBOX_NPC
	end

Quellgrund_Rosa::
	msgbox Quellgrund_Text_Rosa, MSGBOX_NPC
	end

Quellgrund_Jan::
	msgbox Quellgrund_Text_Jan, MSGBOX_NPC
	end

Quellgrund_Kira::
	msgbox Quellgrund_Text_Kira, MSGBOX_NPC
	end

Quellgrund_Freund::
	goto_if_set FLAG_BADGE01_GET, Quellgrund_Brief
	goto_if_set FLAG_SYS_POKEMON_GET, Quellgrund_Reise
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellgrund_Wald
	goto_if_eq VAR_QUELLGRUND_SURVEY, 2, Quellgrund_Zeichen
	setvar VAR_QUELLGRUND_SURVEY, 2
	msgbox Quellgrund_Text_Steine, MSGBOX_NPC
	end
Quellgrund_Zeichen:
	msgbox Quellgrund_Text_Schild, MSGBOX_NPC
	end
Quellgrund_Wald:
	msgbox Quellgrund_Text_Weiter, MSGBOX_NPC
	end
Quellgrund_Reise:
	msgbox Quellgrund_Text_Pass, MSGBOX_NPC
	end
Quellgrund_Brief:
	msgbox Quellgrund_Text_Abend, MSGBOX_NPC
	end

Quellgrund_Spur::
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellgrund_Weg
	goto_if_lt VAR_QUELLGRUND_SURVEY, 2, Quellgrund_Schild
	setvar VAR_QUELLGRUND_SURVEY, 3
	playse SE_PIN
	msgbox Quellgrund_Text_Fuss, MSGBOX_SIGN
	end
Quellgrund_Weg:
	msgbox Quellgrund_Text_Regen, MSGBOX_SIGN
	end
Quellgrund_Schild:
	msgbox Quellgrund_Text_Wegweiser, MSGBOX_SIGN
	end

Quellgrund_Text_Station:
	.string "Forschungsstation am Bach.\n"
	.string "Ab hier nach Westen zum\p"
	.string "Quellwald.$"

Quellgrund_Text_Norden:
	.string "QUELLPFAD\p"
	.string "Über die Stege nach\n"
	.string "Mühlsteg. Am ersten Steg\p"
	.string "wartet Jon.$"

Quellgrund_Text_Wacht:
	.string "Ohne Partner darfst du\n"
	.string "hier noch nicht hoch.\p"
	.string "Wacholder ist im\n"
	.string "Quellwald.$"

Quellgrund_Text_Karl:
	.string "Mein Vater hat den Steg\n"
	.string "gebaut. An der linken\p"
	.string "Bohle erkennst du noch\n"
	.string "seine Säge.$"

Quellgrund_Text_Lale:
	.string "Du bist ja schon auf den\n"
	.string "Beinen. Dein Freund war\p"
	.string "vor Sonnenaufgang hier.$"

Quellgrund_Text_Ida:
	.string "Bei klarem Wetter sehe ich\n"
	.string "die Türme von Hohenfels.$"

Quellgrund_Text_Tom:
	.string "Hinter Mühlsteg wechselt\n"
	.string "der Wind. Da hilft kein\p"
	.string "Schirm.$"

Quellgrund_Text_Selma:
	.string "Im Winter sind wir auf dem\n"
	.string "Bach bis zur Station\p"
	.string "geschlittert.$"

Quellgrund_Text_Milo:
	.string "Hörst du meine Schritte?\n"
	.string "Mist. Noch mal.$"

Quellgrund_Text_Pia:
	.string "Wenn du in der Arena\n"
	.string "stehst, ruf vorher an!$"

Quellgrund_Text_Ben:
	.string "Kein einziger Biss. Aber\n"
	.string "mein Brot ist weg.$"

Quellgrund_Text_Rosa:
	.string "Am Bach darf man auch\n"
	.string "einfach mal sitzen.$"

Quellgrund_Text_Jan:
	.string "Früher stand das Dorf\n"
	.string "näher am Wasser. Dann kam\p"
	.string "das Hochwasser.$"

Quellgrund_Text_Kira:
	.string "Ich sammle Steine, die\n"
	.string "aussehen wie Berge.$"

Quellgrund_Text_Steine:
	.string "Du lebst ja! Ich hatte nur\n"
	.string "noch einen Apfel zum\p"
	.string "Werfen.\p"
	.string "Am Ostufer der Brücke sind\n"
	.string "Spuren im Lehm. Schau\p"
	.string "direkt unters Schild.\p"
	.string "Wacholder ist schon auf\n"
	.string "der Lichtung. Ich hol mein\p"
	.string "Feldbuch.$"

Quellgrund_Text_Schild:
	.string "Am Ostufer der Brücke.\n"
	.string "Unter dem Schild. Lauf\p"
	.string "bloß nicht mitten durch!$"

Quellgrund_Text_Weiter:
	.string "Du hast sie gefunden? Dann\n"
	.string "schnell zurück zu\p"
	.string "Wacholder in den Wald.$"

Quellgrund_Text_Pass:
	.string "Ich bleibe noch am Bach.\n"
	.string "Du nimmst den Nordweg. Wir\p"
	.string "sehen uns oben!$"

Quellgrund_Text_Abend:
	.string "Wie schwer ist so ein\n"
	.string "Orden eigentlich? Darf ich\p"
	.string "ihn kurz halten?\p"
	.string "Nur bis zur Brücke. Dann\n"
	.string "kriegst du ihn wieder.$"

Quellgrund_Text_Fuss:
	.string "Zwei kleine Abdrücke vor\n"
	.string "jedem großen. Hinter der\p"
	.string "letzten Bohle liegen sie\n"
	.string "nebeneinander.\p"
	.string "Zurück zu Wacholder auf\n"
	.string "die Lichtung!$"

Quellgrund_Text_Regen:
	.string "Der Regen füllt die\n"
	.string "Abdrücke. Ein paar Tropfen\p"
	.string "noch und alles ist glatt.$"

Quellgrund_Text_Wegweiser:
	.string "ALTE BACHBRÜCKE\p"
	.string "Nach Westen zur Station\n"
	.string "und zum Quellwald.$"
