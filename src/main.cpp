// 引入Arduino核心库，提供pinMode、digitalWrite、delay、bitRead等函数
#include <Arduino.h>
// 引入固定宽度整数类型定义，解决uint8_t/uint16_t未定义问题
#include <cstdint>

// 定义ULN2003驱动板四个输入对应的ESP32引脚
#define IN1 23
#define IN2 22
#define IN3 21
#define IN4 19

// 四相八拍正转时序表
uint8_t step_forward[8] = {
    0b0001,
    0b0011,
    0b0010,
    0b0110,
    0b0100,
    0b1100,
    0b1000,
    0b1001
};

// 四相八拍反转时序表（正转时序逆序）
uint8_t step_backward[8] = {
    0b1001,
    0b1000,
    0b1100,
    0b0100,
    0b0110,
    0b0010,
    0b0011,
    0b0001
};

// 根据时序数据设置四个引脚电平
void setStep(uint8_t dat) {
    digitalWrite(IN1, bitRead(dat, 0));
    digitalWrite(IN2, bitRead(dat, 1));
    digitalWrite(IN3, bitRead(dat, 2));
    digitalWrite(IN4, bitRead(dat, 3));
}

// 电机转动控制函数
// dir=1正转，dir=0反转；steps转动步数；delay_ms每步延时（控制转速）
void runMotor(uint8_t dir, uint16_t steps, uint16_t delay_ms = 5) {
    uint16_t cnt = 0;
    uint8_t idx = 0;
    while (cnt < steps) {
        if (dir == 1) {
            setStep(step_forward[idx]);
        } else {
            setStep(step_backward[idx]);
        }
        idx = (idx + 1) % 8;
        cnt++;
        delay(delay_ms);
    }
    setStep(0); // 转动结束后拉低所有引脚，减少发热耗电
}

// 初始化：把4个引脚全部设为输出模式
void setup() {
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
}

// 主循环：正转1圈→停顿→反转1圈循环
void loop() {
    runMotor(1, 2048, 8);  // 正转一圈（28BYJ-48一整圈需要2048步）
    delay(800);             // 停顿800ms
    runMotor(0, 2048, 8);  // 反转一圈
    delay(800);             // 停顿800ms
}