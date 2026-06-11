# CLAUDE.md — STM32 + ESP8266 + OneNET 物联网项目

## 项目概述

STM32F103（霸道板V1 ZET6）+ ESP8266 +  中国移动OneNET(https://open.iot.10086.cn/)，使用 MQTT 协议。
目标：先实现 OneNET 远程控制 LED 状态。

## 工程结构

- `User/` — main.c + 中断服务函数
- `System/` — 底层驱动（Delay、sys）
- `Libraries/` — CMSIS + STM32 标准外设库 V3.5.0
- `Project/` — Keil MDK 工程文件

## 工作规则（必须遵守）

1. **文件存放**：只能写项目级 md 且存放在 `项目根目录\claude_md\你要写的md文件`。如果项目级 md 超过一个，就必须有一个 md 来统计和简述该项目下所有 md。全局 md 或全局 memory 需征得我同意才能写。
2. **分层结构**：`CLAUDE.md` 只写最关键的信息。其余详细内容都写在 `claude_md/` 下的文件中。平时只看最重要的 `CLAUDE.md`，需要时再去查 `claude_md/` 及其他文件，减少上下文过长。
3. **参考优先**：参考项目或参考资料都是别人运行过的。如果有本项目所需的 bsp 或功能代码，优先使用参考项目或参考文档里的。如果使用了报错，先综合各方面思考解决，多方面且多次尝试都不能解决再告诉我，不要用我的想法。这样可以提高效率，避免重复造轮子。
4. **读取范围**：当前项目是 `"F:\StudyMaterial\SCUJJC\course\graduationproject\QRS\project\project3"`，但可以读取 `"F:\StudyMaterial\SCUJJC\course\graduationproject\QRS\project\参考项目"` 和 `"F:\StudyMaterial\SCUJJC\course\graduationproject\QRS\project\参考资料"` 来作为参考，**不能修改其他 project 的文件**。
5. **自主解决**：项目中有问题先自己解决——自己去查参考项目、参考资料，以及自己去网络上查询。实在不知道后才问我。**不要猜一个答案**，有风险或非常不确定的就问我！

## 技术栈

- **MCU**：STM32F103C8T6（C8T6 芯片，霸道板 V1 ZET6 硬件）
- **外设库**：STM32 StdPeriph V3.5.0（标准外设库）
- **CMSIS**：Cortex-M3 Core + Startup
- **编译器**：Keil MDK-ARM (ARMCC)
- **WiFi**：ESP8266 AT 指令集（TCP 透传模式，手动组包 MQTT）
- **协议**：MQTT v3.1.1（手动组包/解包，TCP 透传）
- **云平台**：华为云 OneNET
- **数据协议**：数据流(dp)，JSON payload：`{"params":{"key":value}}`
- **代码风格**：江协科技风格

## 编码规范

- 优先参照 **江协科技** 代码风格（注释详细、初始化模板统一）
- 参考项目代码可复用，但代码风格向江协科技靠拢,bsp模块可以直接复用优先确保可用性
- GPIO 操作优先用 `GPIO_ResetBits/SetBits`

## 详细文档

参见 `claude_md/` 目录：

- [onenet-protocol-analysis.md](claude_md/onenet-protocol-analysis.md) — OneNET 协议分析
- [reference-project-analysis.md](claude_md/reference-project-analysis.md) — 参考项目对比

## 参考资料

- `参考项目/` — 两个可运行的 OneNET 项目
- `参考资料/` — 江协科技例程 + 引脚差异对照

## 排除项

- 排除 HAL 库方案（参考项目 stm32-onenet-main 使用 HAL + AT+MQTT，与本项目的 StdPeriph + 手动 MQTT 不匹配）

