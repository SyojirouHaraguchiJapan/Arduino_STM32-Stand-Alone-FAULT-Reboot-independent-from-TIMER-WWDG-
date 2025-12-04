#include "libmaple/wwdg.h"

void check_reset_cause() {
    // Check all cause of RESET
int cause = get_all_reset_cause();      // cause = RCC->CSR >> 26; 
    if (cause &  1) { Serial.println("*** PIN  RESET occur ***"); }
    if (cause &  2) { Serial.println("*** POR  RESET occur ***"); }
    if (cause &  4) { Serial.println("*** SFT  RESET occur ***"); }
    if (cause &  8) { Serial.println("*** IWDG RESET occur ***"); }
    if (cause & 16) { Serial.println("*** WWDG RESET occur ***"); }
    if (cause & 32) { Serial.println("*** LPWR RESET occur ***"); }
}
