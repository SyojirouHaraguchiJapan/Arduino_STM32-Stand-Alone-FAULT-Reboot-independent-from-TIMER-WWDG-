#define LED_BUILTIN         PC13        // Define onBoard LED port

#define DEBUG_FORCE_FAULT               // Select one of cause from below define
#define BUS_ERROR           1           // Cause BUS error
#define ADR_ERROR           2           // Cause ADR error
#define ZERO_DEVIDE         3           // Cause ZeroDevide error. Coretex-M3 can't but Coretex-M4 can.
#define UNDEFINED_OPCODE    4           // Cause UNDEF error

#include <RTClock.h>                    // RTC clock support library for STM32F1
RTClock rtc(RTCSEL_LSE);                // 
struct tm_t st;

//--------------------
void setup() {

    pinMode(LED_BUILTIN,OUTPUT);        // for onBoard LED drive
    Serial.begin(9600);
    while (!Serial) { delay(100); }
    Serial.println("BluePill-Fault-Reset-Test");

    check_reset_cause();                //
    fault_init();                       // for distribute fault cause
    check_fault();                      //
    check_cpu_state();                  //

#ifdef  DEBUG_FORCE_FAULT
    force_fault_cause(BUS_ERROR);
    //force_fault_cause(ADR_ERROR);
    //force_fault_cause(ZERO_DEVIDE);
    //force_fault_cause(UNDEFINED_OPCODE);
#endif
}

//--------------------
void loop() {
    Serial.print(".");
    delay(500);
}
