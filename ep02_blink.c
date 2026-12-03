/* Episode 02 - First project: blink LD3 (PG13)
 * CubeMX: PG13 = GPIO_Output (label LD3), SYS Debug = Serial Wire,
 *         clock left at the default (HSI 16 MHz)                           */

/* USER CODE BEGIN WHILE */
while (1)
{
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);   /* invert PG13            */
    HAL_Delay(500);                               /* wait 500 ms            */
}
/* USER CODE END 3 */
