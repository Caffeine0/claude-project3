# OneNET MQTT 数据协议分析

## 我们的选择：onejson 协议

**结论**：本项目采用 **onejson 协议**

**理由**：
1. **参考项目验证**：两个标准库参考项目（项目1 张继瑞、项目2 zh）都使用 onejson，已经验证可运行
2. **代码可直接复用**：`onenet.c` 中的 `OneNet_RevPro()` 已有完整的 cJSON 解析逻辑，包括 LED 控制、命令响应
3. **结构完整**：onejson 包含 `id`、`version` 字段，适合后续扩展（OTA 升级、命令追踪）
4. **cJSON 已准备**：项目1 有现成的 cJSON.c/h，可直接移植
5. **功能全面**：支持数据上传 + 命令下发 + 命令回复的完整流程

## onejson 协议详解

### 上传数据（设备 → OneNET）

```
Topic: $sys/{product_id}/{device_name}/thing/property/post
Payload: {"id":"123","version":"1.0","params":{"LED":{"value":1},"temp":{"value":25}}}
```

### 命令下发（OneNET → 设备）

```
Topic: $sys/{product_id}/{device_name}/thing/property/set
Payload: {"params":{"LED":{"value":0}}}
```

### 命令回复（设备 → OneNET）

```
Topic: $crsp/{cmdid}
Payload: (原命令的响应内容)
```

## 参考项目实现

#### 参考项目 1：STM32-oneNET-OTA（张继瑞）

- **MQTT 协议栈**：`MqttKit.c/h` — 手动组包/解包
- **数据上传**：`OneNet_Publish(topic, msg)` — 直接发送 JSON 字符串
- **命令解析**：`OneNet_RevPro()` — 用 cJSON 解析 `{"params":{"LED":true}}`，根据 LED 值控制 GPIO
- **命令回复**：`MQTT_PacketCmdResp(cmdid, req)` — `$crsp/{cmdid}` 格式
- **连接**：`OneNet_DevLink()` — 组包 CONNECT 包，处理 ConnAck

#### 参考项目 2：iot_web_onenet（zh）

- **MQTT 协议栈**：`MqttKit.c/h` — 与项目1 完全一致
- **数据上传**：`OneNet_SendData()` — sprintf 拼接 onejson payload
- **命令解析**：`OneNet_RevPro()` — 简化版 cJSON 解析
- **连接**：`OneNet_DevLink()` — 先关闭旧 TCP，再建连接

## 我们的实现方案

### 数据结构（移植自参考项目1）

```c
// LED 控制 payload
// 上传: {"id":"1","version":"1.0","params":{"LED":{"value":1}}}
// 命令: {"params":{"LED":{"value":0}}}
```

### 关键函数（从参考项目1 移植）

| 函数 | 来源 | 作用 |
|------|------|------|
| `OneNet_DevLink()` | 项目1/2 | MQTT 连接（组包 CONNECT + 解析 ConnAck） |
| `OneNet_Publish()` | 项目1 | 发送 JSON payload |
| `OneNet_RevPro()` | 项目1 | 解析平台下发的命令，控制 LED |
| `MQTT_PacketConnect()` | MqttKit | CONNECT 包组包 |
| `MQTT_PacketPublish()` | MqttKit | PUBLISH 包组包 |
| `MQTT_UnPacketRecv()` | MqttKit | 解析收到的数据包类型 |
| `cJSON_Parse()` | cJSON库 | 解析 JSON 字符串 |
| `esp8266.c` | 项目1/2 | ESP8266 AT 指令驱动 |
