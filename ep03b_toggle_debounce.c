/* Episode 03 - Lab B: toggle on every press, with software debounce
 * CubeMX: PG13 = LD3, PG14 = LD4 (outputs), PA0 = B1 (input)               */

/* USER CODE BEGIN PV */
static GPIO_PinState btn_stable  = GPIO_PIN_RESET; /* debounced state       */
static GPIO_PinState btn_last    = GPIO_PIN_RESET; /* last raw reading      */
static uint32_t      t_change    = 0;              /* time of last change   */
static uint32_t      press_count = 0;
/* USER CODE END PV */

/* USER CODE BEGIN WHILE */
while (1)
{
    GPIO_PinState raw = HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin);

    if (raw != btn_last)                 /* the pin moved: restart the timer */
    {
        btn_last = raw;
        t_change = HAL_GetTick();
    }

    /* accept the new level only after it stayed stable for 30 ms */
    if ((HAL_GetTick() - t_change) > 30U && raw != btn_stable)
    {
        btn_stable = raw;

        if (btn_stable == GPIO_PIN_SET)  /* rising edge = one clean press    */
        {
            press_count++;
            HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);

            if ((press_count % 5U) == 0U)             /* every 5th press     */
            {
                HAL_GPIO_TogglePin(LD4_GPIO_Port, LD4_Pin);
            }
        }
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
