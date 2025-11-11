#include <stdint.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/spi.h>
#include <libopencm3/stm32/rcc.h>

#include "LCD.h"

//alignes all code images to fit correctly
#define X_OFFSET 2
#define Y_OFFSET 3



void LCDWriteCommand (uint8_t command){
    gpio_clear(GPIOA, GPIO4 | GPIO3);
    spi_send(SPI1, command);
    (void)spi_read(SPI1);
    gpio_set(GPIOA, GPIO3);
    return;
}
void LCDWriteData (uint8_t data) {
    gpio_clear(GPIOA, GPIO3);
    gpio_set(GPIOA, GPIO4);
    spi_send(SPI1, data);
    (void)spi_read(SPI1);
    gpio_set(GPIOA, GPIO3);
    return;
}
void LCDInit (void){
    // Reset pulse
    gpio_clear(GPIOA, GPIO2);
    for (volatile int i = 0; i < 500000; i++) __asm__("nop");
    gpio_set(GPIOA, GPIO2);
    for (volatile int i = 0; i < 500000; i++) __asm__("nop");

    // Software reset
    LCDWriteCommand(0x01);
    for (volatile int i = 0; i < 500000; i++) __asm__("nop");

    // Sleep out
    LCDWriteCommand(0x11);
    for (volatile int i = 0; i < 500000; i++) __asm__("nop");

    // Display on
    LCDWriteCommand(0x29);

    LCDWriteCommand(0x3A);
    LCDWriteData(0x05);

    // Frame rate control
    LCDWriteCommand(0xB1);
    LCDWriteData(0x01);
    LCDWriteData(0x2C);
    LCDWriteData(0x2D);

    // Display inversion control
    LCDWriteCommand(0xB4);
    LCDWriteData(0x07);

    // Power control
    LCDWriteCommand(0xC0);
    LCDWriteData(0xA2);
    LCDWriteData(0x02);
    LCDWriteData(0x84);

    LCDWriteCommand(0xC1);
    LCDWriteData(0xC5);

    LCDWriteCommand(0xC5);
    LCDWriteData(0x0E);

    //Color control
    LCDWriteCommand(0x36);
    LCDWriteData(0xC8);

}


void LCDSetAddressWindow (uint8_t XStart, uint8_t XEnd, uint8_t YStart, uint8_t YEnd){

    //Set X range
    LCDWriteCommand (0x2A);
    LCDWriteData(0x00);
    LCDWriteData(XStart + X_OFFSET);
    LCDWriteData(0x00);
    LCDWriteData(XEnd + X_OFFSET);

    //Set Y range
    LCDWriteCommand(0x2B);
    LCDWriteData(0x00);
    LCDWriteData(YStart + Y_OFFSET);
    LCDWriteData(0x00);
    LCDWriteData(YEnd + Y_OFFSET);

    //Start Write to RAM
    LCDWriteCommand(0x2C);

    return;
}
void LCDDrawRect (uint8_t XStart, uint8_t YStart, uint8_t width, uint8_t height, uint16_t color){
    LCDSetAddressWindow(XStart, XStart + width - 1, YStart, YStart + height - 1);

    for(uint32_t i = 0; i < (uint32_t)width * height; i++){
        LCDWriteData(color >> 8);
        LCDWriteData(color & 0xFF);
    }
}
void LCDDrawTile (uint8_t TileX, uint8_t TileY, uint16_t *colorArray){
    LCDSetAddressWindow (TileX << 3, (TileX << 3) + 7, TileY << 3, (TileY << 3) + 7);

    for (uint32_t i = 0; i < 64; i++){
        LCDWriteData (*colorArray >> 8);
        LCDWriteData (*colorArray & 0xFF);
        colorArray++;
    }

    return;
}


