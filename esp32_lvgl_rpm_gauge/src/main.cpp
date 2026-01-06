
#include <Arduino.h>
#include <SPI.h>
#include "User_Setup.h"     // must be included before TFT_eSPI.h when USER_SETUP_LOADED is defined
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <XPT2046_Touchscreen.h>

// === Hardware config (pins from user's setup) ===
static const uint16_t LCD_W = TFT_WIDTH;
static const uint16_t LCD_H = TFT_HEIGHT;
static const uint8_t TOUCH_CS = 33;  // XPT2046 CS
static const uint8_t TOUCH_IRQ = 36; // XPT2046 IRQ (T_IRQ)

TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

// LVGL drawing buffer
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[LCD_W * 10];  // 1/24 screen buffer is enough for partial rendering

// LVGL display flush callback
static void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);
  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)&color_p->full, w * h, true);
  tft.endWrite();
  lv_disp_flush_ready(disp);
}

// --- Simple XPT2046 to LVGL input driver (raw mapping) ---
static bool ts_pressed = false;
static int16_t ts_x = 0, ts_y = 0;

// crude linear calibration (update these after a real calibration)
// raw min/max values vary by panel; start with typical values then adjust
static const int16_t RAW_X_MIN = 200;   // TODO: calibrate
static const int16_t RAW_X_MAX = 3900;  // TODO: calibrate
static const int16_t RAW_Y_MIN = 200;   // TODO: calibrate
static const int16_t RAW_Y_MAX = 3900;  // TODO: calibrate

static void read_touch_raw() {
  if (!ts.touched()) { ts_pressed = false; return; }
  TS_Point p = ts.getPoint();
  // Map raw to screen coordinates (portrait)
  int32_t x = (int32_t)(p.x - RAW_X_MIN) * LCD_W / (RAW_X_MAX - RAW_X_MIN);
  int32_t y = (int32_t)(p.y - RAW_Y_MIN) * LCD_H / (RAW_Y_MAX - RAW_Y_MIN);
  // clamp
  if (x < 0) x = 0; if (x >= LCD_W) x = LCD_W - 1;
  if (y < 0) y = 0; if (y >= LCD_H) y = LCD_H - 1;
  ts_x = (int16_t)x; ts_y = (int16_t)y; ts_pressed = true;
}

static void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
  read_touch_raw();
  data->state = ts_pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
  data->point.x = ts_x;
  data->point.y = ts_y;
}

// === LVGL UI: RPM gauge (lv_meter) ===
lv_obj_t *meter;
lv_meter_scale_t *scale;
lv_meter_indicator_t *needle;
lv_obj_t *label_rpm;

static void ui_create() {
  meter = lv_meter_create(lv_scr_act());
  lv_obj_set_size(meter, 220, 220);
  lv_obj_center(meter);

  scale = lv_meter_add_scale(meter);
  lv_meter_set_scale_ticks(meter, scale, 51, 2, 10, lv_palette_main(LV_PALETTE_GREY));
  lv_meter_set_scale_major_ticks(meter, scale, 5, 4, 20, lv_color_black(), 10);
  lv_meter_set_scale_range(meter, scale, 0, 10000, 240, 150); // RPM 0~10000, 240° sweep

  // color arc for safe/alert/redline
  lv_meter_indicator_t *arc_green = lv_meter_add_arc(meter, scale, 6, lv_palette_main(LV_PALETTE_GREEN), 5);
  lv_meter_set_indicator_start_value(meter, arc_green, 0);
  lv_meter_set_indicator_end_value(meter, arc_green, 6000);

  lv_meter_indicator_t *arc_yellow = lv_meter_add_arc(meter, scale, 6, lv_palette_main(LV_PALETTE_YELLOW), 0);
  lv_meter_set_indicator_start_value(meter, arc_yellow, 6000);
  lv_meter_set_indicator_end_value(meter, arc_yellow, 8500);

  lv_meter_indicator_t *arc_red = lv_meter_add_arc(meter, scale, 6, lv_palette_main(LV_PALETTE_RED), -5);
  lv_meter_set_indicator_start_value(meter, arc_red, 8500);
  lv_meter_set_indicator_end_value(meter, arc_red, 10000);

  needle = lv_meter_add_needle_line(meter, scale, 4, lv_palette_main(LV_PALETTE_BLUE), 0);

  // Chinese title label (requires Chinese font)
  label_rpm = lv_label_create(lv_scr_act());
  lv_obj_align(label_rpm, LV_ALIGN_CENTER, 0, -80);
  lv_label_set_text(label_rpm, "轉速");  // ensure Chinese font is added via LVGL font converter
}

static int rpm = 0;

static void set_rpm(int value) {
  if (value < 0) value = 0; if (value > 10000) value = 10000;
  rpm = value;
  lv_meter_set_indicator_value(meter, needle, rpm);
}

// demo: animate RPM value
static uint32_t last_anim_ms = 0;
static void animate_rpm() {
  uint32_t now = millis();
  if (now - last_anim_ms < 20) return; // ~50Hz
  last_anim_ms = now;
  static int dir = 1;
  set_rpm(rpm + dir * 100);
  if (rpm >= 10000) dir = -1;
  if (rpm <= 0) dir = 1;
}

void setup() {
  Serial.begin(115200);
  delay(100);

  tft.init();
  tft.setRotation(0); // portrait 240x320
  tft.fillScreen(TFT_BLACK);

  ts.begin();
  ts.setRotation(0); // match display rotation

  lv_init();
  lv_disp_draw_buf_init(&draw_buf, buf1, NULL, LCD_W * 10);

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = LCD_W;
  disp_drv.ver_res = LCD_H;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_t *disp = lv_disp_drv_register(&disp_drv);

  static lv_indev_drv_t indev_drv;
  lv_indev_drv_init(&indev_drv);
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = my_touchpad_read;
  lv_indev_t *indev = lv_indev_drv_register(&indev_drv);
  (void)indev; (void)disp;

  ui_create();
}

void loop() {
  lv_timer_handler();
  animate_rpm();
  delay(5);
}
