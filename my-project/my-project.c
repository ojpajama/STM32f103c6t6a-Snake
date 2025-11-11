#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/stm32/spi.h>
#include <libopencm3/stm32/adc.h>
#include <stdint.h>


#include "libopencm3/stm32/f1/gpio.h"
#include "libopencm3/stm32/f1/rcc.h"
#include "tiles.h"
#include "LCD.h"
#include "random.h"


typedef enum{
    up,
    down,
    left,
    right
} direction;


uint8_t moveSnake (direction dir, uint8_t snakeLength,  uint8_t *snake);
uint8_t handleApple (uint8_t *apple, uint8_t *snakeLength, uint8_t *snake, uint32_t *seed);

/*
 * Moves Snake in direction
 *
 * Returns:
 * -0: all good
 * -1: Off side / Hit wall
 * -2: Hit self
 *
 * -dir: direction to move the snake
 * -snakeLength: Length of snake 0 means snake has only the head
 * -snake: pointer to array for snake
 */
uint8_t moveSnake (direction dir, uint8_t snakeLength, uint8_t *snake){
    LCDDrawRect((snake[snakeLength] & 0x0F) * 8, (snake[snakeLength] >> 4) * 8, 8, 8, 0x0000);
    snake[snakeLength + 1] = snake[snakeLength];
    for (uint8_t i = snakeLength; i > 0; i--){
        snake[i] = snake[i - 1];
    }
    switch (dir){
        case up:
            snake[0] -= 0x10;
            break;
        case down:
            snake[0] += 0x10;
            break;
        case left:
            snake[0] -= 0x01;
            break;
        case right:
            snake[0] += 0x01;
            break;
    }
    LCDDrawTile(snake[0] & 0x0F, snake[0] >> 4, tile_snake);

    //check for snake going off the board
    if ((snake[0] & 0x0F) == 15 && (snake[1] & 0x0F) == 0){
        return 1;
    }else if ((snake[0] & 0x0F) == 0 && (snake[1] & 0x0F) == 15){
        return 1;
    }else if ((snake[0] >> 4) == 0 && (snake[1] >> 4) == 15){
        return 1;
    }else if ((snake[0] >> 4) == 15 && (snake[1] >> 4) == 0){
        return 1;
    }

    //check for snake hitting itself
    for (uint8_t i = 1; i <= snakeLength; i++){
        if (snake[i] == snake[0]){
            return 1;
        }
    }
    return 0;
}


uint8_t handleApple (uint8_t *apple, uint8_t *snakeLength, uint8_t *snake, uint32_t *seed){
    if (snake[0] == *apple){
        (*snakeLength)++;
        LCDDrawTile(snake[*snakeLength] & 0x0F, snake[*snakeLength] >> 4, tile_snake);
        if (*snakeLength == 0xFF){
            return 1;
        }
        bool validApple = false;
        uint8_t appleCanidit;
        while (!validApple){
            xorShift32(seed);
            appleCanidit = *seed & 0xFF;
            validApple = true;
            for(int8_t i = 0; i <= *snakeLength; i++){
                if (snake[i] == appleCanidit){
                    validApple = false;
                    break;
                }
            }
        }
        *apple = appleCanidit;
        LCDDrawTile(*apple & 0x0F, *apple >> 4, tile_apple);
    }
    return 0;
}

int main(void) {

    //set pC13 for LED
    rcc_periph_clock_enable(RCC_GPIOC);
    gpio_set_mode(GPIOC, GPIO_MODE_OUTPUT_2_MHZ,
              GPIO_CNF_OUTPUT_PUSHPULL, GPIO13);

    //setup SPI1 needed for lcd
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_SPI1);

    gpio_set_mode(GPIOA, GPIO_MODE_OUTPUT_50_MHZ, GPIO_CNF_OUTPUT_ALTFN_PUSHPULL, GPIO5 | GPIO7);
    gpio_set_mode(GPIOA, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOAT, GPIO6);

    spi_init_master(
            SPI1,
            SPI_CR1_BAUDRATE_FPCLK_DIV_64,
            SPI_CR1_CPOL_CLK_TO_0_WHEN_IDLE,
            SPI_CR1_CPHA_CLK_TRANSITION_1,
            SPI_CR1_DFF_8BIT,
            SPI_CR1_MSBFIRST
            );


    spi_enable_software_slave_management(SPI1);
    spi_set_nss_high(SPI1);
    spi_enable(SPI1);

    //setup LCD control pins
    gpio_set_mode(GPIOA, GPIO_MODE_OUTPUT_2_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO4 | GPIO3 | GPIO2);

    //Setup D Pad Inputs
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_AFIO);

    gpio_set_mode(GPIOB, GPIO_MODE_INPUT , GPIO_CNF_INPUT_PULL_UPDOWN, GPIO12 | GPIO13 | GPIO14 | GPIO15);
    gpio_clear(GPIOB, GPIO12 | GPIO13 | GPIO14 | GPIO15);

#define DPAD_DOWN GPIO15
#define DPAD_UP GPIO13
#define DPAD_LEFT GPIO12
#define DPAD_RIGHT GPIO14

    //LCDInit();

    gpio_clear(GPIOC, GPIO13);
    gpio_clear(GPIOA, GPIO3);

    LCDInit();

    //fill screen black
    LCDDrawRect(0, 0, 128, 128, 0x0000);


    uint8_t body[256];
    body[0] = 0x88;

    direction dir = right;
    uint8_t apple = 0x8C;
    LCDDrawTile(apple & 0x0F, apple >> 4, tile_apple);
    uint8_t len = 0;

    //init randomness
    ADCRandomInit(RCC_ADC1, ADC1);
    uint32_t seed = ADCGetRand32 (ADC1);




    while (1){
        gpio_toggle(GPIOC, GPIO13);
        //Get Input
        if (gpio_get(GPIOB, DPAD_DOWN) && dir != up){
            dir = down;
        }else if (gpio_get(GPIOB, DPAD_UP) && dir != down){
            dir = up;
        }else if (gpio_get(GPIOB, DPAD_LEFT) && dir != right){
            dir = left;
        }else if (gpio_get(GPIOB, DPAD_RIGHT) && dir != left){
            dir = right;
        }


        switch (moveSnake(dir, len, body)){
            case 1:
                //off board
                LCDDrawRect(0, 0, 128, 128, 0xF000);
                return 1;
                break;
            default:
                break;
        }
        switch (handleApple(&apple, &len, body, &seed)){
            default:
                break;
        }








        for (int i = 0; i < 500000; i++){__asm__("nop");}

    }
    return 0;
}
