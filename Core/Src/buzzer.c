#include "buzzer.h"

static Buzzer_State_t current_state = BUZZER_OFF;
static uint32_t last_toggle_tick = 0;
static uint8_t is_beeping = 0;

#define INTERMITTENT_ON_MS     200   // 间断鸣响-响的时间
#define INTERMITTENT_OFF_MS    300   // 间断鸣响-停的时间

// 蜂鸣器PWM占空比（音量，0-999）
#define BUZZER_VOLUME          500

void Buzzer_Init(void)
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    Buzzer_SetState(BUZZER_OFF);
}

static void Buzzer_On(void)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, BUZZER_VOLUME);
    is_beeping = 1;
}

static void Buzzer_Off(void)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    is_beeping = 0;
}

void Buzzer_SetState(Buzzer_State_t state)
{
    current_state = state;

    switch (state) {
        case BUZZER_OFF:
            Buzzer_Off();
            break;
        case BUZZER_ON:
            Buzzer_On();
            break;
        case BUZZER_INTERMITTENT:
            last_toggle_tick = HAL_GetTick();
            Buzzer_On();
            break;
        default:
            break;
    }
}

void Buzzer_Handler(void)
{
    if (current_state != BUZZER_INTERMITTENT) {
        return;
    }

    uint32_t now = HAL_GetTick();

    if (is_beeping) {
        // 正在响，检查是否该停
        if (now - last_toggle_tick >= INTERMITTENT_ON_MS) {
            Buzzer_Off();
            last_toggle_tick = now;
        }
    } else {
        // 正在停，检查是否该响
        if (now - last_toggle_tick >= INTERMITTENT_OFF_MS) {
            Buzzer_On();
            last_toggle_tick = now;
        }
    }
}

void Buzzer_Beep(uint32_t duration_ms)
{
    Buzzer_On();
    HAL_Delay(duration_ms);
    Buzzer_Off();
}