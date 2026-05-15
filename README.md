# STM32F407 FreeRTOS 信号量与队列实验

基于 STM32F407 开发板的 FreeRTOS 实时操作系统实验项目，展示了信号量
（Semaphore）和队列（Queue）的使用方法。

## 项目特性

- **FreeRTOS 实时操作系统**：使用官方 FreeRTOS 内核
- **多任务调度**：包含多个任务协同工作
- **进程间通信**：
  - 二值信号量（Binary Semaphore）用于任务同步
  - 队列（Queue）用于任务间数据传递
- **硬件驱动**：LED、蜂鸣器、按键、OLED、DHT11 温湿度传感器

## 硬件平台

- **MCU**: STM32F407ZET6
- **开发环境**: Keil MDK 5

## 项目结构

```
├── AGREEMENT/          # 通信协议相关
│   ├── ONEWIREBUS.c/h  # 单总线驱动（DHT11）
│   └── USART.c/h       # 串口驱动
├── FREERTOS/           # FreeRTOS 内核源码
│   ├── include/        # 头文件
│   ├── portable/       # 移植层
│   └── *.c             # 内核源文件
├── HARDWARE/           # 硬件驱动
│   ├── BEEP.c/h        # 蜂鸣器
│   ├── EXTI.c/h        # 外部中断
│   ├── KEY.c/h         # 按键
│   ├── LED.c/h         # LED
│   └── oled.c/h        # OLED显示
├── SYSTEM/             # 系统基础
│   ├── delay.c/h       # 延时函数
│   └── sys.c/h         # 系统配置
├── USER/               # 用户应用
│   └── main.c          # 主程序入口
└── STM32F407FreeRTOS.uvprojx  # Keil工程文件


## 任务列表

| 任务名称 | 优先级 | 功能描述 |
|---------|--------|---------|
| START_task | 12 | 初始化任务，创建其他任务 |
| DHT11_task | 11 | DHT11温湿度采集，发送数据到队列 |
| KEY_task | 10 | 按键检测，控制LED任务启停 |
| OLED_task | 10 | 从队列接收数据，显示温湿度 |
| LED_task | 8 | LED闪烁任务 |
| BEEP_task | 8 | 蜂鸣器任务 |

## 功能说明

### 信号量机制
- 使用二值信号量 `BINARY_xsemaphore` 同步 LED_task 和 BEEP_task
- 两个任务互斥访问共享资源

### 队列机制
- DHT11_task 将温湿度数据发送到队列 `QUEUE_handler`
- OLED_task 从队列接收数据并显示
- 按键可删除队列，停止数据显示

### 按键功能
- KEY1: 挂起 LED 任务
- KEY2: 恢复 LED 任务
- KEY3: 删除队列

## 编译运行

1. 使用 Keil MDK 5 打开 `STM32F407FreeRTOS.uvprojx`
2. 编译项目
3. 下载到 STM32F407 开发板
4. 打开串口调试助手（波特率 115200）查看输出

## 许可证

本项目仅供学习参考使用。
