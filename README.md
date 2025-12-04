# Arduino_STM32 Stand Alone FAULT Reboot (independent from TIMER+WWDG)
Previous section try to use TIMER+WWDG for Reboot but not have enough reliability.\
So, we try to cause reboot direct by oneself in "util.c".
## 1. How to reboot, indicate and save data
- We can easy reboot by nvic_sys_reset().
- If there was need of indicate FAULT occurrence to user, it might be better to use numberd/counted LED blink for several time befor reboot.
- Of course, we can also save FAULT register's value to BACKUP RAM before reboot, read out them after reboot and save EEPROM or external Flash Memory etc for future analysis.
- About how to control function, please set/reset every #define line of "util.c" top.
```
/* util.c version 09 */
#define FORCE_FAULT_REBOOT     // force reboot when FAULT occur
#define MAX_LED_COUNT 12830382 // for fade blink, repeat 5 sec before reboot
#define USE_BACKUP_RAM         // save FAULT registers to BACKUP RAM
#define USE_COUNTED_BLINK      // select counted blink instead of fade blink
#define DELAY_COUNT 12000      // for counted blink light ON/OFF
#define MAX_LED_BLINK 3        // for counted blink, repeat 3 times before reboot
```
## 2. FAULT occurane detect
- Of course,  it is detected as SFT reset at next boot time,. 
- So, there is need to check BACKUP RAM top and decide FAULT occur or not. 
- If detected FAULT occur, would do needed process.
- At sample program, printout saved registers contents to serial line as below.
```
BluePill-Fault-Reset-Test            <<< 1'st time normal boot
*** PIN  RESET occur ***
*** SFT  RESET occur ***
** Now execute in Thread mode.
** Now in Unprevilaged mode.
** Now use PSP.
** PRIMASK = 0x0
** BASEPRI = 0x0
** Bus Error check >>
Address = 0x0 : Data = 0x20002800
Address = 0x10000000                 <<< Fault occur

BluePill-Fault-Reset-Test            <<< 2'nd time Fault reboot
*** PIN  RESET occur ***
*** SFT  RESET occur ***
* BKP_NR_DATA_REGS = 10
* FAULT occur
* Backuped Cause = 0x40E7            <<< not stable and not correct!?
* Backuped SCB_CFSR = 0x8200
* Backuped SCB_HFSR = 0x0
* Backuped SCB_MMFAR = 0x10000000
* Backuped SCB_BFAR = 0x10000000
* Backuped Fault time = 1970/01/01 10:26:15
** Now execute in Thread mode.
** Now in Unprevilaged mode.
** Now use PSP.
** PRIMASK = 0x0
** BASEPRI = 0x0
** Bus Error check >>
Address = 0x0 : Data = 0x20002800
Address = 0x10000000
```
## 3. Problem
- Unfortunately, we can still not get correct fault code.
- It might be caused my poor skill about Coretex-M3 in-line assembler at the part of below in "util.c".
```
  #ifdef USE_COUNTED_BLINK
    uint32 j;
    uint32 cause;
    asm volatile (
        "mov %0, r0"   // assembly instruction: move r0 value to opernd 0 (%0)
        : "=r" (cause) // output operand: C variable cause
        :              // input  operand: none
        : "r0"         // may destroy register
    );
  #endif
```
- I feel there is need of more learning and research.
## x. Left function to develop
- For Address or Bus error caused by plivilage violation, the access address hold to special register. 
- But, there is no store register to set PC (Program Counter) value at FAULT occur moment.
- If we could get PC, so useful for debug/found problem at assembler source.
- In theory you should be able to get it from the stack using the MSP (Master Stack Pointer) as below in "exc.S".
```
# On an exception, push a fake stack thread mode stack frame and redirect
# thread execution to a thread mode error handler

# From RM008:
# The SP is decremented by eight words by the completion of the stack push.
# Figure 5-1 shows the contents of the stack after an exception pre-empts the
# current program flow.
#
# Old SP--> <previous>
#           xPSR
#           PC
#           LR
#           r12
#           r3
#           r2
#           r1
#    SP-->  r0
```
- Please note, unfortunately, Arduino IDE application program can't access MSP. 

If you have a time, please try and good luck!
