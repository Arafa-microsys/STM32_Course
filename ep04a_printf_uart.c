/* Episode 04 - printf over the ST-LINK Virtual COM Port
 * CubeMX: USART1 = Asynchronous, 115200 8N1, PA9 = TX, PA10 = RX
 * PC side: any serial terminal on the "STLink Virtual COM Port", 115200    */

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
static uint32_t counter = 0;
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
/* printf() ends up calling _write(): we redirect it to USART1 */
int _write(int file, char *ptr, int len)
{
    (void)file;
    HAL_UART_Transmit(&huart1, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
    return len;
}
/* USER CODE END 0 */

/* USER CODE BEGIN 2 */
printf("\r\n=== STM32F429I-DISC1 is alive ===\r\n");
/* USER CODE END 2 */

/* USER CODE BEGIN WHILE */
while (1)
{
    printf("counter = %lu\r\n", (unsigned long)counter++);
    HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
    HAL_Delay(1000);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
