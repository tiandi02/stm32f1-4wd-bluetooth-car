# STM32F1 四驱蓝牙小车 (STM32F1 4WD Bluetooth Car)

基于 STM32F103C8T6 的四驱蓝牙遥控小车，支持 PWM 调速和 UART 指令控制。

## 硬件配置

- **主控芯片**: STM32F103C8T6 (Cortex-M3, 64KB Flash, 20KB RAM)
- **电机驱动**: 2x TB6612 双 H 桥驱动（4 路电机）
- **通信方式**: UART1 (PA9/PA10) 9600bps
- **PWM 通道**:
  - TIM2 CH4 (PA3) — 前左电机
  - TIM3 CH3 (PB0) — 前右电机
  - TIM3 CH2 (PA7) — 后左电机
  - TIM4 CH3 (PB8) — 后右电机

## 蓝牙控制指令

| 按键 | 动作     |
|------|----------|
| `W`  | 前进     |
| `S`  | 后退     |
| `A`  | 左转     |
| `D`  | 右转     |
| `空格`/`X` | 停止 |

## 开发环境

- STM32CubeIDE + STM32Cube FW_F1 V1.8.7
- Toolchain: GCC (arm-none-eabi-)

---

## 原创声明

> **原创作者**: 石河子大学软工 NIIT 江锋
>
> **优化完善**: 本项目在原作基础上进行了代码优化和问题修复，详见 commit 记录。

---

## 许可

本项目仅用于学习交流，保留原作者版权。
