Eichfurt_MapScripts::
	.byte 0

Eichfurt_Ort::
	msgbox Eichfurt_Text_Ort, MSGBOX_SIGN
	end

Eichfurt_Arena::
	msgbox Eichfurt_Text_Arena, MSGBOX_SIGN
	end

Eichfurt_Faehre::
	msgbox Eichfurt_Text_Faehre, MSGBOX_SIGN
	end

Eichfurt_Boot::
	msgbox Eichfurt_Text_Boot, MSGBOX_NPC
	end

Eichfurt_Moewe::
	msgbox Eichfurt_Text_Moewe, MSGBOX_NPC
	end

Eichfurt_Kalle::
	msgbox Eichfurt_Text_Kalle, MSGBOX_NPC
	end

Eichfurt_Freund::
	goto_if_set FLAG_BADGE02_GET, Eichfurt_Akte
	goto_if_eq VAR_TAL_FLUSS, 2, Eichfurt_Muede
	msgbox Eichfurt_Text_Schnell, MSGBOX_NPC
	end
Eichfurt_Muede:
	msgbox Eichfurt_Text_Muede, MSGBOX_NPC
	end
Eichfurt_Akte:
	msgbox Eichfurt_Text_Akte, MSGBOX_NPC
	end

Eichfurt_Wert::
	msgbox Eichfurt_Text_Wert, MSGBOX_NPC
	end

Eichfurt_Tausch::
	msgbox Eichfurt_Text_Tausch, MSGBOX_NPC
	end

Eichfurt_Text_Ort:
	.string "EICHFURT\p"
	.string "Heilhaus links, Markt\n"
	.string "rechts. Die Schleusen-\p"
	.string "Arena liegt im Nordosten.$"

Eichfurt_Text_Arena:
	.string "SCHLEUSEN-ARENA\p"
	.string "Nela, Schleusenmeisterin.\n"
	.string "Wasser. Besucher bitte\p"
	.string "trockene Socken\n"
	.string "mitbringen.$"

Eichfurt_Text_Faehre:
	.string "Die Fähre ist zur\n"
	.string "Reparatur in der Werft.\p"
	.string "Auf dem Anleger döst eine\n"
	.string "Möwe.$"

Eichfurt_Text_Boot:
	.string "Mein Vater hat jeden Nagel\n"
	.string "im Steg zweimal\p"
	.string "eingeschlagen. Der zweite\n"
	.string "Schlag war für die\p"
	.string "Akustik.$"

Eichfurt_Text_Moewe:
	.string "Ich gebe ihr seit drei\n"
	.string "Wochen einen Namen. Jeden\p"
	.string "Morgen ist es eine andere\n"
	.string "Möwe.$"

Eichfurt_Text_Kalle:
	.string "Das Sofa? Das hat Nela mir\n"
	.string "zum Geburtstag ersetzt.\p"
	.string "Ein Schlauchboot zum\n"
	.string "Aufblasen. Sehr witzig,\p"
	.string "große Schwester.$"

Eichfurt_Text_Schnell:
	.string "Ich war in der Mühle. Der\n"
	.string "Bäcker hat uns einen\p"
	.string "ganzen Laib in die Hand\n"
	.string "gedrückt. Dabei fällt\p"
	.string "heute seine Schicht aus.\p"
	.string "Nela wartet drüben am\n"
	.string "Nordostufer.$"

Eichfurt_Text_Muede:
	.string "Wenn ich bei Nela gähne,\n"
	.string "tritt mir bitte auf den\p"
	.string "Fuß.\p"
	.string "Und danke, dass du mich\n"
	.string "hast schlafen lassen.$"

Eichfurt_Text_Akte:
	.string "Ich hab uns beide als\n"
	.string "Verfasser eingetragen.\p"
	.string "Zwei Orden für dich, mein\n"
	.string "erster Bericht. Ich seh\p"
	.string "uns schon auf der\n"
	.string "Titelseite.\p"
	.string "Übrigens, das Haus am See\n"
	.string "kann ich mir immer noch\p"
	.string "nicht leisten.\p"
	.string "Schau noch mal am Baum im\n"
	.string "Quellwald nach. Ich\p"
	.string "glaube, da war noch\n"
	.string "jemand.$"

Eichfurt_Text_Wert:
	.string "Früher wurde an jedem\n"
	.string "Pfahl ein Boot\p"
	.string "festgemacht. Heute werden\n"
	.string "es immer weniger.$"

Eichfurt_Text_Tausch:
	.string "Elektro gegen Wasser\n"
	.string "klingt gut. Nela kennt den\p"
	.string "Trick auch. Ich würde noch\n"
	.string "etwas Grünes mitnehmen.$"
