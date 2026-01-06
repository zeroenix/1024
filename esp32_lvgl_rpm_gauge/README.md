
# ESP32 + LVGL 轉速表 (RPM Gauge) 專案

此專案以 **Arduino (PlatformIO)** 為基礎，搭配 **LVGL v8** 與 **TFT_eSPI**，在 ESP32 上以 **ST7789P3 240×320 SPI TFT** 顯示「轉速表 (lv_meter)」。並預留 **XPT2046** 觸控輸入。

## 硬體接線 (沿用您先前的配置)
- SPI：SCLK=IO14、MOSI=IO13、MISO=IO12
- TFT：CS=IO15、DC=IO2、RST 走 EN、背光 BL=IO27
- 觸控：CS=IO33、IRQ=IO36（共用 SPI）

## 編譯與燒錄
1. 安裝 VS Code + PlatformIO。
2. 將本資料夾以 PlatformIO 開啟；連接 ESP32；執行 **Build / Upload** 即可產生並燒錄 `.bin`。
   - 若欲只產生 .bin：Build 完成後於 `.pio/build/esp32dev/` 目錄可找到 `firmware.bin`。

## 自訂中文字型 (顯示「轉速」等中文字)
- 請使用 LVGL 官方 **Font Converter** 將 TTF/WOFF 轉為 `.c` 檔，並把檔案放入 `extras/fonts/` 或 `src/` 中，然後在 `main.cpp` 以 `LV_FONT_DECLARE(...)` 宣告並套用到 `label_rpm`。詳見 `extras/fonts/README.txt`。

## 版本建議
- `platformio.ini` 已鎖定 **espressif32@6.5.0**、`lvgl@^8.3.9`、`TFT_eSPI@^2.5.43`、`XPT2046_Touchscreen@^1.4`，確保相容性。

## 重要說明
- 觸控讀值需**校正**（已在程式中預留 RAW_X/Y_MIN/MAX），請上電後印出或視覺化校正取得正確映射。
- 若顏色反轉，請在 `User_Setup.h` 打開 `#define TFT_RGB_ORDER TFT_BGR`。
