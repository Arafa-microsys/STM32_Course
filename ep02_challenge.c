/* Episode 02 - Challenge solution: LD3 and LD4 blink alternately
 * CubeMX: PG13 = GPIO_Output (LD3), PG14 = GPIO_Output (LD4),
 *         SYS Debug = Serial Wire                                          */

/* USER CODE BEGIN 2 */
HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);    /* green ON  */
HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, GPIO_PIN_RESET);  /* red   OFF */
/* USER CODE END 2 */

/* USER CODE BEGIN WHILE */
while (1)
{
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    HAL_GPIO_TogglePin(GPIOG, LD3_Pin | LD4_Pin);   /* both on port G: flip together */
    HAL_Delay(500);
}
/* USER CODE END 3 */
