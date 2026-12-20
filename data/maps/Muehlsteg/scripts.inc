Muehlsteg_MapScripts::
	.byte 0

Muehlsteg_Freund::
	goto_if_set FLAG_BADGE02_GET, Muehlsteg_Post
	goto_if_set FLAG_UNUSED_0x268, Muehlsteg_PassFrei
	msgbox Muehlsteg_Text_Halt, MSGBOX_NPC
	end
Muehlsteg_PassFrei:
	msgbox Muehlsteg_Text_Auf, MSGBOX_NPC
	end
Muehlsteg_Post:
	msgbox Muehlsteg_Text_Wach, MSGBOX_NPC
	end


Muehlsteg_Weg::
	msgbox Muehlsteg_Text_Weg, MSGBOX_NPC
	end

Muehlsteg_Muehle::
	msgbox Muehlsteg_Text_Muehle, MSGBOX_NPC
	end

Muehlsteg_Ort::
	msgbox Muehlsteg_Text_Ort, MSGBOX_SIGN
	end

Muehlsteg_Pass::
	msgbox Muehlsteg_Text_Pass, MSGBOX_SIGN
	end

Muehlsteg_Stein::
	msgbox Muehlsteg_Text_Stein, MSGBOX_SIGN
	end

Muehlsteg_Text_Freund:
	.string "Da bist du ja! Ich habe\n"
	.string "die Abdrücke mit denen\p"
	.string "hier verglichen.\p"
	.string "Gleiche Spur. Drei Wochen\n"
	.string "früher als sonst. Ich gehe\p"
	.string "zum Archiv in Hohenfels.$"

Muehlsteg_Text_Weg:
	.string "Meine Mutter hat das rote\n"
	.string "Kreuz gemalt. Die haben da\p"
	.string "drin auch ein Bett für\n"
	.string "dich.$"

Muehlsteg_Text_Muehle:
	.string "Wirf mal einen Blick in\n"
	.string "die Mühle. Die alte Dame\p"
	.string "wartet auf Post.$"

Muehlsteg_Text_Ort:
	.string "MÜHLSTEG\p"
	.string "Die Mühle liegt westlich\n"
	.string "der Brücke. Sprich dort\p"
	.string "mit dem Bäcker. Heilhaus\n"
	.string "und Laden im Osten.$"

Muehlsteg_Text_Pass:
	.string "Windgrat nach Hohenfels.\n"
	.string "Hinter dem Schuppen\p"
	.string "beginnt der Aufstieg.$"

Muehlsteg_Text_Stein:
	.string "Eine Messlatte voller\n"
	.string "Kerben. Die jüngste reicht\p"
	.string "dir kaum bis ans Knie.$"

Muehlsteg_Mehl::
	msgbox Muehlsteg_Text_Rad, MSGBOX_NPC
	end

Muehlsteg_Text_Rad:
	.string "Das Mühlrad steht. Mitten\n"
	.string "im Backen! Dein Freund\p"
	.string "braucht dich drüben in der\n"
	.string "Mühle. Über die Brücke\p"
	.string "nach links.$"

Muehlsteg_Text_Halt:
	.string "Die Mühle steht seit heute\n"
	.string "früh. Am Rad hängt etwas\p"
	.string "fest. Siehst du mit dem\n"
	.string "Bäcker nach?$"

Muehlsteg_Text_Auf:
	.string "Drei Wochen zu früh. So\n"
	.string "früh ziehen sie sonst nie\p"
	.string "durch.\p"
	.string "Ich sehe mal nach, ob das\n"
	.string "schon mal passiert ist.\p"
	.string "Wir sehen uns im Archiv in\n"
	.string "Hohenfels!$"

Muehlsteg_Text_Wach:
	.string "Neulich wollte ich wissen,\n"
	.string "wie weit wir von zu Hause\p"
	.string "weg sind. Dann hab ich das\n"
	.string "Brot gerochen.$"
