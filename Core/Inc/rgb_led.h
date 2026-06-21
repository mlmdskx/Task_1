#ifndef __RGB_LED_H
#define __RGB_LED_H

#include "main.h"
#include "tim.h"

// RGB状态枚举
typedef enum {
    RGB_OFF = 0,      // 关闭
    RGB_GREEN_ON,     // 绿灯常亮
    RGB_RED_ON,       // 红灯常亮
    RGB_GREEN_BREATH, // 绿灯呼吸
    RGB_BLUE_ON,      // 蓝灯常亮（备用）
    RGB_STATE_MAX
} RGB_State_t;

// RGB初始化
void RGB_Init(void);

// 设置RGB状态
void RGB_SetState(RGB_State_t state);

// 呼吸灯处理（需要在主循环或定时器中周期性调用）
void RGB_Breath_Handler(void);

// 设置RGB三色亮度（0-1000）
void RGB_SetColor(uint16_t r, uint16_t g, uint16_t b);

#endif /* __RGB_LED_H */