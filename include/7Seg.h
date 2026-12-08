#ifndef INC_7SEG_H_
#define INC_7SEG_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Funktionsprototypen für die 7-Segment-Ansteuerung

// Schreibt ein Segmentmuster auf eine bestimmte Stelle
// digitSelect: welche Stelle (z.B. aus SEGMENT_SELECT)
// pattern: das Segmentmuster (aus SEGMENT_MAP)
// showDP: 1 = Komma (Segment H) einschalten, 0 = aus
void WriteToSegment(uint8_t digitSelect, uint8_t pattern, uint8_t showDP);

// Zeigt einen Integer-Wert (0-9999) ohne Komma an
void WriteADCtoSegment(uint16_t value);

// Zeigt einen Float-Wert im Format x.xxx (z.B. alpha 0.020) an
// Bonus: bei negativem Wert zeigt die Tausenderstelle ein Minus (nur Segment G)
void DisplayFloat(float value);

#ifdef __cplusplus
}
#endif

#endif /* INC_7SEG_H_ */