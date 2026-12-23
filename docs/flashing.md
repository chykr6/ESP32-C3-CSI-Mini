# 烧录与串口观察

以下操作供样板完成后使用。仅编译无需连接设备，见[快速入门](../README.md#快速入门)。

1. 断开排针上的外部 5 V，使用支持数据传输的 USB-C 线连接 J1。
2. 在 Windows 设备管理器确认 USB Serial/JTAG 端口。将下方 COM5 替换为实际端口。
3. 从已激活 ESP-IDF 6.0.2 的仓库根目录执行。两个示例分别烧录，后写入的应用会替换前一个。

```powershell
$env:IDF_TARGET = 'esp32c3'
idf.py -C examples/02-button -p COM5 flash monitor
```

预期启动时打印 BOOT 状态，之后按下和松开 SW2 分别打印 pressed 和 released。两次采样间隔 30 ms，用于按键消抖。SW1 会复位芯片。按 Ctrl+] 退出监视器。

测试 Blink 时将目录换成 `examples/01-blink`。预期日志交替显示 D1 on/off，实际发光需安装 D1 和 R10。

若无法自动进入下载模式，保持 GPIO8 为高，按住 BOOT，按下再释放 RESET，最后松开 BOOT。检查端口是否变化，再重试。手动下载后如未自动运行，松开 BOOT 并按一次 RESET。
