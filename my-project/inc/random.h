#ifndef rcc_periph_clken
#include <libopencm3/stm32/rcc.h>
#endif

void ADCRandomInit(enum rcc_periph_clken RCC_ADC, uint32_t ADCID);
uint32_t ADCGetRand32 (uint32_t ADCID);
void xorShift32 (uint32_t *state);
