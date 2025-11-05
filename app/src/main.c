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

  if (0 > BTN_init()) {
    return 0;
  }
  if (0 > LED_init()) {
    return 0;
  }
  
  int passcode[] = {1, 2, 1, 0, 0};

  while(1) {
    int entered[5] = {NULL};
    int pressCount = 0;
    bool notEqual = false;
    LED_set(LED0, LED_ON);

    // check and remember order of button presses
    while (!BTN_check_clear_pressed(BTN3)) {
      // will tell verification that password was too long.
      if (5 < pressCount) {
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
        printk("Incorrect!\n");
        notEqual = true;
        break;        // break this for loop.
      } 
    }

    if (!notEqual) {
        printk("Correct!\n");
    }
    
    LED_set(LED0, LED_OFF);
    while (!BTN_check_clear_pressed(BTN0) && !BTN_check_clear_pressed(BTN1) && !BTN_check_clear_pressed(BTN2) && !BTN_check_clear_pressed(BTN3)) {
      k_msleep(500);
    }
    
  }
	return 0;
}
