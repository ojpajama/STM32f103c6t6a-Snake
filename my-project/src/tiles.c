#include <stdint.h>
#include "tiles.h"

#define W 0xFFFF  // white pixel
#define B 0x0000  // black pixel
#define G 0x07e0  // green pixel
#define R 0xf800  // red pixel

// Up arrow
uint16_t tile_arrow_up[64] = {
    B,B,B,W,B,B,B,B,
    B,B,W,W,W,B,B,B,
    B,W,B,W,B,W,B,B,
    W,B,B,W,B,B,W,B,
    B,B,B,W,B,B,B,B,
    B,B,B,W,B,B,B,B,
    B,B,B,W,B,B,B,B,
    B,B,B,B,B,B,B,B
};

// Down arrow
uint16_t tile_arrow_down[64] = {
    B,B,B,B,B,B,B,B,
    B,B,B,W,B,B,B,B,
    B,B,B,W,B,B,B,B,
    B,B,B,W,B,B,B,B,
    W,B,B,W,B,B,W,B,
    B,W,B,W,B,W,B,B,
    B,B,W,W,W,B,B,B,
    B,B,B,W,B,B,B,B
};

// Left arrow
uint16_t tile_arrow_left[64] = {
    B,B,B,W,B,B,B,B,
    B,B,W,B,B,B,B,B,
    B,W,B,B,B,B,B,B,
    W,W,W,W,W,W,W,B,
    B,W,B,B,B,B,B,B,
    B,B,W,B,B,B,B,B,
    B,B,B,W,B,B,B,B,
    B,B,B,B,B,B,B,B
};

// Right arrow
uint16_t tile_arrow_right[64] = {
    B,B,B,B,W,B,B,B,
    B,B,B,B,B,W,B,B,
    B,B,B,B,B,B,W,B,
    B,W,W,W,W,W,W,W,
    B,B,B,B,B,B,W,B,
    B,B,B,B,B,W,B,B,
    B,B,B,B,W,B,B,B,
    B,B,B,B,B,B,B,B
};

//snake
uint16_t tile_snake[64] = {
    B,B,B,B,B,B,B,B,
    B,G,G,G,G,G,G,B,
    B,G,G,G,G,G,G,B,
    B,G,G,G,G,G,G,B,
    B,G,G,G,G,G,G,B,
    B,G,G,G,G,G,G,B,
    B,G,G,G,G,G,G,B,
    B,B,B,B,B,B,B,B
};

//apple
uint16_t tile_apple[64] = {
    B,B,B,B,B,B,B,B,
    B,R,R,R,R,R,R,B,
    B,R,R,R,R,R,R,B,
    B,R,R,R,R,R,R,B,
    B,R,R,R,R,R,R,B,
    B,R,R,R,R,R,R,B,
    B,R,R,R,R,R,R,B,
    B,B,B,B,B,B,B,B
};
