# Quellgrund 0.3

Der Zweig `quellgrund/v0.3` enthält das Dorf direkt als Teil des Spiels. Die Installationsskripte 0.1 und 0.2 gehören zu den früheren Prototypen. Bitte auf diesem Zweig **keines davon ausführen**. Sie würden Karten und Dialoge überschreiben.

## Im bisherigen Codespace testen

Im Hauptordner des bisherigen Projekts einmal ausführen. Git legt eine getrennte Arbeitskopie im Ordner `Quellgrund-V3` an. So bleiben auch lokal geänderte V2-Dateien erhalten.

```bash
git fetch origin quellgrund/v0.3 && git worktree add --detach Quellgrund-V3 FETCH_HEAD && make -C Quellgrund-V3 -j2
```

Danach im Dateibaum `Quellgrund-V3/pokeemerald.gba` herunterladen. Für Delta einen eigenen Dateinamen wählen, den bisherigen Spielstand sichern und **Neues Spiel** starten. Im neuen Spiel keine alten Emulator-Schnellspeicherstände laden.

Wenn der Ordner schon existiert und nur der Build unterbrochen wurde, genügt `make -C Quellgrund-V3 -j2`.

## In einem frischen Codespace auf diesem Zweig

Im Hauptordner genügt `python3 tools/quellgrund/check.py && make -j2`. Die Datei heißt hier `pokeemerald.gba`.

## Kurzer Spieltest

- Nach der Einblendung loslaufen. Auf Kamerawackeln oder eine längere Eingabesperre achten.
- Links neben dem Startpunkt das Elternhaus betreten. Die Treppe rechts oben hochgehen, umkehren und das Haus wieder verlassen.
- Alle weiteren Haustüren und die Station testen. Bei jedem Ausgang sollte die Figur vor dem gerade besuchten Gebäude stehen.
- Den Freund vor dem Haus ansprechen. Seinen Hinweisen folgen und zwischendurch über das Spielmenü speichern und neu laden. Bei der Rückkehr sollte er sich an den Fortschritt erinnern.
- Die Brücke sowie den Übergang in den Quellwald in beide Richtungen prüfen.

## Aufbau für die weitere Entwicklung

| Bereich | Datei oder Ordner | Änderung |
| --- | --- | --- |
| Gelände | `data/layouts/Quellgrund`, `data/layouts/Quellwald` | Karten in Porymap bearbeiten. Innenräume teilen sich bestehende Layouts. Vor individuellen baulichen Änderungen ein eigenes Layout anlegen. |
| Bewohner und Übergänge | `data/maps/Quell*/map.json` | Jede Karte hat eigene Personen und Ziele. Die Reihenfolge der Übergänge bestimmt ihre Nummer. |
| Dialoge | `data/maps/Quell*/scripts.inc` | Texte und Ereignisse pro Ort. Neue Skriptdateien in `data/event_scripts.s` einbinden. |
| Spielfortschritt | `include/constants/vars.h` | `VAR_QUELLGRUND_SURVEY` verwendet den zuvor freien Speicherplatz 0x40F7 für die erste Feldstudie. Weitere Quests erhalten eigene Variablen. |
| Startpunkt | `src/new_game.c` | Das neue Spiel beginnt im Dorf bei (32, 33). |
| Kamera und Steuerung | `src/overworld.c` | Nur der tatsächliche Start im Umzugswagen löst dessen Kamerasequenz aus. |

Bestehende Karten und Layouts bleiben in ihrer bisherigen Reihenfolge. Neue IDs am Ende ergänzen. Das erhält die bisherigen Nummern. Die Kompatibilität alter Spielstände wurde nicht getestet.

## Prüfung vor Änderungen

`python3 tools/quellgrund/check.py` prüft die Kartenverweise, Kollisionen, Treppen, Rückwege, Skriptziele und die Dialogzustände der ersten Feldstudie. Die Wegsuche berücksichtigt feste Hindernisse und die Ausgangspositionen der Figuren. Die konkrete Kachelwirkung, die Bewegung der Figuren und das Timing der Kamera erfordern einen Spieltest.

GitHub Actions führt auf diesem Entwicklungszweig dieselben Prüfungen und einen vollständigen Emerald-Build aus. Die erzeugte ROM wird im Testlauf nicht veröffentlicht.

## Umfang

Sieben Wohnhäuser, die Forschungsstation, das Obergeschoss im Elternhaus, der Quellwald und eine erste kurze Feldstudie sind enthalten. Bewohner teilen sich teilweise Grafiken und die sechs Nachbarhäuser nutzen zwei Grundrisse. Die Starterwahl, Kämpfe im Schutzgebiet und der Weg nach Hohenfels folgen später.
