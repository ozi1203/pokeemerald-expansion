# Quellgrund V5 · Was der Bach behält

**Kapitel 1 endet mit dem zweiten Orden.** In Quellgrund klopft es früh an dein Fenster. Dein Freund hat am Bach etwas entdeckt. Du wolltest eigentlich nach Hohenfels, zur ersten Arena.

## Im bisherigen Codespace bauen

Öffne das Terminal im Hauptordner deines Projekts. Dieser Befehl holt nur den Entwicklungszweig und baut ihn in einer eigenen Arbeitskopie. Dein bisheriger Zweig und deine Änderungen bleiben erhalten.

```bash
git fetch --no-tags origin quellgrund/v0.5 && git worktree add --detach Quellgrund-V5 FETCH_HEAD && make -C Quellgrund-V5 -j2
```

Danach findest du **Quellgrund-V5/pokeemerald.gba** im Dateibaum. Rechtsklick und herunterladen. Ein abgebrochener Build lässt sich mit `make -C Quellgrund-V5 -j2` fortsetzen. Falls es den Ordner bereits gibt, wähle für eine separate Kopie an beiden Stellen einen neuen Namen.

### Falls der ARM-Compiler fehlt

Im bisherigen Ubuntu-Codespace mit der Meldung `arm-none-eabi-gcc: command not found` kannst du die Werkzeuge im Codespace installieren. Auf dem Arbeitslaptop selbst brauchst du dafür keine Installation.

```bash
sudo apt-get update && sudo apt-get install -y --no-install-recommends build-essential binutils-arm-none-eabi gcc-arm-none-eabi libnewlib-arm-none-eabi libpng-dev python3
```

Hat Git den Ordner bereits angelegt, genügt danach `make -C Quellgrund-V5 -j2`.

## In Delta beginnen

1. Sichere deinen bisherigen Spielstand separat.
2. Benenne die heruntergeladene Datei in `Quellgrund-V5.gba` um und importiere sie als eigenes Spiel.
3. Wähle **Neues Spiel**. Die Karten und der Fortschritt haben sich geändert. Alte Spielstände und Schnellspeicherstände gehören zur jeweiligen alten Version.
4. Über **Start → Sichern** speicherst du regulär. Nutze das besonders vor den Arenen.

## Ohne Spoiler

- Du kannst dir alle neun Partner ansehen. Erst die Bestätigung legt dich fest.
- **Start → Karte** zeigt die Stationen des Tals und deinen Standort. Mit A oder rechts blätterst du zum Feldbuch und zur Übersicht der sechs Staaten. Links blättert zurück. B schließt die Karte.
- Im Feldbuch stehen das nächste Ziel und die offenen Spuren. Die sechs Staaten bilden den Rahmen der Reise. Spielbar ist bisher das Tal in den Hochlandkantonen.
- Auf den vier Überlandrouten liegen fünf Trainer direkt im Weg. Abzweigungen führen zu weiteren Kämpfen, Fundstücken, kleinen Geschichten und anderen Begegnungen.
- Besuche unterwegs die Heilhäuser. Dort kannst du dein Team versorgen und einen Rückkehrpunkt setzen.
- Nach dem zweiten Orden kannst du weiterspielen. Ein paar alte Bekannte haben dann etwas Neues zu erzählen.

## Entwicklungsstand

Die Fassung enthält 34 Karten, 27 Trainerkämpfe einschließlich beider Leiterinnen und 71 Übergangsfelder an Türen, Ausgängen und Treppen. Die alten Karten der Spielbasis sind weiterhin im ROM. Die örtliche Karte im Menü zeigt den Verlauf des Tals schematisch. Es gibt noch keinen frei beweglichen Weltatlas.

Dialoge, Feldbuch, Speichern und häufige Kampfausgaben sind deutsch. Bei Systemmeldungen, Gegenständen, Fähigkeiten und im Kampf ist die Übersetzung unvollständig. Figuren, Trainerporträts, Musik und Teile der Oberfläche verwenden weiterhin das Material des Projekts. Das Balancing braucht Durchläufe mit unterschiedlichen Teams.

### Tests

- `python3 tools/quellgrund/check.py` prüft die Kartenverbindungen, Rückwege, Zugänglichkeit von Personen und Schildern, Pflichtkämpfe, Sperren, beide Auszeichnungen sowie Fehlversuche und erneutes Ansprechen. Die Skriptsimulation setzt Kampfergebnisse voraus.
- Der [GitHub-Testlauf](https://github.com/ozi1203/pokeemerald-expansion/actions/workflows/quellgrund.yml?query=branch%3Aquellgrund%2Fv0.5) baut die GBA-Datei und misst die ROM-Belegung vor dem Auffüllen. Der Workflow veröffentlicht keine Spieldatei.
- Der Wegtest in mGBA verwendet Tasteneingaben. `journey.py` leitet die Strecke aus den Karten ab. `walk.c` prüft die gesetzten Fortschrittswerte und hilft dem ersten Teammitglied während der Kämpfe im Speicher des Emulators. Die Hilfe gehört ausschließlich zum Test. Sie ist im Spiel nicht enthalten. Ein grüner Lauf belegt keine bestimmte Schwierigkeit oder Spielzeit.
- Für die Grafiken startet `python3 tools/quellgrund/tiles.py` zusätzlich Node.js mit `architecture.mjs`. Dadurch entstehen die Kacheln und Paletten des Tals neu. Die Karten referenzieren numerische Kachel-IDs.

<details>
<summary>Arenen und Vorschau mit Spoilern</summary>

[Leiterinnen, Geschichte, Teams, Rätsellösungen und Kapitelende](docs/quellgrund/Arenen.md)  
[Stadtkarte ohne Figuren](docs/quellgrund/Eichfurt.png) · [Arena ohne Figuren](docs/quellgrund/Schleuse.png)

</details>
