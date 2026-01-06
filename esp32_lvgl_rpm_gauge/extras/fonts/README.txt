
使用 LVGL Font Converter 將中文字型 (TTF/WOFF) 轉為 C 陣列：
1) 開啟 https://lvgl.io/tools/fontconverter
2) Name：自訂名稱，例如 NotoSansCJK_20；Size：字高 (例如 20px)；Bpp：建議 4。
3) 選擇字型檔，Range 可填 0x4E00-0x9FA5（常用中日韓統一漢字範圍）。
4) 下載 .c 檔，置於專案並在程式加入：

   ```c
   LV_FONT_DECLARE(NotoSansCJK_20);
   lv_obj_set_style_text_font(label_rpm, &NotoSansCJK_20, 0);
   ```
