Quellgrund_Station_MapScripts::
	.byte 0

Quellgrund_Station_Kartograf::
	msgbox Quellgrund_Station_Text_Kartograf, MSGBOX_NPC
	end

Quellgrund_Station_Assistenz::
	goto_if_set FLAG_SYS_POKEMON_GET, Quellgrund_Station_Rast
	goto_if_ge VAR_QUELLGRUND_SURVEY, 3, Quellgrund_Station_Hinweis
	msgbox Quellgrund_Station_Text_Tee, MSGBOX_NPC
	end
Quellgrund_Station_Hinweis:
	msgbox Quellgrund_Station_Text_Notiz, MSGBOX_NPC
	end

Quellgrund_Station_Rast::
	lock
	faceplayer
	msgbox Quellgrund_Station_Text_Bank, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Quellgrund_Station_Text_Los, MSGBOX_DEFAULT
	release
	end

Quellgrund_Station_Text_Kartograf:
	.string "Auf meinen Karten ist der\n"
	.string "Bach gerade. Er weiß\p"
	.string "leider nichts davon.$"

Quellgrund_Station_Text_Tee:
	.string "Sein Tee steht noch hier.\n"
	.string "Im Wald vergisst er sogar,\p"
	.string "dass er Durst hat.$"

Quellgrund_Station_Text_Notiz:
	.string "Zwei kleine Abdrücke? Das\n"
	.string "musst du ihm selbst\p"
	.string "erzählen. Die Lichtung\n"
	.string "liegt westlich von hier.$"

Quellgrund_Station_Text_Bank:
	.string "Setz dich kurz. Ich\n"
	.string "kümmere mich um dein Team.$"

Quellgrund_Station_Text_Los:
	.string "Alle wieder fit. Gute\n"
	.string "Reise!$"
