/*
 * main.c
 */

#include <inttypes.h>

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "BTN.h"
#include "LED.h"

#define SLEEP_MS 1

int main(void) {
  int setTime = 0;
  int passlen = 0;
  int *passcode = k_malloc(0);

  if (0 > BTN_init()) {
    return 0;
  }
  if (0 > LED_init()) {
    return 0;
  }
  
  
  LED_set(LED0, LED_ON);
  printk("Press BTN3 within 3 seconds to set a custom passcode...\n");

  // 3s setup window
  while (setTime < 3000) { 
    if (BTN_check_clear_pressed(BTN3)) {
      LED_set(LED0, LED_OFF);
      printk("Entering passcode setup mode.\n");
      while (!BTN_check_clear_pressed(BTN3)) {
        // else ifs to check conditions once per run.
        if (BTN_check_clear_pressed(BTN0)) {
          passcode = k_realloc(passcode, (passlen + 1) * sizeof(int));
          passcode[passlen++] = 0;
        }
        else if (BTN_check_clear_pressed(BTN1)) {
          passcode = k_realloc(passcode, (passlen + 1) * sizeof(int));
          passcode[passlen++] = 1;
        }
        else if (BTN_check_clear_pressed(BTN2)) {
          passcode = k_realloc(passcode, (passlen + 1) * sizeof(int));
          passcode[passlen++] = 2;
        }
      }
      printk("Passcode saved (%d digits)\n", passlen);
      break;
    }
    k_msleep(100);
    setTime +=100;
  }

  // if no passcode use default
  if (0 == passlen) {
    passlen = 5;
    passcode = k_realloc(passcode, passlen * sizeof(int));
    static int defaultCode[5] = {1,2,1,0,0};
    for (int i = 0; i < passlen; i++) passcode[i] = defaultCode[i];
    printk("Using default passcode.\n");
  }

  while(1) {
    int* entered = k_malloc(passlen * sizeof(int));
    int pressCount = 0;
    bool notEqual = false;
    LED_set(LED0, LED_ON);

    // check and remember order of button presses
    printk("Enter passcode.\n");
    while (!BTN_check_clear_pressed(BTN3)) {
      // will tell verification that password was too long.
      if (passlen < pressCount) {
        notEqual = true;
        break;
      }

      // else ifs to check conditions once per run.
      if (BTN_check_clear_pressed(BTN0)) {
        entered[pressCount++] = 0;
      }
      else if (BTN_check_clear_pressed(BTN1)) {
        entered[pressCount++] = 1;
      }
      else if (BTN_check_clear_pressed(BTN2)) {
        entered[pressCount++] = 2;
      }
      
    }

    for (int i = 0; i < 5; i++) {
      if (passcode[i] != entered[i]) {
        notEqual = true;
        break;        // break this for loop.
      } 
    }

    if (!notEqual) {
        printk("Correct!\n");
    } else if (notEqual) {
      printk("Incorrect!\n");
    }
    
    LED_set(LED0, LED_OFF);
    while (!BTN_check_clear_pressed(BTN0) && !BTN_check_clear_pressed(BTN1) && !BTN_check_clear_pressed(BTN2) && !BTN_check_clear_pressed(BTN3)) {
      k_msleep(500);
    }
    
    k_free(entered);
  }
	return 0;
}
