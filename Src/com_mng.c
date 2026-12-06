/*
 * com_mng.c
 *
 *  Created on: 7 dic 2026
 *      Author: fredd
 */

#include <stdint.h>
#include <core_cm55.h>
#include <stm32n657xx.h>


int	printf (const char *__restrict, ...) __attribute__ ((__format__ (__printf__, 1, 2)));

static inline uint32_t ITM_SendChar (uint32_t ch)
{
  if (((ITM->TCR & ITM_TCR_ITMENA_Msk) != 0UL) &&      /* ITM enabled */
      ((ITM->TER & 1UL               ) != 0UL)   )     /* ITM Port #0 enabled */
  {
    while (ITM->PORT[0U].u32 == 0UL)
    {
      __asm volatile ("nop");
    }
    ITM->PORT[0U].u8 = (uint8_t)ch;
  }
  return (ch);
}

int _write(int file, char *ptr, int len)
{
    (void)file;

    for (int i = 0; i < len; i++)
    {
        ITM_SendChar((uint32_t)*ptr++);
    }

    return len;
}

void enable_itm ( void )
{
  /* Enable debug and trace clocks */
  DBGMCU->CR |= (1UL << 20) | (1UL << 21);

  /* Enable trace in CoreDebug */
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

  /* Enable ITM and stimulus port 0 */
  ITM->TCR |= ITM_TCR_ITMENA_Msk;
  ITM->TER |= (1UL << 0);\
}
