#ifndef uint32_t
#include <stdint.h>
#endif



void LCDWriteCommand (uint8_t command);
void LCDWriteData (uint8_t data);
void LCDInit(void);
void LCDFillScreen(uint16_t color);
void LCDSetAddressWindow (uint8_t XStart, uint8_t XEnd, uint8_t YStart, uint8_t YEnd);
void LCDDrawRect (uint8_t XStart, uint8_t XEnd, uint8_t YStart, uint8_t YEnd, uint16_t color);
void LCDDrawTile (uint8_t TileX, uint8_t TileY, uint16_t *colorArray);
