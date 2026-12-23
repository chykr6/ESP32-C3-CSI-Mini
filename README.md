# ESP32-C3 CSI Mini · Rev A

用 ESP32-C3FH4 制作 2.4 GHz Wi-Fi CSI 实验板。KiCad 10.0.9 工程，已完成原理图与封装分配。PCB 只设四层铜、1.0 mm 标称厚度，板框、摆件、叠层细节和布线留给设计者。

## 开始布局

1. 用 KiCad 10 打开 `ESP32-C3-CSI-Mini.kicad_pro`。项目库表通过 `${KIPRJMOD}` 和 KiCad 10 官方路径变量加载，无需手动添加全局库。
2. 在原理图编辑器按 **F8**，更新 PCB 并放下元件。按键和 Type-C 必须保留项目库封装。建议先放 J1 和 AE1，再定排针、板框及 U1。
3. J1 接口朝上，元件面朝自己，两侧从 USB 端数起。建议排针排距 15.24 mm，针距 2.54 mm。J2、J3 采用标准通孔排针，若改半孔须另按板厂工艺调整。
4. 板厂叠层确认后再算阻抗。建议 L2 为完整地平面（天线净空除外），射频走线 50 Ω，USB 差分 90 Ω。完成后重新运行 DRC。

| 针号 | J2 左排 | J3 右排 |
|---|---|---|
| 1 | VBUS / 5 V | IO5 |
| 2 | GND | IO6 |
| 3 | 3V3 | IO7 |
| 4 | IO4 | IO8 |
| 5 | IO3 | IO9 / BOOT |
| 6 | IO2 | IO10 |
| 7 | IO1 | IO20 / RXD0 |
| 8 | IO0 | IO21 / TXD0 |

## 装配要点

- [BOM.csv](BOM.csv) 中 EPD 表示原网表已有的料号，New 表示新增规格。39 个位号中 21 个沿用旧料号，实际余量未核对。默认不装 C16、C17、D1、R10。空料号由打样时选配。
- J1 的 VBUS 与 J2.1 直连，无电源切换或防倒灌。USB 和排针 5 V 只能选一路供电。GPIO 为 3.3 V。U2 为固定 3.3 V 版，2、5 脚悬空，裸焊盘接地。U1 的 33 脚可靠接地并布散热地孔。
- SW1 复位，SW2 下载。按住 BOOT，按下并释放 RESET，再松开 BOOT。IO2、IO8、IO9 是启动配置脚，外设不得破坏启动电平。GPIO18 为 D−，GPIO19 为 D+。USB 串阻 R3、R4 靠近 U1。
- 晶振 1、3 脚是信号，2、4 脚接地。C6、C7 沿用 10 pF，L1 为 24 nH 起调值，打样需验证频偏和起振。
- C14、L2、C15 为芯片端 0201 匹配网络，靠近 U1 引脚 1。1.5 pF / 2.7 nH / 1.5 pF 为首版试值。天线端 R9 先装 0 Ω，C16、C17 留空。AE1 的 1 脚馈电，2 脚不接地。按天线厂商布局保留各层净空，封装庭院不代表天线净空。实际射频性能需在成板及外壳环境下调试。
- 默认铜间距 0.16 mm，适应 0201 焊盘，孔铜间距沿用 KiCad 默认值。批量生产前核实板厂能力，手焊长焊盘如需钢网印刷请单独复核锡膏开窗。

## 项目库和来源

- 主控、晶振、排针、常规无源件和 LED 直接引用 KiCad 官方库。U1 采用 MCU_Espressif 的 ESP32-C3，实装 FH4。官方库需安装符号、封装和 3D 模型。
- J1 基于 KiCad 10.0.9 官方 Connector_USB 中的 USB_C_Receptacle_G-Switch_GT-USB-7010ASV，按 [KiCad 库许可](https://www.kicad.org/libraries/license/) 保留 CC BY-SA 4.0 及其例外。项目派生版将尾端焊盘由 1.24 延长至 2.00 mm，最外两组地焊盘再向板内移 0.10 mm 避开定位孔。保留原孔、外壳槽、接点横向位置，更新庭院并配套 C2988369 STEP。
- [TS3425BA C2681476](https://xonstorage.z8.web.core.windows.net/pdf/shou_ts3425ba_apr22_xonlink.pdf#page=4) 两颗按键按第 4 页推荐焊盘修订，单焊盘 1.05 × 0.65 mm，中心距 4.15 × 2.15 mm。1/2 同组，3/4 同组。
- [BCT2057ELT33-TR C2924396](https://www.broadchip.com/Public/Uploads/uploadfile/files/20240724/BCT2057.pdf) 与 [ANT3216LL00R2400A C293767](https://www.lcsc.com/product-detail/C293767.html) 沿用原项目的型号。项目库中的专用符号、封装和 STEP 源自立创 EasyEDA，经 easyeda2kicad 转换，修订引脚电气类型、丝印、封装庭院和模型路径。天线使用 KiCad 标准 Device:Antenna_Chip 符号。
- [乐鑫硬件设计指南](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c3/schematic-checklist.html) · [CSI 单板配路由器示例](https://github.com/espressif/esp-csi/tree/master/examples/get-started/csi_recv_router)
