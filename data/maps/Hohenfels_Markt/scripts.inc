Hohenfels_Markt_MapScripts::
	.byte 0

Hohenfels_Markt_Shop::
	lock
	faceplayer
	message Hohenfels_Markt_Text_Kasse
	waitmessage
	pokemart Hohenfels_Markt_Ware
	msgbox Hohenfels_Markt_Text_Danke, MSGBOX_DEFAULT
	release
	end
	.align 2
Hohenfels_Markt_Ware:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	pokemartlistend

Hohenfels_Markt_Text_Kasse:
	.string "Was fehlt dir noch?$"

Hohenfels_Markt_Text_Danke:
	.string "Komm gut über den Pass!$"
