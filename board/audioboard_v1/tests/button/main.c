/*
 * board/audioboard_v1/tests/button/main.c
 * Copyright (C) 2026 xent
 * Project is distributed under the terms of the GNU General Public License v3.0
 */

#include "board_shared.h"
#include <halm/interrupt.h>
#include <halm/timer.h>
/*----------------------------------------------------------------------------*/
static void onButtonPressed(void *argument)
{
  struct Pin * const led = argument;
  pinToggle(*led);
}
/*----------------------------------------------------------------------------*/
int main(void)
{
  boardSetupClock();

  struct Pin led = pinInit(BOARD_LED_PIN);
  pinOutput(led, BOARD_LED_INV);

  struct ChronoPackage chronoPackage = boardSetupChronoPackage();
  struct ButtonPackage buttonPackage = boardSetupButtonPackage(
      chronoPackage.factory);

  for (size_t i = 0; i < ARRAY_SIZE(buttonPackage.buttons); ++i)
  {
    interruptSetCallback(buttonPackage.buttons[i], onButtonPressed, &led);
    interruptEnable(buttonPackage.buttons[i]);
  }

  timerEnable(chronoPackage.factory);

  while (1);
  return 0;
}
