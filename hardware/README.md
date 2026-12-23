# Rev A 硬件工程

用 KiCad 10.0.9 打开 [主工程](kicad/ESP32-C3-CSI-Mini.kicad_pro)，安装配套官方符号、封装和 3D 模型。
工程内的两张库表引用 `${KIPRJMOD}/libs` 和官方变量 `${KICAD10_SYMBOL_DIR}`、`${KICAD10_FOOTPRINT_DIR}`、`${KICAD10_3DMODEL_DIR}`。无需修改全局库。

[原理图](kicad/ESP32-C3-CSI-Mini.kicad_sch) · [空白 PCB](kicad/ESP32-C3-CSI-Mini.kicad_pcb) · [BOM](bom/BOM.csv) · [装配与布局](../docs/hardware.md) · [数据手册](datasheets/README.md)

## 物料筛选

| 条件 | 位号数 | 含义 |
|---|---:|---|
| EPD + Fit | 21 | 墨水屏工程网表中已有相同型号和立创编号，库存待点数 |
| New + Fit | 14 | 新增且计划装配，包括两颗 TS3425BA |
| New + DNP | 4 | C16、C17 预留调谐，D1、R10 选装 |

按 `Mount=Fit` 筛选默认装配清单，再按 `Source` 备料。空料号尚待选型。
SW1、SW2 在图上按功能标注 RESET、BOOT，BOM 按同一型号合并。

## 工程检查

将 KiCad 的 bin 目录加入当前终端的 PATH，或通过 `-Cli` 指定 kicad-cli.exe 路径。在仓库根目录执行 `./scripts/export-hardware.ps1`。脚本先运行 ERC，再导出 PDF 和 XML 网表至 `dist/hardware/`。手工维护的 BOM 包含复用信息，脚本不会覆盖它。

## 项目库和来源

- 主控、晶振、排针、常规无源件和 LED 直接引用 KiCad 官方库。U1 采用 MCU_Espressif 的 ESP32-C3，实装 FH4。官方库需安装符号、封装和 3D 模型。
- J1 基于 KiCad 10.0.9 官方 Connector_USB 中的 USB_C_Receptacle_G-Switch_GT-USB-7010ASV，按 [KiCad 库许可](https://www.kicad.org/libraries/license/) 保留 CC BY-SA 4.0 及其例外。项目派生版将尾端焊盘由 1.24 延长至 2.00 mm，最外两组地焊盘再向板内移 0.10 mm 避开定位孔。保留原孔、外壳槽、接点横向位置，更新庭院并配套 C2988369 STEP。
- [TS3425BA C2681476](https://xonstorage.z8.web.core.windows.net/pdf/shou_ts3425ba_apr22_xonlink.pdf#page=4) 两颗按键按第 4 页推荐焊盘修订，单焊盘 1.05 × 0.65 mm，中心距 4.15 × 2.15 mm。1/2 同组，3/4 同组。
- [BCT2057ELT33-TR C2924396](https://www.broadchip.com/Public/Uploads/uploadfile/files/20240724/BCT2057.pdf) 与 [ANT3216LL00R2400A C293767](https://www.lcsc.com/product-detail/C293767.html) 沿用原项目的型号。项目库中的专用符号、封装和 STEP 源自立创 EasyEDA，经 easyeda2kicad 转换，修订引脚电气类型、丝印、封装庭院和模型路径。天线使用 KiCad 标准 Device:Antenna_Chip 符号。

EasyEDA 来源文件的单独授权条款未随原工程提供，公开分发前需核实。
