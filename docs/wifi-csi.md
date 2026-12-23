# Wi-Fi CSI 运动检测计划

目标是判断一段时间内是否有运动。当前没有采集数据，也没有可报告的检测距离、准确率或延迟。

1. **确认链路**。参考乐鑫 [csi_recv_router](https://github.com/espressif/esp-csi/tree/master/examples/get-started/csi_recv_router)，固定开发板和路由器位置，记录信道、包速率及丢包情况。
2. **建立基线**。采集空房、静坐和走动三个场景，为每段数据标注时间和场景。先比较子载波幅度随时间的变化，再选择检测方法。
3. **独立验证**。用不同时间和摆放位置的数据评估误报、漏报及触发延迟，检查网络流量变化带来的影响。

计划将采集和处理放入 `components/csi`，用 `examples/05-csi-receiver` 验证最小链路，正式应用放入 `firmware/wifi-csi`。记录器和查看器归入 `tools/`。出厂检测单独放入 `firmware/factory`，与运动检测分开构建。
