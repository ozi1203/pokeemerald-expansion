Quellpfad_MapScripts::
	.byte 0

Quellpfad_JON::
	trainerbattle_single TRAINER_TAL_JON, Quellpfad_Text_JONStart, Quellpfad_Text_JONEnd
	msgbox Quellpfad_Text_JONAfter, MSGBOX_AUTOCLOSE
	end

Quellpfad_INA::
	trainerbattle_single TRAINER_TAL_INA, Quellpfad_Text_INAStart, Quellpfad_Text_INAEnd
	msgbox Quellpfad_Text_INAAfter, MSGBOX_AUTOCLOSE
	end

Quellpfad_UDO::
	trainerbattle_single TRAINER_TAL_UDO, Quellpfad_Text_UDOStart, Quellpfad_Text_UDOEnd
	msgbox Quellpfad_Text_UDOAfter, MSGBOX_AUTOCLOSE
	end

Quellpfad_Sued::
	msgbox Quellpfad_Text_Sued, MSGBOX_SIGN
	end

Quellpfad_Abzweig::
	msgbox Quellpfad_Text_Abzweig, MSGBOX_SIGN
	end

Quellpfad_Angler::
	msgbox Quellpfad_Text_Angler, MSGBOX_NPC
	end

Quellpfad_Rast::
	lock
	faceplayer
	msgbox Quellpfad_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreen 1
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen 0
	msgbox Quellpfad_Text_Los, MSGBOX_DEFAULT
	release
	end

Quellpfad_Sack::
	lock
	goto_if_set FLAG_UNUSED_0x264, Quellpfad_SackExit
	msgbox Quellpfad_Text_Sack, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION
	goto_if_eq VAR_RESULT, FALSE, Quellpfad_SackExit
	setflag FLAG_UNUSED_0x264
	removeobject 6
Quellpfad_SackExit:
	release
	end

Quellpfad_Tuch::
	lock
	goto_if_set FLAG_UNUSED_0x265, Quellpfad_TuchExit
	msgbox Quellpfad_Text_Tuch, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL
	goto_if_eq VAR_RESULT, FALSE, Quellpfad_TuchExit
	setflag FLAG_UNUSED_0x265
	removeobject 7
Quellpfad_TuchExit:
	release
	end

Quellpfad_Fund::
	msgbox Quellpfad_Text_Fund, MSGBOX_SIGN
	end

Quellpfad_Etui::
	goto_if_ge VAR_TAL_LETTER, 1, Quellpfad_Leer
	setvar VAR_TAL_LETTER, 1
	msgbox Quellpfad_Text_Band, MSGBOX_SIGN
	end
Quellpfad_Leer:
	msgbox Quellpfad_Text_Leere, MSGBOX_SIGN
	end

Quellpfad_Text_JONStart:
	.string "Ich wollte nur bis zur\n"
	.string "Kurve. Und dann kam da\p"
	.string "noch eine.$"

Quellpfad_Text_JONEnd:
	.string "Noch eine Runde? Morgen!$"

Quellpfad_Text_JONAfter:
	.string "Hinter der Kurve kannst du\n"
	.string "am Bach trainieren.$"

Quellpfad_Text_INAStart:
	.string "Warte. Meine Hände zittern\n"
	.string "noch. Okay. Jetzt!$"

Quellpfad_Text_INAEnd:
	.string "Jetzt zittern sie erst\n"
	.string "recht.$"

Quellpfad_Text_INAAfter:
	.string "Ein bisschen Angst gehört\n"
	.string "wohl dazu.$"

Quellpfad_Text_UDOStart:
	.string "Wenn du hier gewinnst,\n"
	.string "trage ich meinen Rucksack\p"
	.string "selbst.$"

Quellpfad_Text_UDOEnd:
	.string "War einen Versuch wert.$"

Quellpfad_Text_UDOAfter:
	.string "Das rote Kreuz im Dorf ist\n"
	.string "kaum zu übersehen.$"

Quellpfad_Text_Sued:
	.string "QUELLPFAD\p"
	.string "Vier Stege bis Mühlsteg.\n"
	.string "Im hohen Gras leben wilde\p"
	.string "Pokémon.$"

Quellpfad_Text_Abzweig:
	.string "Am dritten Steg rechts\n"
	.string "halten. Bei Hochwasser ist\p"
	.string "der Uferpfad gesperrt.$"

Quellpfad_Text_Angler:
	.string "Die Forellen kenne ich\n"
	.string "alle. Nur dieser rote\p"
	.string "Schwimmer gehört keinem\n"
	.string "von uns.$"

Quellpfad_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Quellpfad_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"

Quellpfad_Text_Sack:
	.string "Ein trockener Beutel im\n"
	.string "Farn.$"

Quellpfad_Text_Tuch:
	.string "Hier hat jemand sein Lager\n"
	.string "aufgeschlagen.$"

Quellpfad_Text_Fund:
	.string "Unter dem Stein ist ein\n"
	.string "Schachbrett eingeritzt.\p"
	.string "Ein Springer steht allein\n"
	.string "auf e5.$"

Quellpfad_Text_Band:
	.string "Ein Brief mit einem blauen\n"
	.string "Band. Auf dem Umschlag\p"
	.string "steht: An die\n"
	.string "Müllerfamilie in Mühlsteg.\p"
	.string "Du steckst ihn ein.$"

Quellpfad_Text_Leere:
	.string "Nur ein paar trockene\n"
	.string "Blätter.$"
