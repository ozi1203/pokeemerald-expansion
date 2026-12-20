Eichfurt_Markt_MapScripts::
	.byte 0

Eichfurt_Markt_Shop::
	lock
	faceplayer
	message Eichfurt_Markt_Text_Kasse
	waitmessage
	pokemart Eichfurt_Markt_Ware
	msgbox Eichfurt_Markt_Text_Danke, MSGBOX_DEFAULT
	release
	end
	.align 2
Eichfurt_Markt_Ware:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_REPEL
	pokemartlistend

Eichfurt_Markt_Text_Kasse:
	.string "Was fehlt dir noch?$"

Eichfurt_Markt_Text_Danke:
	.string "Grüß mir den Hafen!$"
