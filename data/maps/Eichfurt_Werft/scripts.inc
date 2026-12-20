Eichfurt_Werft_MapScripts::
	.byte 0

Eichfurt_Werft_Zimmermann::
	lock
	faceplayer
	goto_if_set FLAG_UNUSED_0x271, Eichfurt_Werft_No
	goto_if_ne VAR_TAL_LETTER, 2, Eichfurt_Werft_Weg
	msgbox Eichfurt_Werft_Text_Post, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, Eichfurt_Werft_End
	setflag FLAG_UNUSED_0x271
Eichfurt_Werft_No:
	msgbox Eichfurt_Werft_Text_Da, MSGBOX_DEFAULT
	release
	end
Eichfurt_Werft_Weg:
	msgbox Eichfurt_Werft_Text_Weg, MSGBOX_DEFAULT
Eichfurt_Werft_End:
	release
	end

Eichfurt_Werft_Eiche::
	msgbox Eichfurt_Werft_Text_Eiche, MSGBOX_NPC
	end

Eichfurt_Werft_Text_Post:
	.string "Du hast den Brief zur\n"
	.string "Mühle gebracht? Meine\p"
	.string "Schwester ist gestern\n"
	.string "angekommen. Die alte Dame\p"
	.string "hat extra den Ofen\n"
	.string "angeheizt.\p"
	.string "Hier, das ist noch von\n"
	.string "meiner letzten Fahrt.$"

Eichfurt_Werft_Text_Da:
	.string "Jetzt ist der Tisch an der\n"
	.string "Mühle endlich wieder zu\p"
	.string "klein.$"

Eichfurt_Werft_Text_Weg:
	.string "Der Brief an meine Mutter\n"
	.string "ist beim zweiten Steg am\p"
	.string "Quellpfad verloren\n"
	.string "gegangen. Du kommst da\p"
	.string "nicht zufällig vorbei?$"

Eichfurt_Werft_Text_Eiche:
	.string "Der älteste Baum der Stadt\n"
	.string "ist ein Boot. Opa hat ihn\p"
	.string "damals noch im Wald\n"
	.string "gekannt.$"
