# Quellgrund V4

**Testfassung von Kapitel 1.** Ein neues Spiel beginnt im Obergeschoss des Elternhauses. Der Weg führt über den Quellwald und zwei Routen bis zur ersten Arena in Hohenfels. Nach dem Kapitelabschluss kannst du das Tal weiter erkunden.

[Vorschau der Dorfkarte ohne Figuren](docs/quellgrund/Quellgrund.png)

## Im bisherigen Codespace

Im Hauptordner des bisherigen Projekts einmal ausführen. Git legt eine getrennte Arbeitskopie an. Deine alten Dateien bleiben erhalten.

```bash
git fetch origin quellgrund/v0.4 && git worktree add --detach Quellgrund-V4 FETCH_HEAD && make -C Quellgrund-V4 -j2
```

Danach im Dateibaum **Quellgrund-V4/pokeemerald.gba** herunterladen. Falls der Build unterbrochen wurde, genügt im selben Hauptordner `make -C Quellgrund-V4 -j2`.

## In einem neuen Codespace auf diesem Zweig

[Codespace für V4 erstellen](https://codespaces.new/ozi1203/pokeemerald-expansion?ref=quellgrund%2Fv0.4) und prüfen, dass oben der Zweig `quellgrund/v0.4` ausgewählt ist. Nach dem Einrichten genügt im Hauptordner

```bash
python3 tools/quellgrund/check.py && make -j2
```

Die Datei liegt hier direkt unter **pokeemerald.gba**. Die älteren Installationsskripte 0.1 und 0.2 würden die neuen Karten überschreiben. V4 enthält alle Daten bereits im Zweig.

## Auf dem iPhone

1. Den bisherigen Spielstand in Delta exportieren und sicher aufbewahren.
2. Die neue Datei vor dem Import in `Quellgrund-V4.gba` umbenennen.
3. **Neues Spiel** wählen. Karten, Startposition und Fortschritt haben sich geändert. Alte Spielstände und Schnellspeicherstände bitte für die alte Fassung behalten.

## Was beim Spielen besonders hilft

- Nach der ersten Szene die Treppe und die Haustür in beiden Richtungen ausprobieren.
- Bei der Partnerwahl mehrere Kandidaten anschauen. B verlässt die Übersicht. Nach der Vorschau kannst du neu wählen. Die Bestätigung legt deinen Partner fest.
- Nach der Wahl über das Spielmenü speichern und neu laden. Funktionieren Team, Tasche und Nordweg?
- Unterwegs die beiden Heilhäuser, das Wechseln des Teams und die Märkte ausprobieren. Bei einer Niederlage solltest du am letzten besuchten Heilort ankommen.
- In der Arena die Personen ansprechen. Nach dem ersten Orden speichern und neu laden. Der Orden soll erhalten bleiben und nur einmal vergeben werden.

Bei einem Fehler helfen ein Screenshot, der Ort und die letzte Eingabe. Ein älterer Spielstand direkt vor der Stelle ist besonders nützlich.

## Technischer Stand

Die neuen Außen- und Innenkarten teilen sich einen eigenen Satz GBA-Grafiken in `data/tilesets/quellgrund`. Figuren, Kampfansicht, Musik und viele Systemtexte stammen weiterhin aus dem Basisspiel. Teile der Benutzeroberfläche sind englisch. Dialoge und Schwierigkeitsgrad sind vorläufig.

`python3 tools/quellgrund/check.py` prüft die Kartenverbindungen, Rückwege, Zugänglichkeit von Personen und Schildern sowie zentrale Bedingungen für Partnerwahl und Arena. Die Wegsuche berücksichtigt feste Hindernisse und Ausgangspositionen der Figuren.

Für die Grafikbearbeitung erzeugt `python3 tools/quellgrund/tiles.py` die Kacheln und Paletten des Tals aus den Zeichenfunktionen neu. Die Karten verwenden numerische Metatile-IDs. Bei Änderungen deshalb bestehende IDs erhalten oder die entsprechenden Karten anpassen. Die Skriptsimulation spielt die neun Auswahlen mit Abbruch und 108 Varianten der Arenaprüfung durch. Kampfergebnisse sind dabei vorgegeben.

Der GitHub-Workflow kompiliert das Spiel. Der mGBA-Test in `tools/quellgrund/walk.c` bedient den Emulator über die Tasten und liest die Position sowie die Teamgröße aus. Er prüft den Weg vom Spielstart über die Partnerwahl bis in die Arena. Dabei umgeht er Trainer und hohes Gras. Ein vollständiger Spieltest bis zum Orden ist separat nötig. Der Workflow veröffentlicht keine Spieldatei.
