#ifndef __BUZZER_H
#define __BUZZER_H

#include "main.h"
#include "tim.h"

// 蜂鸣器状态枚举
typedef enum {
    BUZZER_OFF = 0,       // 静默
    BUZZER_ON,            // 持续鸣响
    BUZZER_INTERMITTENT,  // 间断鸣响
    BUZZER_STATE_MAX
} Buzzer_State_t;

// 蜂鸣器初始化
void Buzzer_Init(void);

// 设置蜂鸣器状态
void Buzzer_SetState(Buzzer_State_t state);

// 间断鸣响处理（需要在主循环中周期性调用）
void Buzzer_Handler(void);

// 蜂鸣器响指定时长（ms）
void Buzzer_Beep(uint32_t duration_ms);

#endif /* __BUZZER_H */