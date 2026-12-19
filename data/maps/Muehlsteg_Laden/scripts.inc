Muehlsteg_Laden_MapScripts::
	.byte 0

Muehlsteg_Laden_Shop::
	lock
	faceplayer
	message Muehlsteg_Laden_Text_Kasse
	waitmessage
	pokemart Muehlsteg_Laden_Ware
	msgbox Muehlsteg_Laden_Text_Danke, MSGBOX_DEFAULT
	release
	end
	.align 2
Muehlsteg_Laden_Ware:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	pokemartlistend

Muehlsteg_Laden_Text_Kasse:
	.string "Was fehlt dir noch?$"

Muehlsteg_Laden_Text_Danke:
	.string "Komm gut über den Pass!$"
