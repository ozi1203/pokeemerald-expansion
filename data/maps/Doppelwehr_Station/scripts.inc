Doppelwehr_Station_MapScripts::
	.byte 0

Doppelwehr_Station_Hilfe::
	lock
	faceplayer
	msgbox Doppelwehr_Station_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Doppelwehr_Station_Text_Los, MSGBOX_DEFAULT
	release
	end

Doppelwehr_Station_Heft::
	lock
	faceplayer
	goto_if_ge VAR_TAL_BOOK, 2, Doppelwehr_Station_Ende
	goto_if_lt VAR_TAL_BOOK, 1, Doppelwehr_Station_Suche
	msgbox Doppelwehr_Station_Text_Fund, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, FALSE, Doppelwehr_Station_Aus
	setvar VAR_TAL_BOOK, 2
Doppelwehr_Station_Ende:
	msgbox Doppelwehr_Station_Text_Heft, MSGBOX_DEFAULT
	release
	end
Doppelwehr_Station_Suche:
	msgbox Doppelwehr_Station_Text_Suche, MSGBOX_DEFAULT
Doppelwehr_Station_Aus:
	release
	end

Doppelwehr_Station_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Doppelwehr_Station_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"

Doppelwehr_Station_Text_Fund:
	.string "Deine Zeichnung! Die\n"
	.string "Jungen sind also doch über\p"
	.string "den Pass gekommen.\p"
	.string "Nimm das. Du bist mit\n"
	.string "leichterem Gepäck wohl\p"
	.string "schneller als ich.$"

Doppelwehr_Station_Text_Heft:
	.string "Ich hab deine Zeichnung\n"
	.string "ganz vorn ins Buch\p"
	.string "geklebt. Gleich unter\n"
	.string "meinem Namen steht deiner.$"

Doppelwehr_Station_Text_Suche:
	.string "Hinter der letzten Laterne\n"
	.string "am Schieferweg steht eine\p"
	.string "Messlatte. Könntest du mir\n"
	.string "die Spur dort abzeichnen?$"
