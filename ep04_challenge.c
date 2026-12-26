/* Episode 04 - Challenge solution: log every press (number, time, duration) over USART1
 * CubeMX: as 04_Debug_Printf (LD3, LD4, B1 + USART1 115200 8N1 on PA9/PA10)  */

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
static GPIO_PinState btn_stable  = GPIO_PIN_RESET;
static GPIO_PinState btn_last    = GPIO_PIN_RESET;
static uint32_t      t_change    = 0;
static uint32_t      t_press     = 0;
static uint32_t      press_count = 0;
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
int _write(int file, char *ptr, int len)
{
    (void)file;
    HAL_UART_Transmit(&huart1, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
    return len;
}
/* USER CODE END 0 */

/* USER CODE BEGIN WHILE */
while (1)
{
    GPIO_PinState raw = HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin);

    if (raw != btn_last)
    {
        btn_last = raw;
        t_change = HAL_GetTick();
    }

    if ((HAL_GetTick() - t_change) > 30U && raw != btn_stable)
    {
        btn_stable = raw;
        if (btn_stable == GPIO_PIN_SET)                       /* pressed  */
        {
            press_count++;
            t_press = HAL_GetTick();
            HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
            printf("Press #%lu at %lu ms\r\n",
                   (unsigned long)press_count, (unsigned long)t_press);
        }
        else                                                  /* released */
        {
            printf("  held %lu ms\r\n",
                   (unsigned long)(HAL_GetTick() - t_press));
        }
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
