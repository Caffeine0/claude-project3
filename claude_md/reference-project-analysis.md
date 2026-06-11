# 参考项目分析

## 一、参考项目概况

| 项目 | 目录 | 作者/来源 | 功能定位 |
|------|------|----------|---------|
| STM32-oneNET-OTA | `参考项目/STM32-oneNET-OTA-main` | 张继瑞 | OneNET 物联网 + OTA 固件升级 |
| iot_web_onenet | `参考项目/iot_web_onenet-main` | zh | 传感器采集 + OneNET 云平台 + OLED 显示 |
| stm32-onenet (HAL 版) | `参考项目/stm32-onenet-main` | — | OneNET 云平台数据上传（简化版） |
| 江协科技 | `参考资料/b站江协科技` | b站"江协科技" | STM32 全套基础例程（代码风格参考） |

## 二、工程结构对比

### 2.1 STM32-oneNET-OTA（张继瑞）— 标准库 + 手动 MQTT 协议栈

```
STM32-oneNET-OTA-main/
├── APP/                     ← 高层应用（DHT11、OLED）
├── BSP/                     ← 板级支持包（驱动层）
│   ├── bsp_adc.c/h          ← ADC
│   ├── bsp_Alarm.c/h        ← 报警器
│   ├── bsp_delay.c/h        ← 延时
│   ├── bsp_key.c/h          ← 按键
│   ├── bsp_led.c/h          ← LED
│   ├── bsp_spi_flash.c/h    ← W25Q64
│   ├── bsp_timer.c/h        ← 定时器
│   └── bsp_usart.c/h        ← 串口
├── Bootloader/              ← OTA Bootloader（独立工程）
├── Libraries/               ← CMSIS + 标准库 FWlib
├── Main/                    ← 用户代码（main.c + 中断）
├── Onenet/                  ← OneNET 协议层（核心）
│   ├── MqttKit.c/h          ← MQTT 协议栈（手动组包/解包）
│   ├── onenet.c/h           ← OneNET 数据交互接口
│   ├── esp8266.c/h          ← ESP8266 AT 指令驱动
│   ├── esp8266_ota.c/h      ← ESP8266 OTA
│   ├── ota_tcp.c/h          ← OTA TCP 传输
│   ├── cJSON.c/h            ← JSON 解析
│   └── Common.h             ← 类型定义
└── Doc/                     ← 文档
```

**特点**：
- 分层清晰：`APP（应用层）→ BSP（驱动层）→ Onenet（协议层）`
- 包含完整 OTA 功能（Bootloader + App 双分区）
- 使用 cJSON 解析 JSON
- `BSP/` 命名规范，驱动职责单一
- 使用 `Common.h` 做类型定义（`uint1` = `_Bool`）

### 2.2 iot_web_onenet（zh）— 标准库 + 手动 MQTT 协议栈

```
iot_web_onenet-main/
├── Hardware/                ← 硬件驱动层
│   ├── ESP8266.c/h          ← WiFi（增强版：双缓冲、AT 封装）
│   ├── LED.c/h              ← LED
│   ├── Buzzer.c/h           ← 蜂鸣器
│   ├── Key.c/h              ← 按键
│   ├── OLED.c/h             ← OLED 显示
│   ├── DHT11.c/h            ← 温湿度
│   ├── BH1750.c/h           ← 光照
│   ├── MQ2.c/h              ← 烟雾
│   ├── LightSensor.c/h      ← 光敏
│   ├── Timer.c/h            ← 定时器
│   └── UART.c/h             ← 串口
├── Library/                 ← CMSIS + 标准库
├── Start/                   ← CMSIS 核心
├── System/                  ← 底层（Delay）
└── User/                    ← 用户代码
    ├── main_onenet.c        ← 主程序
    ├── onenet.c/h           ← OneNET 协议
    ├── MqttKit.c/h          ← MQTT 协议栈
    ├── config.h             ← 统一配置文件
    └── main_wifi_*.c        ← 各种 WiFi 测试例程
```

**特点**：
- `Hardware/` 替代 `BSP/`，功能等价
- 双缓冲区设计（`esp8266_rx_buf` + `esp8266_buf`）
- `config.h` 集中管理配置，非常清晰
- 后台非阻塞连接状态机
- 传感器数据结构 + 变化检测上报

### 2.3 stm32-onenet（HAL 版）— HAL 库 + ESP8266 AT MQTT

```
stm32-onenet-main/stm32-onenet-main/
├── MQTT_DHT11_OLED/MQTT_DHT11_OLED/
│   ├── Core/
│   │   ├── Src/
│   │   │   ├── main.c             ← 主程序
│   │   │   ├── esp8266.c/h        ← ESP8266 AT MQTT 驱动
│   │   │   ├── usart.c/h          ← 串口（USART1调试 + USART2 ESP8266）
│   │   │   ├── iic.c/h            ← I2C1（PB6/PB7，OLED）
│   │   │   ├── oled.c/h           ← OLED 显示驱动
│   │   │   ├── dht11.c/h          ← DHT11 传感器
│   │   │   └── bsp_fonts.h        ← OLED 字体
│   │   └── Inc/
│   └── Drivers/                   ← STM32 HAL 驱动
└── MQTT_DHT11单串口收发代码/      ← 无 OLED 的简化版
```

**特点**：
- **HAL 库**（不是标准外设库），CubeMX 风格生成代码
- ESP8266 使用 **AT+MQTT 系列指令**，不手动组包 MQTT
- USART1 调试（PA9/PA10），USART2 接 ESP8266（PA2/PA3）
- I2C1 接 OLED（PB6/PB7，400kHz 高速）
- 单串口方案（ESP8266 收发用同一个 USART）
- 数据协议：onejson 格式

### 2.4 江协科技代码风格

```
STM32Project-有注释版/
├── <例程目录>/
│   ├── User/                ← main.c + 中断
│   ├── Library/             ← 标准库完整
│   ├── Start/               ← CMSIS
│   └── System/              ← Delay
```

**代码风格**：
- 注释详细：块注释说明目的，行尾注释说明"为什么"
- 初始化模板统一：开时钟 → 定义结构体 → 配置参数 → 调用初始化
- GPIO 操作优先用 `GPIO_ResetBits/SetBits`，不推荐强制转换
- 串口接收：江协用单字节标志位，我们项目需改为环形缓冲区
- 注释风格：中文为主，简洁明了

## 三、技术栈对比

| 维度 | 项目1 (OTA) | 项目2 (iot_web) | 项目3 (HAL版) | 我们的选择 |
|------|-----------|---------------|-------------|----------|
| **库类型** | StdPeriph V3.5 | StdPeriph V3.5 | HAL | **StdPeriph V3.5** ✅ |
| **编译器** | Keil MDK | Keil MDK | Keil MDK | **Keil MDK** ✅ |
| **MQTT 实现** | 手动组包 | 手动组包 | AT+MQTT 指令 | **待定** |
| **串口方案** | USART2 双串口 | USART1 单串口 | USART2 单串口 | **待定** |
| **JSON 解析** | cJSON | sprintf 拼接 | sprintf 拼接 | **待定** |
| **ESP8266 通信** | 手动 AT + TCP | 手动 AT + TCP | AT+MQTT 系列 | **待定** |

## 四、MQTT 协议栈复用

### 项目 1 和 2（标准库版）— 手动 MQTT 协议栈

两个参考项目的 MQTT 协议栈 **完全一致**（同一作者），可直接复用：

| 文件 | 功能 | 是否可复用 |
|------|------|----------|
| `MqttKit.c/h` | MQTT 协议组包/解包 | ✅ 全部 |
| `onenet.c/h` | OneNET 数据交互接口 | ✅ 修改配置后 |
| `cJSON.c/h` | JSON 解析 | 可选 |
| `esp8266.c/h` | ESP8266 AT 指令驱动 | ✅ 修改串口后 |
| `Common.h` | 类型定义 | ✅ 全部 |

**手动组包方式**：直接在 STM32 中构造 MQTT 协议帧字节，通过 ESP8266 TCP 发送。
- 优点：ESP8266 只需要普通 TCP 透传（AT+CIPSEND）
- 缺点：需要 cJSON 解析、需要手动维护协议栈

### 项目 3（HAL 版）— AT+MQTT 指令方式

ESP8266 内置 MQTT 客户端，直接使用 AT+MQTTPUB 系列指令：

```
AT+MQTTUSERCFG=0,1,"client_id","user","pass",0,0,""     // 配置
AT+MQTTCONN=0,"broker",1883,1                                                          // 连接
AT+MQTTPUBRAW=0,"topic",len,0,0                                                       // 发布
```

**手动组包 vs AT+MQTT 对比**：

| 维度 | 手动组包 | AT+MQTT 指令 |
|------|---------|-------------|
| **ESP8266 固件** | 需要普通 TCP 固件 | 需要 AT+MQTT 增强固件 |
| **STM32 代码量** | 较大（协议栈 + cJSON） | 较小（仅拼接 JSON） |
| **Flash 占用** | 较大（~30KB+） | 较小（~10KB） |
| **稳定性** | 取决于协议栈实现 | 取决于 ESP8266 固件 |
| **适用场景** | 需要双向通信（命令下发） | 单向数据上传为主 |

## 五、江协科技对我们的参考价值

| 我们的需求 | 江协参考例程 | 说明 |
|----------|------------|------|
| USART 串口驱动 | `9-1 串口发送` + `9-2 串口接收+中断` | 需改为环形缓冲区 |
| LED 驱动 | `3-1 LED 闪烁` + `3-2 流水灯` | 基础 GPIO |
| 按键驱动 | `3-4 按键控制 LED` | EXTI 参考 |
| ESP8266 AT | 依赖 USART 成功后 | 先跑通串口 |
| OLED 显示（可选） | `4-1 OLED 显示屏` | I2C 参考 |
| I2C 传感器 | `10-2 硬件I2C读MPU6050` | 硬件 I2C |
| SPI Flash | `11-2 硬件SPI读W25Q64` | 霸道板板载 W25Q64 |

## 六、霸道板引脚对照

详见 [C8T6-ZET6-引脚差异对照.md](../参考资料/资料分析/C8T6-ZET6-引脚差异对照.md)

关键差异：
- LED：C8T6 → PB5（1个）；霸道板 → PA11/PA12/PB5（3个）
- 按键：C8T6 → PA1/PA2/PA3/PA0；霸道板 → PB0/PB1/PA8/PA0
- ESP8266：USART3 (PB10/PB11) ✅ 默认相同
- 串口选择：
  - **项目1/3 用 USART2**（PA2/PA3）接 ESP8266 + USART1 调试
  - **项目2 用 USART1**（PA9/PA10）接 ESP8266（单串口方案）
  - **霸道板板载 ESP8266 在 USART3**（PB10/PB11）
