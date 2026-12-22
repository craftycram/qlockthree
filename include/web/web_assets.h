#ifndef WEB_ASSETS_H
#define WEB_ASSETS_H

#include <cstdint>

// The web interface from data/, gzip-compressed by scripts/compress_web.py.
// New file: add it to embed_files in platformio.ini and declare it here.

// CSS Files
extern const uint8_t common_css_start[] asm("_binary_data_css_common_css_gz_start");
extern const uint8_t common_css_end[] asm("_binary_data_css_common_css_gz_end");
extern const uint8_t dark_css_start[] asm("_binary_data_css_dark_css_gz_start");
extern const uint8_t dark_css_end[] asm("_binary_data_css_dark_css_gz_end");

// JavaScript Files
extern const uint8_t api_js_start[] asm("_binary_data_js_api_js_gz_start");
extern const uint8_t api_js_end[] asm("_binary_data_js_api_js_gz_end");
extern const uint8_t utils_js_start[] asm("_binary_data_js_utils_js_gz_start");
extern const uint8_t utils_js_end[] asm("_binary_data_js_utils_js_gz_end");

// HTML Pages
extern const uint8_t index_html_start[] asm("_binary_data_pages_index_html_gz_start");
extern const uint8_t index_html_end[] asm("_binary_data_pages_index_html_gz_end");
extern const uint8_t time_html_start[] asm("_binary_data_pages_time_html_gz_start");
extern const uint8_t time_html_end[] asm("_binary_data_pages_time_html_gz_end");
extern const uint8_t led_html_start[] asm("_binary_data_pages_led_html_gz_start");
extern const uint8_t led_html_end[] asm("_binary_data_pages_led_html_gz_end");
extern const uint8_t led_mapping_html_start[] asm("_binary_data_pages_led_mapping_html_gz_start");
extern const uint8_t led_mapping_html_end[] asm("_binary_data_pages_led_mapping_html_gz_end");
extern const uint8_t dev_html_start[] asm("_binary_data_pages_dev_html_gz_start");
extern const uint8_t dev_html_end[] asm("_binary_data_pages_dev_html_gz_end");
extern const uint8_t birthdays_html_start[] asm("_binary_data_pages_birthdays_html_gz_start");
extern const uint8_t birthdays_html_end[] asm("_binary_data_pages_birthdays_html_gz_end");
extern const uint8_t cloud_html_start[] asm("_binary_data_pages_cloud_html_gz_start");
extern const uint8_t cloud_html_end[] asm("_binary_data_pages_cloud_html_gz_end");

#endif // WEB_ASSETS_H
