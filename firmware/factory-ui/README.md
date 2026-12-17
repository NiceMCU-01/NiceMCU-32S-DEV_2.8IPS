# Factory UI 2.0.2 · Arduino 预编译固件

[English](README_EN.md) · [Arduino 源码和使用说明](../../Factory_UI/README.md)

适用型号为 **NiceMCU-32S-DEV_2.8IPS**，ESP32，4 MB Flash。[下载合并固件](./NiceMCU-32S-Factory-UI-v2.0.2.bin?raw=1)。

> 请先备份原固件和数据。从零地址写入此文件会替换引导程序、分区表和应用，并清空默认 NVS 分区中的设置。不要将它写到应用分区地址。

1. 用 USB 数据线接入开发板，关闭串口监视器，确认选中了目标板的端口。
2. 在烧录工具中选择 ESP32，只加载上面的 BIN 文件，起始地址填 **0x0000**，使用 DIO、40 MHz、4 MB。无需整片擦除。
3. 写入并校验后，松开 BOOT，按一下 RST。首页默认 100%。短按 BOOT 依次到 75%、57%、25%、100%。按住至少 1.2 秒后松开恢复 100%。也可点 IO → Adjust 选择档位。

使用 esptool 5.x 时，可把下方的 COM4 换成实际端口，在固件目录运行。

```sh
esptool --chip esp32 --port COM4 write-flash 0x0000 NiceMCU-32S-Factory-UI-v2.0.2.bin
esptool --chip esp32 --port COM4 verify-flash 0x0000 NiceMCU-32S-Factory-UI-v2.0.2.bin
```

文件 SHA-256 为 `218dd28eb52536c8036f08ef26e0a49d003e8247c1f0e3f0d26c6458c518cf95`。
