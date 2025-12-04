# Arduino_STM32 Stand Alone FAULT Reboot (independent from TIMER+WWDG)
Previous section try to use TIMER+WWDG for Reboot but not have enough reliability.

So, we try to cause reboot direct by oneself in "util.c".

## 1. How to reboot, indicate and save data
- We can easy reboot by nvic_sys_reset().
- If there was need of indicate FAULT occurrence to user, it might be better to use numberd/counted LED blink for several time befor reboot.
- Of course, we can also save FAULT register's value to BACKUP RAM before reboot, read out them after reboot and save EEPROM or external Flash Memory etc for future analysis.

## 2. FAULT occurane detect
- Of course,  it is detected as SFT reset at next boot time,. 
- So, there is need to check BACKUP RAM top and decide FAULT occur or not. 
- If detected FAULT occur, would do needed process.
- At sample program, printout saved registers contents to serial line. 

## x. Left function to develop
- For Address or Bus error caused by plivilage violation, the access address hold to special register. 
- But, there is no store register to set PC (Program Counter) value at FAULT occur moment.
- If we could get PC, so useful for debug/found problem at assembler source.
- In theory you should be able to get it from the stack using the MSP (Master Stack Pointer) as below.
- Please note, unfortunately, Arduino IDE application program can't access MSP. 

Please try and good luck!
