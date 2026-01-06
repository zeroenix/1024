
// Project-local TFT_eSPI setup for ST7789P3 240x320 on ESP32
// Pins per user's hardware: SCLK=IO14, MOSI=IO13, MISO=IO12; TFT CS=IO15; DC=IO2; RST tied to EN; BL=IO27

#define ST7789_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// Use HSPI port (GPIO 12/13/14 default)
#define USE_HSPI_PORT

// SPI pin mapping
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1  // Reset connected to ESP32 EN/RST
#define TFT_BL   27
#define TFT_BACKLIGHT_ON HIGH

// Optional color order tweak if colors look inverted
// #define TFT_RGB_ORDER TFT_BGR

// Fonts
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

// SPI frequencies (tune if needed)
#define SPI_FREQUENCY        27000000
#define SPI_READ_FREQUENCY   20000000
#define SPI_TOUCH_FREQUENCY   2500000
