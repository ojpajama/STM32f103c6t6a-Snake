#include "random.h"
#include "libopencm3/stm32/rcc.h"
#include <libopencm3/stm32/adc.h>

void ADCRandomInit(enum rcc_periph_clken RCC_ADC, uint32_t ADCID){
    rcc_periph_clock_enable(RCC_ADC);

    adc_power_off(ADCID);
    adc_disable_scan_mode(ADCID);
    adc_set_single_conversion_mode(ADCID);
    adc_disable_external_trigger_regular(ADCID);
    adc_set_right_aligned(ADCID);

    //set clock
    rcc_set_adcpre(RCC_CFGR_ADCPRE_PCLK2_DIV6);
    
    //enable adc
    adc_power_on(ADCID);
    for(int i = 0; i < 10000; i++){ __asm__("nop");}
    adc_reset_calibration(ADCID);
    adc_calibrate(ADCID);
}
static uint16_t ADCReadOnce(uint32_t ADCID, uint8_t channel){
    adc_set_regular_sequence(ADCID, 1, &channel);
    adc_start_conversion_direct(ADCID);
    while (!adc_eoc(ADCID));
    return adc_read_regular(ADCID);
}
uint32_t ADCGetRand32 (uint32_t ADCID){
    uint32_t output = 0;
    uint16_t sample;
    for (uint32_t i = 0; i < 32; i++){
        sample = ADCReadOnce(ADCID, 0);
        output = (output << 1) ^ (sample & 0x01);
    }
    return output;
}
void xorShift32 (uint32_t *state){
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return;
}
