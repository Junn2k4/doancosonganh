#include "dht11.h"

static TIM_HandleTypeDef* _htim;

void DHT11_Init(TIM_HandleTypeDef* htim)
{
    _htim = htim;
}

void delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(_htim, 0);
    HAL_TIM_Base_Start(_htim);
    while (__HAL_TIM_GET_COUNTER(_htim) < us);
    HAL_TIM_Base_Stop(_htim);
}

void DHT11_Start(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);
    HAL_Delay(18);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
    delay_us(20);

    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

uint8_t DHT11_Check_Response(void)
{
    uint8_t response = 0;
    delay_us(40);

    if (!(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5)))
    {
        delay_us(80);
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5)) response = 1;
        else response = 0;
    }

    while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5));
    return response;
}

uint8_t DHT11_Read_Byte(void)
{
    uint8_t i = 0, j;
    for (j = 0; j < 8; j++)
    {
        while (!HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5));
        delay_us(40);

        if (!HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5))
            i &= ~(1 << (7 - j));
        else
        {
            i |= (1 << (7 - j));
            while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5));
        }
    }
    return i;
}

