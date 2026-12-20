Hohenfels_MapScripts::
	.byte 0

Hohenfels_Brunnen::
	msgbox Hohenfels_Text_Brunnen, MSGBOX_SIGN
	end

Hohenfels_Ort::
	msgbox Hohenfels_Text_Ort, MSGBOX_SIGN
	end

Hohenfels_Arena::
	msgbox Hohenfels_Text_Arena, MSGBOX_SIGN
	end

Hohenfels_Markt::
	msgbox Hohenfels_Text_Markt, MSGBOX_NPC
	end

Hohenfels_Glas::
	msgbox Hohenfels_Text_Glas, MSGBOX_NPC
	end

Hohenfels_Archiv::
	msgbox Hohenfels_Text_Archiv, MSGBOX_NPC
	end

Hohenfels_Stahl::
	msgbox Hohenfels_Text_Stahl, MSGBOX_NPC
	end

Hohenfels_Hilfe::
	msgbox Hohenfels_Text_Hilfe, MSGBOX_NPC
	end

Hohenfels_Namen::
	msgbox Hohenfels_Text_Namen, MSGBOX_NPC
	end

Hohenfels_Eins::
	msgbox Hohenfels_Text_Eins, MSGBOX_NPC
	end

Hohenfels_Mut::
	msgbox Hohenfels_Text_Mut, MSGBOX_NPC
	end

Hohenfels_Text_Brunnen:
	.string "Sechs Quellen speisen\n"
	.string "diesen Brunnen. Sechs\p"
	.string "Staaten halten ihn in\n"
	.string "Stand.\p"
	.string "Die sechste Rinne ist\n"
	.string "staubtrocken.$"

Hohenfels_Text_Ort:
	.string "HOHENFELS\p"
	.string "Arena im Norden, Archiv\n"
	.string "westlich vom Brunnen. Der\p"
	.string "Nordpass führt nach\n"
	.string "Eichfurt.$"

Hohenfels_Text_Arena:
	.string "ARENA HOHENFELS\p"
	.string "Mira, die Glockengießerin.\n"
	.string "Fachgebiet Stahl.$"

Hohenfels_Text_Markt:
	.string "Links kannst du dein Team\n"
	.string "versorgen lassen. Rechts\p"
	.string "kannst du dein Geld\n"
	.string "ausgeben.$"

Hohenfels_Text_Glas:
	.string "Vor einem Jahr konnte ich\n"
	.string "hier noch meine Füße ins\p"
	.string "Wasser halten.$"

Hohenfels_Text_Archiv:
	.string "Der Junge im Archiv? Hat\n"
	.string "schon drei Bleistifte\p"
	.string "durchgeschrieben.$"

Hohenfels_Text_Stahl:
	.string "Zum ersten Mal hier? In\n"
	.string "der Arena musst du deine\p"
	.string "Gegner selbst ansprechen.$"

Hohenfels_Text_Hilfe:
	.string "Ein Feuerpartner? Schön.\n"
	.string "Miras erstes Teammitglied\p"
	.string "steckt Hitze aber gut weg.\n"
	.string "Schau dich am Windgrat um.$"

Hohenfels_Text_Namen:
	.string "Wenn jemand hier geboren\n"
	.string "wird, gießen wir eine\p"
	.string "kleine Glocke.$"

Hohenfels_Text_Eins:
	.string "Jeden Morgen zähle ich die\n"
	.string "Fenster. Heute sind es\p"
	.string "zwei mehr.$"

Hohenfels_Text_Mut:
	.string "Ich habe drei Anläufe\n"
	.string "gebraucht. Mira hat sich\p"
	.string "bei jedem meinen Namen\n"
	.string "gemerkt.$"

Hohenfels_Grenze::
	goto_if_set FLAG_BADGE01_GET, Hohenfels_Brief
	msgbox Hohenfels_Text_Zu, MSGBOX_NPC
	end
Hohenfels_Brief:
	msgbox Hohenfels_Text_Brief, MSGBOX_NPC
	end

Hohenfels_Nord::
	msgbox Hohenfels_Text_Nord, MSGBOX_SIGN
	end

Hohenfels_Text_Zu:
	.string "Der Steig ist gesperrt.\n"
	.string "Die Gießerei prüft die\p"
	.string "Rohre. Frag Mira in der\n"
	.string "Arena.$"

Hohenfels_Text_Brief:
	.string "Ein Notenblatt? Der Junge\n"
	.string "im Archiv sucht genau so\p"
	.string "eins. Westlich vom\n"
	.string "Brunnen.$"

Hohenfels_Text_Nord:
	.string "SCHIEFERWEG\p"
	.string "Zum Nordtor links an der\n"
	.string "Arena vorbei.$"
