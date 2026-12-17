# NiceMCU Factory UI 2.0.2 · Arduino 版

[English](README_EN.md)

适用于 **NiceMCU-32S-DEV_2.8IPS**。上电进入英文设备信息页，背光默认 **100%**。无需连接网络或插入存储卡。程序不保存亮度，复位后回到首页和最高档。

## 用 Arduino IDE 打开

1. 保留整个 `Factory_UI` 文件夹，包括 `src` 字形和图标。双击其中的 [Factory_UI.ino](Factory_UI.ino)。
2. 在 Arduino IDE 2.x 的开发板管理器安装 **esp32 by Espressif Systems 3.3.13**。若搜索不到，请按 [Espressif 安装说明](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) 添加稳定版开发板索引。无需通过库管理器安装任何库。
3. 在“工具”菜单选择下列参数，接入 USB 数据线，选对应的串口。
4. 点击“验证”编译。需要更新板上程序时，先备份原固件和重要数据，再点“上传”。正常启动时请松开 BOOT。

| 选项 | 设置 |
| --- | --- |
| 开发板 | ESP32 Dev Module |
| Flash Size | 4 MB |
| Flash Mode / Flash Frequency | DIO / 40 MHz |
| Partition Scheme | Default 4MB with spiffs |
| PSRAM | Disabled |
| Erase All Flash Before Sketch Upload | Disabled |

本例使用 Arduino-ESP32 3.x 的 LEDC 接口，2.x 不适用。只需开发板包自带的 ST7789 驱动（`esp_lcd`）、SPI 主机驱动、Wire 和核心 API。位图字形已内置。

## 试一下

| 操作 | 结果 |
| --- | --- |
| 短按 BOOT 后松开 | 100% → 75% → 57% → 25% → 100%，每次切换一档 |
| 按住 BOOT 至少 1.2 秒后松开 | 直接恢复 100%，按住期间不连跳 |
| 点底栏 IO，再点 Adjust | 点选 25%、57%、75% 或 100%，蓝色为当前档 |
| 点底栏 Home、IO、WiFi 或 SD | 进入该栏目第一页 |
| 在卡片内左滑、右滑，或点下方圆点 | 切换同一栏目的两页，滑动经过亮度按钮不会选档 |

每一页右上角都显示触摸状态。按下或拖动时，`T: DOWN 123,045` 中的数字随手指移动，依次为 X 和 Y 坐标。抬手后显示 `T: UP 123,045`，保留最后位置。第一次触摸前为 `T: UP 000,000`。原点在左上角，X 向右从 0 到 239，Y 向下从 0 到 319。

四档均为 PWM 设定值，不提供关屏档。调光时，当前亮度会在坐标下方显示约 1.5 秒。Home 第二页显示运行时间、可用堆内存和 Flash 容量。IO 提供引脚说明与调光。WiFi 和 SD 仅演示信息布局，程序不会连接网络、挂载或写入存储卡。

## 接线与排查

- ST7789 竖屏 240 × 320，MOSI 13、SCLK 14、CS 15、DC 12。
- 屏幕和触摸共用复位线 `EN_RST`，接模组的 EN 引脚。示例启动时还会将 GPIO2 拉低 20 ms 后置高，该引脚与复位线分开。
- CST816D 使用 I²C 地址 `0x15`，SDA 33、SCL 32、INT 36。程序轮询读坐标。
- GPIO34 接板载 3.3 V 分压电路。IO 页的 `ADC` 只标明引脚用途，示例不读取电压。
- BOOT 为 GPIO0，低电平按下，消抖 35 ms。GPIO25 输出 400 Hz、8 位 PWM，高电平有效。
- 串口监视器选 **115200**，发送 `?` 可读取状态。栏目编号 0 至 3 对应底栏从左到右，页码从 0 开始。`lcd_io=1` 表示首帧数据已通过 SPI 发送且未报告传输错误，请以屏幕实际显示为准。`touch=1` 表示触摸总线可读，`duty` 是控制器计数，均不能替代实际触摸或亮度测量。
- 串口状态中的 `contact`、`x` 和 `y` 对应右上角的状态与坐标。若持续显示 `T: ERR`，可先用 BOOT 调光，检查触摸连接后复位。若显示 `BL fixed`，PWM 初始化或写入失败，程序已将背光引脚置高。若画面不亮，先松开 BOOT 并按复位，再核对开发板型号、串口日志和供电。

## 工程结构

[BoardConfig.h](BoardConfig.h) 集中定义引脚和时间参数。[Hardware.cpp](Hardware.cpp) 驱动屏幕、触摸与背光。[Controls.cpp](Controls.cpp) 处理按键和手势。[FactoryUI.cpp](FactoryUI.cpp) 按 16 行分块绘制，切换档位时只刷新变化区域。

代码使用 [MIT 许可证](LICENSE)。内置 Montserrat 字形遵循 [SIL Open Font License 1.1](OFL.txt)。
