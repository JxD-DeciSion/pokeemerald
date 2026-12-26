# Deutsche Fassung

Der Quelltext bleibt englisch. Beim Bauen ersetzt `tools/preproc` die Texte durch die Übersetzungen aus den Tabellen in diesem Ordner.

| Befehl | Ergebnis |
| --- | --- |
| `make` | deutsche ROM `pokesmaragd.gba` |
| `make GERMAN=0` | englische ROM `pokeemerald.gba` |
| `make compare` | englische ROM, verglichen mit dem Original |

## Texte

Alle Dateien `german/*.txt` werden gelesen:

- `original.txt`: Texte der deutschen Original-ROM. Automatisch erzeugt, bitte nichts Eigenes eintragen.
- `prime.txt`, `rngman.txt`: eigene Texte der beiden Versionen.
- `komfort.txt`: eigene Texte, die beide Versionen nutzen.

Ein Eintrag besteht aus dem englischen Text genau so, wie er im Quelltext steht (samt `\n`, `\p` und `$` am Ende), und der Übersetzung:

```
EN "SHINY CHARM$"
DE "SCHILLERPIN$"
```

Er gilt überall, wo dieser Text vorkommt. Für nur eine Stelle steht das Label davor, hinter `#` die Nummer des Textes in einer Liste (bei Listen in eckigen Klammern der Index, sonst 0):

```
AT sText_Now#0
EN "NOW$"
DE "JETZT$"
```

Einträge mit `AT` gehen vor. Kommt der englische Text schon in `original.txt` vor und soll anders übersetzt werden, braucht er deshalb ein `AT`. Zeilen mit `#` am Anfang sind Kommentare.

Neue Texte also wie bisher auf Englisch in den Quelltext schreiben und hier einen Eintrag ergänzen. Texte in Feldern mit fester Größe (`[ITEM_COUNT][13]`) müssen auch auf Deutsch hineinpassen.

### Fehlende Übersetzungen finden

Jede Objektdatei bekommt beim Bauen eine Liste ihrer Texte. `+` heißt übersetzt, `-` heißt nicht gefunden:

```
find build/smaragd -name '*.strings' | xargs grep -h '^-'
```

Rund 130 Zeilen sind normal: ungenutzte und japanische Texte des Originals.

## Grafiken

`german/graphics/<Symbol>.bin` ersetzt die Daten eines Symbols, das im Quelltext per `INCBIN` oder `INCGFX` eingebunden ist.

## Code

Wo die deutsche Fassung andere Werte braucht, stehen `#if GERMAN` oder `BY_LANGUAGE(englisch, deutsch)`.
