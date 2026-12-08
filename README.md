# 7-Segment-Anzeige – Erklärung der Bibliothek

Diese README erklärt, wie die Ansteuerung der 4-stelligen 7-Segment-Anzeige funktioniert.  
Alles basiert auf zwei 74HC595-Shiftregistern auf dem Shield.

## Die drei Steuerpins

| Name | Pin     | Aufgabe                                      |
|------|---------|----------------------------------------------|
| SDI  | PA9     | Serial Data In – hier kommen die Bits rein   |
| SFT  | PA8     | Shift Clock – jeder Impuls schiebt ein Bit weiter |
| LAT  | PB5     | Latch – übernimmt die Bits und lässt die Segmente leuchten |

- **SDI**: Die Datenleitung. Wir setzen sie auf 1 oder 0, je nachdem welches Bit gerade geschoben werden soll.
- **SFT**: Der Takt. Ein Impuls (hoch → runter) schiebt das aktuelle Bit vom SDI in das Register und alle anderen Bits eine Stelle weiter.
- **LAT**: Wenn LAT von niedrig auf hoch geht, werden die intern gespeicherten Bits auf die Ausgänge gelegt. Erst dann leuchten die Segmente.

## SEGMENT_MAP – die Ziffern-Muster

```c
const uint8_t SEGMENT_MAP[] = {0x03, 0x9F, 0x25, 0x0D, 0x99, 0x49, 0x41, 0x1F, 0x01, 0x09};
```

Das ist ein Array mit 10 Einträgen (Index 0 bis 9).  
Jeder Wert ist eine **Hexadezimalzahl** (deshalb das `0x`).  
`0x03` ist dasselbe wie die Binärzahl `00000011`.

Bei diesem Display gilt: **0 = Segment leuchtet**, **1 = Segment ist aus** (common anode).

Bit-Belegung eines Bytes:
- Bit 0 (ganz rechts) = Segment H (das Komma / DP)
- Bit 1 = Segment G (der Mittelstrich)
- Bit 2–7 = Segmente A, B, C, D, E, F

Beispiel `0x03` = `00000011`  
→ Bit 0 und Bit 1 sind 1 (Komma und G aus), alle anderen Bits sind 0 → Ziffer 0 leuchtet.

`SEGMENT_MAP[0]` ist also das Muster für die Ziffer 0,  
`SEGMENT_MAP[1]` für die Ziffer 1 usw.

## SEGMENT_SELECT – welche Stelle

```c
const uint8_t SEGMENT_SELECT[] = {0x10, 0x20, 0x40, 0x80};
```

Wir haben vier Stellen. Dieses Array sagt dem zweiten Shiftregister, welche Stelle gerade aktiv sein soll.

- Index 0 (`0x10`) = rechte Stelle (Einer)
- Index 1 (`0x20`) = Zehner
- Index 2 (`0x40`) = Hunderter
- Index 3 (`0x80`) = linke Stelle (Tausender)

## MINUS_PATTERN

```c
const uint8_t MINUS_PATTERN = 0xFD;   // 11111101
```

Nur Bit 1 ist 0 → nur Segment G leuchtet.  
Damit zeigen wir ein Minuszeichen auf der linken Stelle an.

## shiftOutByte – ein Byte ins Register schieben

```c
static void shiftOutByte(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        if (data & 0x01) {          // ist das unterste Bit gesetzt?
            HAL_GPIO_WritePin(..., SEG_SDI_Pin, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(..., SEG_SDI_Pin, GPIO_PIN_RESET);
        }
        // Taktimpuls
        HAL_GPIO_WritePin(..., SEG_SFT_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(..., SEG_SFT_Pin, GPIO_PIN_RESET);
        data >>= 1;                 // nächstes Bit nach unten schieben
    }
}
```

- `data & 0x01` prüft nur das unterste Bit (LSB).
- Danach wird ein Clock-Impuls gegeben → das Bit wandert ins Register.
- `data >>= 1` ist die Kurzform für „schiebe alle Bits um eine Stelle nach rechts und speichere das Ergebnis wieder in data“.  
  Das nächste Bit rutscht damit auf die Position 0.

Es werden immer genau 8 Bits geschoben (ein ganzes Byte).

## WriteToSegment – eine Stelle beschreiben

```c
void WriteToSegment(uint8_t digitSelect, uint8_t pattern, uint8_t showDP)
```

Parameter:
- `digitSelect` → welche der vier Stellen (aus `SEGMENT_SELECT`)
- `pattern` → welches Segmentmuster (aus `SEGMENT_MAP` oder `MINUS_PATTERN`)
- `showDP` → 1 = Komma einschalten, 0 = aus

```c
if (showDP) {
    pattern &= 0xFE;    // Bit 0 löschen
}
```

`pattern &= 0xFE` bedeutet:  
„Behalte alle Bits von pattern, außer Bit 0 – das wird auf 0 gesetzt.“  
Weil 0 = an, leuchtet dadurch das Komma.

Ablauf einer Stelle:
1. LAT auf 0 (Latch zu)
2. `shiftOutByte(pattern)` → Segmentbits schieben
3. `shiftOutByte(digitSelect)` → Stellenauswahl schieben
4. LAT auf 1 (Latch auf) → die Segmente leuchten

Das machen wir viermal hintereinander (einmal pro Stelle).  
Zwischen den Aufrufen ist ein kurzes `HAL_Delay(1)`, damit das Auge die Ziffern wahrnimmt.

## DisplayFloat – einen Float anzeigen

```c
void DisplayFloat(float value)
```

Zeigt Werte im Format `0.xxx` (z. B. 0.020 oder 0.500).  
Maximal 0.999, minimal -0.999.

```c
int16_t scaled = (int16_t)(value * 1000.0f + (value >= 0 ? 0.5f : -0.5f));
```

- `* 1000` macht aus 0.020 die Zahl 20, aus 0.5 die Zahl 500.  
  So können wir mit ganzen Zahlen weiterrechnen.
- Das `+ 0.5f` bzw. `- 0.5f` rundet korrekt (kaufmännisch).

Danach wird das Vorzeichen gemerkt, der Betrag auf 0–999 begrenzt und in Einer, Zehner und Hunderter zerlegt.

Linke Stelle:
- positiv → Ziffer 0 **mit** Komma
- negativ → Minuszeichen (ohne Komma)

Die drei rechten Stellen bekommen die restlichen Ziffern ohne Komma.

## Aufruf in main.cpp

```c
DisplayFloat(filter_coeff);
```

`filter_coeff` ist der aktuelle Alpha-Wert.  
In jeder Schleifenrunde wird er neu auf die Anzeige geschrieben.

---

Damit ist die komplette Kette erklärt:  
von den drei Pins über die Bitmuster und das Schieben der Bytes bis zur fertigen Anzeige von Alpha inklusive Komma und Minus.
