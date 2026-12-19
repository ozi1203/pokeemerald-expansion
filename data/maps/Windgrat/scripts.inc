Windgrat_MapScripts::
	.byte 0

Windgrat_PIT::
	trainerbattle_single TRAINER_TAL_PIT, Windgrat_Text_PITStart, Windgrat_Text_PITEnd
	msgbox Windgrat_Text_PITAfter, MSGBOX_AUTOCLOSE
	end

Windgrat_NELL::
	trainerbattle_single TRAINER_TAL_NELL, Windgrat_Text_NELLStart, Windgrat_Text_NELLEnd
	msgbox Windgrat_Text_NELLAfter, MSGBOX_AUTOCLOSE
	end

Windgrat_ARNE::
	trainerbattle_single TRAINER_TAL_ARNE, Windgrat_Text_ARNEStart, Windgrat_Text_ARNEEnd
	msgbox Windgrat_Text_ARNEAfter, MSGBOX_AUTOCLOSE
	end

Windgrat_Rast::
	lock
	faceplayer
	msgbox Windgrat_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreen 1
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen 0
	msgbox Windgrat_Text_Los, MSGBOX_DEFAULT
	release
	end

Windgrat_Kiste::
	lock
	goto_if_set FLAG_UNUSED_0x266, Windgrat_KisteExit
	msgbox Windgrat_Text_Kiste, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION
	goto_if_eq VAR_RESULT, FALSE, Windgrat_KisteExit
	setflag FLAG_UNUSED_0x266
	removeobject 5
Windgrat_KisteExit:
	release
	end

Windgrat_Dose::
	lock
	goto_if_set FLAG_UNUSED_0x267, Windgrat_DoseExit
	msgbox Windgrat_Text_Dose, MSGBOX_DEFAULT
	giveitem ITEM_REVIVE
	goto_if_eq VAR_RESULT, FALSE, Windgrat_DoseExit
	setflag FLAG_UNUSED_0x267
	removeobject 6
Windgrat_DoseExit:
	release
	end

Windgrat_Ort::
	msgbox Windgrat_Text_Ort, MSGBOX_SIGN
	end

Windgrat_Blick::
	msgbox Windgrat_Text_Blick, MSGBOX_SIGN
	end

Windgrat_Glocke::
	playse SE_NOTE_G
	delay 20
	playse SE_NOTE_C_HIGH
	goto_if_ge VAR_TAL_BELL, 1, Windgrat_Echo
	setvar VAR_TAL_BELL, 1
Windgrat_Echo:
	msgbox Windgrat_Text_Echo, MSGBOX_SIGN
	end

Windgrat_Text_PITStart:
	.string "Das Zelt steht jetzt. Für\n"
	.string "einen Kampf ist noch Zeit.$"

Windgrat_Text_PITEnd:
	.string "Mein Zelt! Wo ist es hin?$"

Windgrat_Text_PITAfter:
	.string "Beim nächsten Mal nehme\n"
	.string "ich längere Heringe.$"

Windgrat_Text_NELLStart:
	.string "Der Wind pfeift hier in\n"
	.string "zwei Tönen. Hör mal.$"

Windgrat_Text_NELLEnd:
	.string "Drei, wenn ich mitzähle.$"

Windgrat_Text_NELLAfter:
	.string "Manchmal antwortet die\n"
	.string "Gießerei aus der Stadt.$"

Windgrat_Text_ARNEStart:
	.string "Letzte Kehre. Mein Team\n"
	.string "hat noch Luft. Deins auch?$"

Windgrat_Text_ARNEEnd:
	.string "Ich muss mich hinsetzen.$"

Windgrat_Text_ARNEAfter:
	.string "Für Stahl brauchst du\n"
	.string "Feuer, Boden oder Kampf.$"

Windgrat_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Windgrat_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"

Windgrat_Text_Kiste:
	.string "Die Kiste trägt das Wappen\n"
	.string "von Hohenfels.$"

Windgrat_Text_Dose:
	.string "Die Dose klappert leise.$"

Windgrat_Text_Ort:
	.string "WINDGRAT\p"
	.string "Unterstand an der\n"
	.string "mittleren Kehre. Auf lose\p"
	.string "Steine achten!$"

Windgrat_Text_Blick:
	.string "Unter dir liegt Hohenfels.\n"
	.string "Die Abendsonne spiegelt\p"
	.string "sich in Hunderten\n"
	.string "Fenstern.$"

Windgrat_Text_Echo:
	.string "Eine alte Glocke. Zwei\n"
	.string "Töne hängen in der Luft.\p"
	.string "Aus der Stadt antwortet\n"
	.string "ein dritter.$"
