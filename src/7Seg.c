#include "7Seg.h"
#include "main.h"
#include <stdint.h>

// Segmentmuster für Ziffern 0-9 (common anode, active low)
// Bit 0 = Segment H (DP), Bit 1 = Segment G, Bits 2-7 = A-F
// Werte aus der Vorlage übernommen
const uint8_t SEGMENT_MAP[] = {0x03, 0x9F, 0x25, 0x0D, 0x99, 0x49, 0x41, 0x1F, 0x01, 0x09};

// Stellenauswahl (Digit-Select): Index 0 = Einer, 3 = Tausender
const uint8_t SEGMENT_SELECT[] = {0x10, 0x20, 0x40, 0x80};

// Muster für Minus-Zeichen: nur Segment G (Bit 1 = 0)
const uint8_t MINUS_PATTERN = 0xFD;

// Private Hilfsfunktion: 8 Bits in das Shiftregister schieben (LSB first)
static void shiftOutByte(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        // Datenbit setzen
        if (data & 0x01) {
            HAL_GPIO_WritePin(SEG_SDI_GPIO_Port, SEG_SDI_Pin, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(SEG_SDI_GPIO_Port, SEG_SDI_Pin, GPIO_PIN_RESET);
        }
        // Taktimpuls
        HAL_GPIO_WritePin(SEG_SFT_GPIO_Port, SEG_SFT_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(SEG_SFT_GPIO_Port, SEG_SFT_Pin, GPIO_PIN_RESET);
        data >>= 1;  // nächstes Bit
    }
}

void WriteToSegment(uint8_t digitSelect, uint8_t pattern, uint8_t showDP) {
    // Komma (Segment H) setzen: Bit 0 löschen (active low)
    if (showDP) {
        pattern &= 0xFE;
    }

    // Latch zurücksetzen (Daten vorbereiten)
    HAL_GPIO_WritePin(SEG_LAT_GPIO_Port, SEG_LAT_Pin, GPIO_PIN_RESET);

    // Zuerst Segmentmuster, dann Stellenauswahl schieben
    shiftOutByte(pattern);
    shiftOutByte(digitSelect);

    // Latch setzen (Daten übernehmen und anzeigen)
    HAL_GPIO_WritePin(SEG_LAT_GPIO_Port, SEG_LAT_Pin, GPIO_PIN_SET);
}

void WriteADCtoSegment(uint16_t value) {
    // Integer 0-9999 ohne Komma anzeigen
    // Stellen von links (Tausender) nach rechts (Einer)
    WriteToSegment(SEGMENT_SELECT[3], SEGMENT_MAP[(value / 1000) % 10], 0);
    WriteToSegment(SEGMENT_SELECT[2], SEGMENT_MAP[(value / 100) % 10], 0);
    WriteToSegment(SEGMENT_SELECT[1], SEGMENT_MAP[(value / 10) % 10], 0);
    WriteToSegment(SEGMENT_SELECT[0], SEGMENT_MAP[value % 10], 0);
}

void DisplayFloat(float value) {
    // Für Werte wie alpha (0.020): Format 0.xxx
    // Skaliert auf 0-999 und zeigt Komma nach der ersten Stelle
    int16_t scaled = (int16_t)(value * 1000.0f + (value >= 0 ? 0.5f : -0.5f));

    uint8_t isNegative = 0;
    if (scaled < 0) {
        isNegative = 1;
        scaled = -scaled;
    }
    if (scaled > 999) {
        scaled = 999;  // begrenzen
    }

    uint8_t units    = scaled % 10;
    uint8_t tens     = (scaled / 10) % 10;
    uint8_t hundreds = (scaled / 100) % 10;

    // Tausenderstelle: Minus oder 0 mit Komma
    if (isNegative) {
        WriteToSegment(SEGMENT_SELECT[3], MINUS_PATTERN, 0);
    } else {
        WriteToSegment(SEGMENT_SELECT[3], SEGMENT_MAP[0], 1);  // 0 mit DP
    }
    HAL_Delay(1);

    // Restliche Stellen ohne Komma
    WriteToSegment(SEGMENT_SELECT[2], SEGMENT_MAP[hundreds], 0);
    HAL_Delay(1);
    WriteToSegment(SEGMENT_SELECT[1], SEGMENT_MAP[tens], 0);
    HAL_Delay(1);
    WriteToSegment(SEGMENT_SELECT[0], SEGMENT_MAP[units], 0);
    HAL_Delay(1);
}
