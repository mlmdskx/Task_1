#include "rgb_led.h"

static RGB_State_t current_state = RGB_OFF;
static uint16_t breath_brightness = 0;   // 当前亮度
static int8_t breath_direction = 1;      // 呼吸方向，1=渐亮，-1=渐暗
static uint32_t last_breath_tick = 0;

#define BREATH_STEP_MS    10   // 每步调整间隔（ms）
#define BREATH_STEP       10   // 每步亮度变化量

void RGB_Init(void)
{
    // 启动PWM
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);  // R
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);  // G
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);  // B

    RGB_SetState(RGB_OFF);
}

void RGB_SetColor(uint16_t r, uint16_t g, uint16_t b)
{
    // 限制范围 0-999
    r = (r > 999) ? 999 : r;
    g = (g > 999) ? 999 : g;
    b = (b > 999) ? 999 : b;

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, r);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, g);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, b);
}

void RGB_SetState(RGB_State_t state)
{
    current_state = state;

    switch (state) {
        case RGB_OFF:
            RGB_SetColor(0, 0, 0);
            break;
        case RGB_GREEN_ON:
            RGB_SetColor(0, 999, 0);  // 绿灯满亮
            break;
        case RGB_RED_ON:
            RGB_SetColor(999, 0, 0);  // 红灯满亮
            break;
        case RGB_GREEN_BREATH:
            breath_brightness = 0;
            breath_direction = 1;
            break;
        case RGB_BLUE_ON:
            RGB_SetColor(0, 0, 999);
            break;
        default:
            break;
    }
}

void RGB_Breath_Handler(void)
{
    if (current_state != RGB_GREEN_BREATH) {
        return;
    }

    uint32_t now = HAL_GetTick();
    if (now - last_breath_tick < BREATH_STEP_MS) {
        return;
    }
    last_breath_tick = now;

    // 使用有符号中间变量计算新亮度，避免 uint16_t 下溢
    int16_t new_brightness = (int16_t)((int16_t)breath_brightness + breath_direction * BREATH_STEP);

    // 边界检测
    if (new_brightness >= 999) {
        new_brightness = 999;
        breath_direction = -1;
    } else if (new_brightness <= 0) {
        new_brightness = 0;
        breath_direction = 1;
    }

    breath_brightness = (uint16_t)new_brightness;

    // 设置绿色呼吸
    RGB_SetColor(0, breath_brightness, 0);
}