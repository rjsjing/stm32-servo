# CLAUDE.md — STM32F103C8T6 舵机控制 (PWM)

## 技术栈

- **MCU**: STM32F103C8T6（Cortex-M3, 64KB Flash, 20KB SRAM, 72MHz）
- **库**: ST 标准外设库 v3.5.0
- **构建工具**: Keil MDK uVision5 + EIDE (VSCode 插件 `cl.eide`)
- **调试器**: ST-Link (SWD)

## 目录结构

```
├── Start/           CMSIS 启动 + system_stm32f10x
├── Library/         ST 标准外设库 v3.5.0
├── System/          Delay.c/h — SysTick 延时
├── Hardwera/        自定义硬件驱动
│   ├── Servo.c/h    ← 舵机角度控制 (PA1, TIM2 CH2)
│   ├── PWM.c/h      ← TIM2 PWM 底层驱动
│   ├── Key.c/h      ← 按键驱动
│   └── OLED.c/h     ← OLED 显示驱动
├── User/            main.c, stm32f10x_conf.h, stm32f10x_it.c/h
└── build/Objects/Listings/
```

## 硬件引脚映射

| 引脚 | 功能 | 连接目标 |
|------|------|----------|
| PA1 | TIM2_CH2 AF PP | 舵机信号线 |
| PB1 | GPIO In IPU | 按键1 |
| PB11 | GPIO In IPU | 按键2 |
| PB5 | GPIO Out OD | OLED SCL |
| PB6 | GPIO Out OD | OLED SDA |

## 驱动模块

### PWM (Hardwera/PWM.c/h)
- `PWM_Init()` — TIM2 CH1/CH2 PWM, 频率 1kHz (ARR=999, PSC=71)
- `PWM_SetCompare1/2(Compare)` — 设置 CCR 值 (0~999)

### Servo (Hardwera/Servo.c/h)
- `Servo_Init()` — 初始化 PWM
- `Servo_SetAngle(Angle)` — 0~180° 角度控制
  - 脉宽: 0.5ms (0°) ~ 2.5ms (180°)
  - CCR = Angle/180 * 2000 + 500

## 功能说明

按键1 每次按下角度+30° (0→30→60→...→180→0)，OLED 实时显示当前角度。PWM 频率 1kHz，通过改变 CCR 值调节舵机位置。

## 编码规范
- 函数命名: `模块名_操作()`
- 编码: UTF-8，注释用中文

## Git 规范
```
main              ← 稳定分支
提交: feat:/fix:/docs: 格式
```

## 构建命令
```
Keil:  打开 Project.uvprojx → F7 编译 → F8 烧录
EIDE:  Ctrl+Shift+P → "EIDE: Build"
```

## 注意事项
- `USE_STDPERIPH_DRIVER` + `STM32F10X_MD` 必须定义
- 启动文件 `startup_stm32f10x_md.s`
- 舵机脉宽范围 0.5~2.5ms，周期 1ms (1kHz)
