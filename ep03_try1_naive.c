/* Episode 03 - Attempt 1 (WRONG on purpose): toggle while the button is held.
 * Shown in the video to explain level vs edge. Do not use.                 */

/* USER CODE BEGIN WHILE */
while (1)
{
    if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_SET)
    {
        HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);  /* runs thousands of times per press */
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
