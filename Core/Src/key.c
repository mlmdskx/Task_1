#include "key.h"

// 消抖时间（ms）
#define KEY_DEBOUNCE_TIME     20
// 长按判定时间（ms）
#define KEY_LONG_PRESS_TIME   1000

// 按键状态结构体
typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
    uint8_t last_state;       // 上次稳定状态
    uint8_t current_state;    // 当前状态
    uint32_t debounce_tick;   // 消抖计时
    uint32_t press_tick;      // 按下时间
    uint8_t is_pressed;       // 是否已按下
    uint8_t long_press_triggered; // 本次按下是否已触发过长按
    Key_Event_t event;        // 按键事件
} Key_t;

static Key_t keys[KEY_NUM];

void Key_Init(void)
{
    keys[KEY1].port = GPIOB;
    keys[KEY1].pin = GPIO_PIN_12;
    keys[KEY1].last_state = KEY_RELEASED;
    keys[KEY1].current_state = KEY_RELEASED;
    keys[KEY1].event = KEY_EVENT_NONE;
    keys[KEY1].is_pressed = 0;
    keys[KEY1].long_press_triggered = 0;

    keys[KEY2].port = GPIOB;
    keys[KEY2].pin = GPIO_PIN_13;
    keys[KEY2].last_state = KEY_RELEASED;
    keys[KEY2].current_state = KEY_RELEASED;
    keys[KEY2].event = KEY_EVENT_NONE;
    keys[KEY2].is_pressed = 0;
    keys[KEY2].long_press_triggered = 0;
}

void Key_Scan(void)
{
    uint32_t now = HAL_GetTick();

    for (int i = 0; i < KEY_NUM; i++) {
        // 读取当前IO状态
        keys[i].current_state = HAL_GPIO_ReadPin(keys[i].port, keys[i].pin);

        // 状态变化，启动消抖
        if (keys[i].current_state != keys[i].last_state) {
            keys[i].debounce_tick = now;
            keys[i].last_state = keys[i].current_state;
        }

        // 消抖时间到，确认状态
        if (now - keys[i].debounce_tick >= KEY_DEBOUNCE_TIME) {
            // 按下（低电平，因为上拉）
            if (keys[i].current_state == KEY_PRESSED && !keys[i].is_pressed) {
                keys[i].is_pressed = 1;
                keys[i].press_tick = now;
            }
            // 释放
            else if (keys[i].current_state == KEY_RELEASED && keys[i].is_pressed) {
                keys[i].is_pressed = 0;
                keys[i].long_press_triggered = 0;  // 重置长按触发标志
                // 判断是短按还是长按释放
                if (now - keys[i].press_tick >= KEY_LONG_PRESS_TIME) {
                    keys[i].event = KEY_EVENT_LONG_RELEASE;
                } else {
                    keys[i].event = KEY_EVENT_SHORT_PRESS;
                }
            }
        }

        // 长按检测（按下持续超过阈值，且本次按下未触发过）
        if (keys[i].is_pressed && !keys[i].long_press_triggered
            && (now - keys[i].press_tick >= KEY_LONG_PRESS_TIME)) {
            keys[i].event = KEY_EVENT_LONG_PRESS;
            keys[i].long_press_triggered = 1;
        }
    }
}

Key_Event_t Key_GetEvent(Key_ID_t key_id)
{
    Key_Event_t event = keys[key_id].event;
    keys[key_id].event = KEY_EVENT_NONE;  // 读取后清除
    return event;
}