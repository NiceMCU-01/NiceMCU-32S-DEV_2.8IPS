#include <Arduino.h>
#include <Wire.h>
#include <driver/spi_master.h>
#include <esp_lcd_io_spi.h>
#include <esp_lcd_panel_io.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_st7789.h>
#include "Hardware.h"

namespace hardware {
namespace {
esp_lcd_panel_handle_t lcd = nullptr;
esp_lcd_panel_io_handle_t io = nullptr;
bool busOK = false, wireOK = false, pwmOK = false;
uint32_t rowsSent = 0;
bool passed(esp_err_t result, const char *step) {
  if (result == ESP_OK) return true;
  Serial.printf("[LCD] %s failed (%s)\n", step, esp_err_to_name(result));
  busOK = false;
  return false;
}

void highFallback() {
  if (pwmOK) ledcDetach(board::backlight);
  pwmOK = false;
  pinMode(board::backlight, OUTPUT);
  digitalWrite(board::backlight, HIGH);
}
} // namespace

bool beginLight() {
  highFallback();
  pwmOK = ledcAttach(board::backlight, board::pwmHz, 8);
  return setLight(100);
}

bool setLight(int percent) {
  // 256 timer counts per period. Arduino-ESP32 maps 255 to full on.
  uint32_t duty = 255;
  switch (percent) {
    case 25: duty = 64; break;
    case 57: duty = 146; break;
    case 75: duty = 192; break;
    default: break;
  }
  if (!pwmOK || !ledcWrite(board::backlight, duty)) {
    highFallback();
    return false;
  }
  return true;
}

void beginDisplay() {
  pinMode(board::startupPulse, OUTPUT);
  digitalWrite(board::startupPulse, LOW);
  delay(20);
  digitalWrite(board::startupPulse, HIGH);
  delay(80);

  spi_bus_config_t bus{};
  bus.mosi_io_num = board::mosi;
  bus.miso_io_num = -1;
  bus.sclk_io_num = board::sclk;
  bus.quadwp_io_num = bus.quadhd_io_num = -1;
  bus.max_transfer_sz = 16 * board::width * sizeof(uint16_t);
  if (!passed(spi_bus_initialize(SPI3_HOST, &bus, SPI_DMA_CH_AUTO), "SPI3")) return;

  esp_lcd_panel_io_spi_config_t spi{};
  spi.cs_gpio_num = board::cs;
  spi.dc_gpio_num = board::dc;
  spi.spi_mode = 0;
  spi.pclk_hz = board::spiHz;
  spi.trans_queue_depth = 1;
  spi.lcd_cmd_bits = 8;
  spi.lcd_param_bits = 8;
  if (!passed(esp_lcd_new_panel_io_spi(SPI3_HOST, &spi, &io), "panel IO")) return;

  esp_lcd_panel_dev_config_t panel{};
  panel.reset_gpio_num = -1;  // EN_RST is wired to the module's EN pin.
  panel.bits_per_pixel = 16;
  // Zero-initialized RGB element order and big-endian data match this panel.
  if (!passed(esp_lcd_new_panel_st7789(io, &panel, &lcd), "ST7789")) return;
  if (!passed(esp_lcd_panel_init(lcd), "init")) return;
  if (!passed(esp_lcd_panel_invert_color(lcd, true), "invert")) return;
  if (!passed(esp_lcd_panel_disp_on_off(lcd, true), "display on")) return;
  delay(20);
  busOK = true;
}

void sendStrip(int y, int rows, uint16_t *pixels) {
  if (!busOK) return;
  const int count = rows * board::width;
  for (int i = 0; i < count; ++i) pixels[i] = __builtin_bswap16(pixels[i]);
  if (!passed(esp_lcd_panel_draw_bitmap(lcd, 0, y, board::width, y + rows, pixels), "bitmap")) return;
  // A commandless polling transfer waits for all queued DMA writes before reuse.
  if (!passed(esp_lcd_panel_io_tx_param(io, -1, nullptr, 0), "sync")) return;
  if (rowsSent < board::height) rowsSent += rows;
}

bool displayReady() {
  return busOK && rowsSent >= board::height;
}

bool beginTouch() {
  pinMode(board::touchIrq, INPUT);
  wireOK = Wire.begin(board::sda, board::scl, 400000);
  if (wireOK) Wire.setTimeOut(12);
  return wireOK;
}

ui::Touch readTouch(ui::Point &point) {
  if (!wireOK) return ui::Touch::Fault;
  uint8_t raw[5];
  Wire.beginTransmission(board::touchAddress);
  Wire.write(0x02);  // Touch count followed by 12-bit X/Y
  if (Wire.endTransmission(false) != 0 ||
      Wire.requestFrom(board::touchAddress, sizeof(raw)) != sizeof(raw)) {
    return ui::Touch::Fault;
  }
  for (auto &v : raw) v = Wire.read();
  if ((raw[0] & 0x0F) == 0) return ui::Touch::Up;
  if ((raw[0] & 0x0F) != 1) return ui::Touch::Fault;
  point.x = ((raw[1] & 15) << 8) | raw[2];
  point.y = ((raw[3] & 15) << 8) | raw[4];
  if (point.x >= board::width || point.y >= board::height) return ui::Touch::Fault;
  return ui::Touch::Down;
}
} // namespace hardware
