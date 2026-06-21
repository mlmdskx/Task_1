#ifndef __KEY_H
#define __KEY_H

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

// 按键状态定义
#define KEY_PRESSED     0
#define KEY_RELEASED    1

// 按键事件定义
typedef enum {
    KEY_EVENT_NONE = 0,
    KEY_EVENT_SHORT_PRESS,   // 短按
    KEY_EVENT_LONG_PRESS,    // 长按
    KEY_EVENT_LONG_RELEASE   // 长按释放
} Key_Event_t;

// 按键ID定义
typedef enum {
    KEY1 = 0,
    KEY2,
    KEY_NUM
} Key_ID_t;

// 按键初始化
void Key_Init(void);

// 按键扫描（需要在主循环中周期性调用，建议10ms调用一次）
void Key_Scan(void);

// 获取按键事件（读取后清除）
Key_Event_t Key_GetEvent(Key_ID_t key_id);

#ifdef __cplusplus
}
#endif

#endif /* __KEY_H */