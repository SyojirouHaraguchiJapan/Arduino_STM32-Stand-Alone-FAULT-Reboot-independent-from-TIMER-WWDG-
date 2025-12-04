#include "libmaple/scb.h"               // for SCB register access
#include "libmaple/bkp.h"               // for BKP register access

void fault_init() {
    // Enable bits for cause individual fault
    SCB_BASE->SHCSR |= 0x00070000;       // USGA/BUS/MEM FAULT ENAble. See PM0056 4.4.9
}

//--------------------
void check_fault() {
uint16_t reg_data, bkp_end; 
uint32_t scb_cfsr, scb_hfsr, scb_mmfar, scb_bfar, unix_time;
uint32_t reg_data32, address;
char buf[50];

    bkp_init();
    bkp_end = BKP_NR_DATA_REGS;
    //reg_data = (uint16_t) bkp_read(bkp_end-9);    // use fault cause
    reg_data = (uint16_t) bkp_read(bkp_end);        // use unixtime lower word due to UNDEFINED_OPCODE
    if (reg_data > 0) {
        Serial.print("* BKP_NR_DATA_REGS = "); Serial.println(bkp_end,DEC);
        Serial.println("* FAULT occur");
        reg_data = (uint16_t) bkp_read(bkp_end-9);
        Serial.print("* Backuped Cause = 0x"); Serial.println(reg_data,HEX);
        // Backuped SCB_CFSR
        scb_cfsr  = (uint16_t) bkp_read(bkp_end-8) << 16;
        scb_cfsr += (uint16_t) bkp_read(bkp_end-7);
        Serial.print("* Backuped SCB_CFSR = 0x"); Serial.println(scb_cfsr,HEX);
        // Backuped SCB_HFSR
        scb_hfsr = (uint16_t) bkp_read(bkp_end-6);
        scb_hfsr = (scb_hfsr & 0xC000) << 16 + (scb_hfsr & 0x0002); 
        Serial.print("* Backuped SCB_HFSR = 0x"); Serial.println(scb_hfsr,HEX);
        // Backuped SCB_MMFAR
        scb_mmfar  = (uint16_t) bkp_read(bkp_end-5) << 16;
        scb_mmfar += (uint16_t) bkp_read(bkp_end-4);
        Serial.print("* Backuped SCB_MMFAR = 0x"); Serial.println(scb_mmfar,HEX);
        // Backuped SCB_BFAR
        scb_bfar  = (uint16_t) bkp_read(bkp_end-3) << 16;
        scb_bfar += (uint16_t) bkp_read(bkp_end-2);
        Serial.print("* Backuped SCB_BFAR = 0x"); Serial.println(scb_bfar,HEX);
        // Backuped Fault Year/Date/Time
        unix_time  = (uint16_t) bkp_read(bkp_end-1) << 16;
        unix_time += (uint16_t) bkp_read(bkp_end  );
        rtc.breakTime(unix_time, st);
        sprintf(buf, "* Backuped Fault time = %4d/%02d/%02d %02d:%02d:%02d",
                    st.year+1970, st.month, st.day, st.hour, st.minute, st.second);
        Serial.println(buf);

        // Clear all backup data
        bkp_enable_writes();
        for(int i=10; i>0; i--) {
            bkp_write(bkp_end-i+1, (uint16_t) 0);    // Clear Fault Cause data
        }
        bkp_disable_writes();
        //reg_data = (uint16_t) bkp_read(bkp_end-10);
        //Serial.print("* Fault Cause (cleared) = "); Serial.println((reg_data),DEC);
    }
}

//--------------------
void force_fault_cause(int fault_code) {
uint32_t adr, offset, data;

  switch(fault_code) {
    case BUS_ERROR:
      // Bus Error check
      Serial.println("** Bus Error check >>");
      for (uint8_t i=0; i<16; i++) {
          delay(100);
          adr = i * 0x10000000;
          Serial.print("Address = 0x"); Serial.print(adr,HEX);
          data = *(__IO uint32_t *) adr;
          Serial.print(" : Data = 0x"); Serial.println(data,HEX);
      }
      break;
    case ADR_ERROR:
      // Address Error check
      Serial.println("** Address Error check >>");
      for (uint8_t i=0; i<16; i++) {
          delay(100);
          adr = i * 0x10000000 + 1;
          Serial.print("Address = 0x"); Serial.print(adr,HEX);
          data = *(__IO uint32_t *) adr;
          Serial.print(" : Data = 0x"); Serial.println(data,HEX);
      }
      break;
    case ZERO_DEVIDE:
      Serial.println("** Zero Devide Error check >>");
      Serial.println("*** STM32F103 can't execute 'Zero Devide'.");
      //asm volatile ("sdiv r0,r1,r2"); // only Coretex-M4, Coretex-M3 do not have this instruction
      //asm volatile ("udiv r0,r1,r2"); // only Coretex-M4, Coretex-M3 do not have this instruction
      break;
    case UNDEFINED_OPCODE:
      Serial.println("** Undefined Opecode Error check >>");
      asm volatile (".byte 0xFF, 0xFF, 0xFF, 0xFF");
      break;
    default:
      break;
  }
}
