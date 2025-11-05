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
  int counter = 0;
  while(1) {
    if (BTN_check_clear_pressed(BTN0)) {
      if (15 == counter) {
        counter = 0;
        LED_set(LED0, LED_OFF);
        LED_set(LED1, LED_OFF);
        LED_set(LED2, LED_OFF);
        LED_set(LED3, LED_OFF);
        continue;
      }
      counter++;
      LED_toggle(LED0);   // first bit always alternates from 0 and 1.
      // second bit alternates every two increments
      if (0 == counter % 2 && 0 != counter) LED_toggle(LED1);
      if (0 == counter % 4 && 0 != counter) LED_toggle(LED2);
      if (0 == counter % 8 && 0 != counter) LED_toggle(LED3);
    }
    k_msleep(SLEEP_MS);
  }
	return 0;
}
