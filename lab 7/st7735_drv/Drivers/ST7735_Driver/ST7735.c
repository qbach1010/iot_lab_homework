#include "ST7735.h"

#define DELAY         0x80
#define CHAR_BUF_MAX  (16 * 26 * 2)

static const uint8_t init_cmds1[] = {
    15,
    ST7735_SWRESET, DELAY, 150,
    ST7735_SLPOUT,  DELAY, 255,
    ST7735_FRMCTR1, 3, 0x01, 0x2C, 0x2D,
    ST7735_FRMCTR2, 3, 0x01, 0x2C, 0x2D,
    ST7735_FRMCTR3, 6, 0x01, 0x2C, 0x2D, 0x01, 0x2C, 0x2D,
    ST7735_INVCTR,  1, 0x07,
    ST7735_PWCTR1,  3, 0xA2, 0x02, 0x84,
    ST7735_PWCTR2,  1, 0xC5,
    ST7735_PWCTR3,  2, 0x0A, 0x00,
    ST7735_PWCTR4,  2, 0x8A, 0x2A,
    ST7735_PWCTR5,  2, 0x8A, 0xEE,
    ST7735_VMCTR1,  1, 0x0E,
    ST7735_INVOFF,  0,
    ST7735_MADCTL,  1, ST7735_ROTATION,
    ST7735_COLMOD,  1, 0x05
};

static const uint8_t init_cmds2[] = {
    2,
    ST7735_CASET, 4, 0x00, 0x00, 0x00, 0x7F,
    ST7735_RASET, 4, 0x00, 0x00, 0x00, 0x9F
};

static const uint8_t init_cmds3[] = {
    4,
    ST7735_GMCTRP1, 16,
      0x02, 0x1c, 0x07, 0x12, 0x37, 0x32, 0x29, 0x2d,
      0x29, 0x25, 0x2B, 0x39, 0x00, 0x01, 0x03, 0x10,
    ST7735_GMCTRN1, 16,
      0x03, 0x1d, 0x07, 0x06, 0x2E, 0x2C, 0x29, 0x2D,
      0x2E, 0x2E, 0x37, 0x3F, 0x00, 0x00, 0x02, 0x10,
    ST7735_NORON,  DELAY, 10,
    ST7735_DISPON, DELAY, 100
};

void ST7735_Select(void)
{
    HAL_GPIO_WritePin(ST7735_CS_GPIO_Port, ST7735_CS_Pin, GPIO_PIN_RESET);
}

void ST7735_Unselect(void)
{
    HAL_GPIO_WritePin(ST7735_CS_GPIO_Port, ST7735_CS_Pin, GPIO_PIN_SET);
}

static void ST7735_Reset(void)
{
    HAL_GPIO_WritePin(ST7735_RES_GPIO_Port, ST7735_RES_Pin, GPIO_PIN_RESET);
    HAL_Delay(5);
    HAL_GPIO_WritePin(ST7735_RES_GPIO_Port, ST7735_RES_Pin, GPIO_PIN_SET);
    HAL_Delay(5);
}

static void ST7735_WriteCommand(uint8_t cmd)
{
    HAL_GPIO_WritePin(ST7735_DC_GPIO_Port, ST7735_DC_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&ST7735_SPI_PORT, &cmd, 1, ST7735_SPI_TIMEOUT);
}

static void ST7735_WriteData(const uint8_t *buf, uint16_t len)
{
    HAL_GPIO_WritePin(ST7735_DC_GPIO_Port, ST7735_DC_Pin, GPIO_PIN_SET);
    HAL_SPI_Transmit(&ST7735_SPI_PORT, (uint8_t *)buf, len, ST7735_SPI_TIMEOUT);
}

static void ST7735_ExecuteCommandList(const uint8_t *addr)
{
    uint8_t numCommands = *addr++;

    while (numCommands--) {
        ST7735_WriteCommand(*addr++);

        uint8_t  numArgs = *addr++;
        uint16_t ms      = numArgs & DELAY;
        numArgs &= ~DELAY;

        if (numArgs) {
            ST7735_WriteData(addr, numArgs);
            addr += numArgs;
        }

        if (ms) {
            ms = *addr++;
            if (ms == 255) ms = 500;
            HAL_Delay(ms);
        }
    }
}

static void ST7735_SetAddressWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
    uint8_t data[4];

    ST7735_WriteCommand(ST7735_CASET);
    data[0] = 0x00; data[1] = x0 + ST7735_XSTART;
    data[2] = 0x00; data[3] = x1 + ST7735_XSTART;
    ST7735_WriteData(data, 4);

    ST7735_WriteCommand(ST7735_RASET);
    data[1] = y0 + ST7735_YSTART;
    data[3] = y1 + ST7735_YSTART;
    ST7735_WriteData(data, 4);

    ST7735_WriteCommand(ST7735_RAMWR);
}

void ST7735_Init(void)
{
    ST7735_Select();
    ST7735_Reset();
    ST7735_ExecuteCommandList(init_cmds1);
    ST7735_ExecuteCommandList(init_cmds2);
    ST7735_ExecuteCommandList(init_cmds3);
    ST7735_Unselect();
}

void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT)
        return;

    uint8_t data[2] = { (uint8_t)(color >> 8), (uint8_t)(color & 0xFF) };

    ST7735_Select();
    ST7735_SetAddressWindow(x, y, x, y);
    ST7735_WriteData(data, 2);
    ST7735_Unselect();
}

static void ST7735_WriteCharRaw(uint16_t x, uint16_t y, char ch,
                                FontDef font, ST7735_TextMode mode)
{
    uint8_t  buf[CHAR_BUF_MAX];
    uint16_t fg  = (mode == ST7735_TEXT_NORMAL) ? ST7735_WHITE : ST7735_BLACK;
    uint16_t bg  = (mode == ST7735_TEXT_NORMAL) ? ST7735_BLACK : ST7735_WHITE;
    uint16_t len = (uint16_t)font.width * font.height * 2;
    uint16_t n   = 0;

    if (len > CHAR_BUF_MAX)
        return;

    if (ch < 32 || ch > 126)
        ch = '?';

    for (uint32_t row = 0; row < font.height; row++) {
        uint16_t bits = font.data[(ch - 32) * font.height + row];
        for (uint32_t col = 0; col < font.width; col++) {
            uint16_t c = (bits & (0x8000u >> col)) ? fg : bg;
            buf[n++] = (uint8_t)(c >> 8);
            buf[n++] = (uint8_t)(c & 0xFF);
        }
    }

    ST7735_SetAddressWindow(x, y, x + font.width - 1, y + font.height - 1);
    ST7735_WriteData(buf, len);
}

void ST7735_WriteChar(uint16_t x, uint16_t y, char ch,
                      FontDef font, ST7735_TextMode mode)
{
    if (x + font.width > ST7735_WIDTH || y + font.height > ST7735_HEIGHT)
        return;

    ST7735_Select();
    ST7735_WriteCharRaw(x, y, ch, font, mode);
    ST7735_Unselect();
}

void ST7735_WriteString(uint16_t x, uint16_t y, const char *str,
                        FontDef font, ST7735_TextMode mode)
{
    ST7735_Select();

    while (*str) {
        if (x + font.width > ST7735_WIDTH) {
            x = 0;
            y += font.height;
            if (y + font.height > ST7735_HEIGHT)
                break;
            if (*str == ' ') {
                str++;
                continue;
            }
        }
        ST7735_WriteCharRaw(x, y, *str, font, mode);
        x += font.width;
        str++;
    }

    ST7735_Unselect();
}

void ST7735_FillRectangle(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT)
        return;
    if ((x + w - 1) >= ST7735_WIDTH)
        w = ST7735_WIDTH - x;
    if ((y + h - 1) >= ST7735_HEIGHT)
        h = ST7735_HEIGHT - y;

    uint8_t line[ST7735_WIDTH * 2];
    for (uint16_t i = 0; i < w; i++) {
        line[2 * i]     = (uint8_t)(color >> 8);
        line[2 * i + 1] = (uint8_t)(color & 0xFF);
    }

    ST7735_Select();
    ST7735_SetAddressWindow(x, y, x + w - 1, y + h - 1);
    for (uint16_t row = 0; row < h; row++)
        ST7735_WriteData(line, w * 2);
    ST7735_Unselect();
}

void ST7735_FillScreen(uint16_t color)
{
    ST7735_FillRectangle(0, 0, ST7735_WIDTH, ST7735_HEIGHT, color);
}

void ST7735_InvertColors(bool invert)
{
    ST7735_Select();
    ST7735_WriteCommand(invert ? ST7735_INVON : ST7735_INVOFF);
    ST7735_Unselect();
}
