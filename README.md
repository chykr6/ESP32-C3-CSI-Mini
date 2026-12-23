# ESP32-C3 CSI Mini

基于 ESP32-C3FH4 的通用迷你开发板，外形参考 ESP32-C3 SuperMini。设计优先复用墨水屏项目余料，首个计划应用是用 Wi-Fi 信道状态信息（CSI）检测空间运动。

**Rev A · 原理图阶段**　已分配封装，PCB 为四层、1.0 mm 空白板，尚未确定板框、布局和布线。Blink 和 Button 已通过编译，尚未上板验证。

[引脚表](docs/pinout.md) · [硬件工程](hardware/README.md) · [物料清单](hardware/bom/BOM.csv) · [烧录指南](docs/flashing.md) · [CSI 路线](docs/wifi-csi.md)

## 硬件规格

| 项目 | 设计 |
|---|---|
| 主控 | ESP32-C3FH4，单核 RISC-V，片内 4 MB Flash，外接 40 MHz 晶振 |
| 无线 | 2.4 GHz Wi-Fi、Bluetooth LE，ANT3216LL00R2400A 陶瓷天线 |
| 电源 | USB-C 或 J2.1 输入 5 V，BCT2057ELT33-TR 稳压至 3.3 V |
| 调试 | 原生 USB Serial/JTAG，Type-C 接触焊盘加长至 2.00 mm，便于手焊 |
| 扩展 | 两组 1×8 排针，2.54 mm 针距，引出 13 个 GPIO |

**供电限制**　J2.1 与 USB VBUS 直连，无防倒灌。两路 5 V 只能选一路供电。

## GPIO 速查

| 接口 | 连接 |
|---|---|
| J2，针号 1 → 8 | 5V、GND、3V3、IO4、IO3、IO2、IO1、IO0 |
| J3，针号 1 → 8 | IO5、IO6、IO7、IO8、IO9、IO10、IO20 (RX)、IO21 (TX) |
| SW1 / SW2 | RESET 接 EN，BOOT 接 GPIO9，按下为低 |
| 选装 LED | GPIO8 低电平点亮，D1 和 R10 默认不装 |
| USB | GPIO18 (D−)、GPIO19 (D+) |

GPIO2、8、9 参与启动配置。接外设前请看[引脚复用说明](docs/pinout.md)。

## 快速入门

使用 ESP-IDF 6.0.2 和原生 C。以下 PowerShell 命令从仓库根目录执行，第一行是本机的环境激活脚本，其他环境可直接打开对应版本的 ESP-IDF 终端。

```powershell
. C:\esp\activate-602.ps1
$env:IDF_TARGET = 'esp32c3'
idf.py -C examples/01-blink build
idf.py -C examples/02-button build
```

默认装配建议先用 Button，通过 USB 日志观察 BOOT。Blink 每 500 ms 切换 GPIO8，未装 LED 时也会输出日志。成板后确认端口，再按[烧录指南](docs/flashing.md)执行，例如 `idf.py -C examples/02-button -p COM5 flash monitor`。

## 仓库导航

| 路径 | 内容 |
|---|---|
| [hardware](hardware/README.md) | 用 KiCad 10.0.9 打开 [工程文件](hardware/kicad/ESP32-C3-CSI-Mini.kicad_pro)，附项目库、BOM 和器件资料 |
| [components/board](components/board/include/board.h) | 共享 GPIO 和有效电平定义 |
| [examples](examples/) | 两个可独立构建的 ESP-IDF 工程 |
| [docs](docs/) | [布局与装配](docs/hardware.md)、引脚、烧录和 CSI 计划 |
| [scripts](scripts/) | 维护用的 [KiCad 导出脚本](scripts/export-hardware.ps1) |

## Wi-Fi CSI 计划

先用单板与路由器采集 CSI，比较静止和移动场景，再评估运动检测。采集组件、正式应用和上位机均未实现。[分阶段计划](docs/wifi-csi.md)

硬件、软件独立打标签，见[变更记录](CHANGELOG.md)。项目许可证尚未确定，[第三方库来源和许可](hardware/README.md#项目库和来源)单独列出。

## 参考资料

- [ESP32-C3 数据手册及关键器件资料](hardware/datasheets/README.md) · [乐鑫硬件设计指南](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c3/)
- [T-Display-S3](https://github.com/Xinyuan-LilyGO/T-Display-S3) 和 [Unexpected Maker ESP32-S3](https://github.com/UnexpectedMaker/esp32s3) 提供示例、引脚和硬件资料的组织参考。
- [esp-bsp](https://github.com/espressif/esp-bsp) 与 [esp-dev-kits](https://github.com/espressif/esp-dev-kits) 用于参考板级组件和示例分层。[esp-csi](https://github.com/espressif/esp-csi) 提供 CSI 入门实验。
