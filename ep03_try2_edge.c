/* Episode 03 - Attempt 2: act on the rising edge only (no debounce yet).
 * Works most of the time; a bouncing button can still toggle twice.        */

/* USER CODE BEGIN PV */
static GPIO_PinState prev = GPIO_PIN_RESET;          /* last reading */
/* USER CODE END PV */

/* USER CODE BEGIN WHILE */
while (1)
{
    GPIO_PinState now = HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin);

    if (now == GPIO_PIN_SET && prev == GPIO_PIN_RESET)   /* 0 -> 1 */
    {
        HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
    }
    prev = now;
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
