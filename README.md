# NiceMCU-32S-DEV_2.8IPS

[English](README_EN.md) · [Arduino 源码](Factory_UI/) · [烧录说明](firmware/factory-ui/README.md) · [原理图](docs/NiceMCU-32S-2.8IPS_原理图V2.0.pdf)

**Factory UI v2.0.2** 是这款 ESP32 开发板的 Arduino 示例，可用来测试 2.8 英寸 IPS 触摸屏和背光。

![Factory UI 的 Home、IO、WiFi 和 SD 页面，图中数值为示例](docs/images/factory-ui-v2.0.2.png)

## 触摸和背光

在卡片上左右滑动，或点下方的圆点翻页。按住屏幕时，右上角显示 `T: DOWN`，坐标随手指移动。松手后显示 `T: UP`，保留最后一次触摸的坐标。

开机或按 RST 复位后，背光为 100%。短按 **BOOT** 逐档切换，顺序是 100% → 75% → 57% → 25% → 100%。想直接调到最亮，按住 BOOT 至少 1.2 秒再松开即可。

也可以点 **IO → Adjust** 选亮度。坐标下方的百分比约 1.5 秒后消失，亮度保持不变。

Home 第二页显示运行时间、剩余堆内存和 Flash 容量。WiFi 和 SD 只展示界面，不联网，也不读写存储卡。

## 用 Arduino IDE 上传

1. 解压后保留整个 `Factory_UI` 文件夹，用 Arduino IDE 2.x 打开 [Factory_UI.ino](Factory_UI/Factory_UI.ino)。
2. 在开发板管理器中安装 **esp32 by Espressif Systems 3.3.13**，无需另装库。
3. 选择 **ESP32 Dev Module** 和对应串口，按下表设置后点击“验证”。备份好原有程序和数据后，再点“上传”。

| 选项 | 设置 |
| --- | --- |
| Flash Size | 4 MB |
| Flash Mode / Flash Frequency | DIO / 40 MHz |
| Partition Scheme | Default 4MB with spiffs |
| PSRAM | Disabled |
| Erase All Flash Before Sketch Upload | Disabled |

示例使用 Arduino-ESP32 3.x 的 LEDC 接口，不兼容 2.x。详见 [安装与排查指南](Factory_UI/README.md)。

## 直接烧录固件

[下载 Factory UI v2.0.2（BIN）](firmware/factory-ui/NiceMCU-32S-Factory-UI-v2.0.2.bin?raw=1) · [烧录步骤及 SHA-256](firmware/factory-ui/README.md)

> **烧录前请备份。** 这是合并固件，起始地址填 `0x0000`，不要填 `0x10000`。写入时会覆盖引导程序、分区表和应用，并清空默认 NVS 分区中的设置。

## 硬件资料

- [开发板原理图 V2.0（PDF）](docs/NiceMCU-32S-2.8IPS_原理图V2.0.pdf)
- [开发板产品手册 V2.0（DOCX）](docs/NiceMCU_32S_2.8IPS产品手册V2.0.docx)
- [XH-32S 模组手册 V2.0（DOCX）](docs/SPARKLEIOT_XH-32S模组手册V2.0本.docx)
- [HS-CT28QV-A082-TPM 屏幕规格书（PDF）](docs/DIY0159_HS-CT28QV-A082-TPM_%20SPEC.pdf)

| 板载器件 | ESP32 引脚 |
| --- | --- |
| ST7789（240 × 320） | MOSI 13、SCLK 14、CS 15、DC 12 |
| CST816D（I²C 地址 `0x15`） | SDA 33、SCL 32、INT 36 |
| 屏幕与触摸共用复位 | `EN_RST`，接模组 EN 引脚 |
| ADC 输入 | GPIO34，接板载分压电路 |
| 背光 | GPIO25，400 Hz PWM，高电平有效 |
| BOOT | GPIO0，低电平有效 |

引脚定义见 [BoardConfig.h](Factory_UI/BoardConfig.h)。将串口监视器的波特率设为 **115200**，发送 `?` 可查看当前页面、亮度和触摸状态。

代码采用 [MIT 许可证](LICENSE)，Montserrat 字形采用 [SIL OFL 1.1](Factory_UI/OFL.txt)。
