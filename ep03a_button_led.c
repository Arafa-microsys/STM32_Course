/* Episode 03 - Lab A: the LED follows the button
 * CubeMX: PG13 = GPIO_Output (LD3), PA0 = GPIO_Input (B1, No pull)
 * B1 is active-high: pressed = 1 (the board has an external pull-down)     */

/* USER CODE BEGIN WHILE */
while (1)
{
    if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_SET)
    {
        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);    /* ON  */
    }
    else
    {
        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_RESET);  /* OFF */
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
