Schieferweg_MapScripts::
	.byte 0

Schieferweg_Pass::
	msgbox Schieferweg_Text_Pass, MSGBOX_SIGN
	end

Schieferweg_Gleis::
	msgbox Schieferweg_Text_Gleis, MSGBOX_SIGN
	end

Schieferweg_Lehm::
	goto_if_ge VAR_TAL_BOOK, 1, Schieferweg_Schon
	playse SE_PIN
	setvar VAR_TAL_BOOK, 1
	msgbox Schieferweg_Text_Rost, MSGBOX_SIGN
	end
Schieferweg_Schon:
	msgbox Schieferweg_Text_Notiz, MSGBOX_SIGN
	end

Schieferweg_LIO::
	trainerbattle_single TRAINER_TAL_LIO, Schieferweg_Text_LIOHallo, Schieferweg_Text_LIOSieg
	msgbox Schieferweg_Text_LIOTipp, MSGBOX_AUTOCLOSE
	end

Schieferweg_MALIN::
	trainerbattle_single TRAINER_TAL_MALIN, Schieferweg_Text_MALINHallo, Schieferweg_Text_MALINSieg
	msgbox Schieferweg_Text_MALINTipp, MSGBOX_AUTOCLOSE
	end

Schieferweg_SAMI::
	trainerbattle_single TRAINER_TAL_SAMI, Schieferweg_Text_SAMIHallo, Schieferweg_Text_SAMISieg
	msgbox Schieferweg_Text_SAMITipp, MSGBOX_AUTOCLOSE
	end

Schieferweg_INSA::
	trainerbattle_single TRAINER_TAL_INSA, Schieferweg_Text_INSAHallo, Schieferweg_Text_INSASieg
	msgbox Schieferweg_Text_INSATipp, MSGBOX_AUTOCLOSE
	end

Schieferweg_Fels::
	lock
	goto_if_set FLAG_UNUSED_0x26A, Schieferweg_FelsExit
	msgbox Schieferweg_Text_Fels, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE
	goto_if_eq VAR_RESULT, FALSE, Schieferweg_FelsExit
	setflag FLAG_UNUSED_0x26A
	removeobject 5
Schieferweg_FelsExit:
	release
	end

Schieferweg_Erde::
	lock
	goto_if_set FLAG_UNUSED_0x26B, Schieferweg_ErdeExit
	msgbox Schieferweg_Text_Erde, MSGBOX_DEFAULT
	giveitem ITEM_SOFT_SAND
	goto_if_eq VAR_RESULT, FALSE, Schieferweg_ErdeExit
	setflag FLAG_UNUSED_0x26B
	removeobject 6
Schieferweg_ErdeExit:
	release
	end

Schieferweg_Pfiff::
	msgbox Schieferweg_Text_Pfiff, MSGBOX_NPC
	end

Schieferweg_Text_Pass:
	.string "SCHIEFERWEG\p"
	.string "Halte dich am alten Gleis\n"
	.string "links. Der Weg zum Wehr\p"
	.string "ist mit Laternen markiert.$"

Schieferweg_Text_Gleis:
	.string "Ein rostiger Hebel. Jemand\n"
	.string "hat ein Tuch um den Griff\p"
	.string "gebunden, damit er im Wind\n"
	.string "nicht klappert.$"

Schieferweg_Text_Rost:
	.string "Im Schiefer steckt ein\n"
	.string "winziger Abdruck. In den\p"
	.string "Rillen klebt frischer\n"
	.string "Lehm.\p"
	.string "Du zeichnest ihn ins\n"
	.string "Feldbuch.$"

Schieferweg_Text_Notiz:
	.string "Im Feldbuch steht jetzt\n"
	.string "auch die Höhe der\p"
	.string "Fundstelle. Wacholder wäre\n"
	.string "stolz.$"

Schieferweg_Text_LIOHallo:
	.string "Was hält die Steine hier\n"
	.string "oben?$"

Schieferweg_Text_LIOSieg:
	.string "Mein Team jedenfalls\n"
	.string "nicht.$"

Schieferweg_Text_LIOTipp:
	.string "Wurzeln! Eine ganze Wand\n"
	.string "davon, direkt unter uns.$"

Schieferweg_Text_MALINHallo:
	.string "Wenn ich am Gleis laufe,\n"
	.string "bin ich in Gedanken schon\p"
	.string "in der Stadt.$"

Schieferweg_Text_MALINSieg:
	.string "Ich war kurz woanders.$"

Schieferweg_Text_MALINTipp:
	.string "Am Ostufer wachsen Kräuter\n"
	.string "gegen fast alles.$"

Schieferweg_Text_SAMIHallo:
	.string "Dein Partner wirkt müde.\n"
	.string "Willst du trotzdem?$"

Schieferweg_Text_SAMISieg:
	.string "Respekt!$"

Schieferweg_Text_SAMITipp:
	.string "Am Wehr gibts eine warme\n"
	.string "Stube.$"

Schieferweg_Text_INSAHallo:
	.string "Die Lampen zeigen den Weg.\n"
	.string "Auch bei Nebel.$"

Schieferweg_Text_INSASieg:
	.string "Du leuchtest ja richtig.$"

Schieferweg_Text_INSATipp:
	.string "Hast du die alte Messlatte\n"
	.string "am Knick gesehen?$"

Schieferweg_Text_Fels:
	.string "Eine Blechdose mit einem\n"
	.string "roten Kreuz.$"

Schieferweg_Text_Erde:
	.string "Feiner Sand rieselt aus\n"
	.string "einer Felsspalte.$"

Schieferweg_Text_Pfiff:
	.string "Mein letzter Zug ist vor\n"
	.string "zwölf Jahren gefahren. Ich\p"
	.string "komm trotzdem manchmal zum\n"
	.string "Pfeifen her.$"
