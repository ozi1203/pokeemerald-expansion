Erlenau_MapScripts::
	.byte 0

Erlenau_Ort::
	msgbox Erlenau_Text_Ort, MSGBOX_SIGN
	end

Erlenau_Boot::
	msgbox Erlenau_Text_Boot, MSGBOX_SIGN
	end

Erlenau_Pause::
	lock
	faceplayer
	msgbox Erlenau_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Erlenau_Text_Los, MSGBOX_DEFAULT
	release
	end

Erlenau_ANNE::
	trainerbattle_single TRAINER_TAL_ANNE, Erlenau_Text_ANNEHallo, Erlenau_Text_ANNESieg
	msgbox Erlenau_Text_ANNETipp, MSGBOX_AUTOCLOSE
	end

Erlenau_ILO::
	trainerbattle_single TRAINER_TAL_ILO, Erlenau_Text_ILOHallo, Erlenau_Text_ILOSieg
	msgbox Erlenau_Text_ILOTipp, MSGBOX_AUTOCLOSE
	end

Erlenau_TIM::
	trainerbattle_single TRAINER_TAL_TIM, Erlenau_Text_TIMHallo, Erlenau_Text_TIMSieg
	msgbox Erlenau_Text_TIMTipp, MSGBOX_AUTOCLOSE
	end

Erlenau_MAJA::
	trainerbattle_single TRAINER_TAL_MAJA, Erlenau_Text_MAJAHallo, Erlenau_Text_MAJASieg
	msgbox Erlenau_Text_MAJATipp, MSGBOX_AUTOCLOSE
	end

Erlenau_Insel::
	lock
	goto_if_set FLAG_UNUSED_0x26F, Erlenau_InselExit
	msgbox Erlenau_Text_Insel, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL
	goto_if_eq VAR_RESULT, FALSE, Erlenau_InselExit
	setflag FLAG_UNUSED_0x26F
	removeobject 6
Erlenau_InselExit:
	release
	end

Erlenau_Dose::
	lock
	goto_if_set FLAG_UNUSED_0x270, Erlenau_DoseExit
	msgbox Erlenau_Text_Dose, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_POTION
	goto_if_eq VAR_RESULT, FALSE, Erlenau_DoseExit
	setflag FLAG_UNUSED_0x270
	removeobject 7
Erlenau_DoseExit:
	release
	end

Erlenau_Text_Ort:
	.string "ERLENAU\p"
	.string "Zum Schilfhafen von\n"
	.string "Eichfurt über die beiden\p"
	.string "Holzstege.$"

Erlenau_Text_Boot:
	.string "Ein kleines Boot liegt\n"
	.string "kopfüber am Ufer. An der\p"
	.string "Unterseite kleben sechs\n"
	.string "bunte Fahrkarten.$"

Erlenau_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Erlenau_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"

Erlenau_Text_ANNEHallo:
	.string "Ich hör das Wasser wieder.\n"
	.string "Ihr auch?$"

Erlenau_Text_ANNESieg:
	.string "Was für eine Welle!$"

Erlenau_Text_ANNETipp:
	.string "Wasser hat mit Pflanzen so\n"
	.string "seine Schwierigkeiten.$"

Erlenau_Text_ILOHallo:
	.string "Bis hierher und keinen\n"
	.string "Schritt weiter. So sagt\p"
	.string "Nela das immer.$"

Erlenau_Text_ILOSieg:
	.string "Äh. Du darfst weiter.$"

Erlenau_Text_ILOTipp:
	.string "Dreh in der Arena zuerst\n"
	.string "am Einlass.$"

Erlenau_Text_TIMHallo:
	.string "Endlich jemand, der\n"
	.string "anbeißt.$"

Erlenau_Text_TIMSieg:
	.string "Und gleich reißt die\n"
	.string "Leine.$"

Erlenau_Text_TIMTipp:
	.string "Am Hafen findest du die\n"
	.string "lustigsten Leute.$"

Erlenau_Text_MAJAHallo:
	.string "Ich hab das Boot vor dem\n"
	.string "Regen hergebracht. Hilfst\p"
	.string "du beim Tragen?$"

Erlenau_Text_MAJASieg:
	.string "Na, jetzt bin ich platt.$"

Erlenau_Text_MAJATipp:
	.string "Ach, es liegt ganz gut da.$"

Erlenau_Text_Insel:
	.string "Eine Dose im Wurzelwerk.$"

Erlenau_Text_Dose:
	.string "Noch unversehrt. Das\n"
	.string "Verfallsdatum war gestern.$"
