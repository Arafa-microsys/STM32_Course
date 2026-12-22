/* Episode 03 - Challenge solution: short press toggles LD3, long press (> 1 s) toggles LD4.
 * Same debounce as ep03b; the decision is taken on the confirmed release.
 * CubeMX: PG13 = LD3, PG14 = LD4 (outputs), PA0 = B1 (input, no pull)     */

/* USER CODE BEGIN PV */
static GPIO_PinState btn_stable = GPIO_PIN_RESET;   /* debounced state      */
static GPIO_PinState btn_last   = GPIO_PIN_RESET;   /* last raw reading     */
static uint32_t      t_change   = 0;                /* time of last change  */
static uint32_t      t_press    = 0;                /* time of the press    */
/* USER CODE END PV */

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
        if (btn_stable == GPIO_PIN_SET)              /* press confirmed   */
        {
            t_press = HAL_GetTick();
        }
        else                                         /* release confirmed */
        {
            if ((HAL_GetTick() - t_press) > 1000U)
            {
                HAL_GPIO_TogglePin(LD4_GPIO_Port, LD4_Pin);   /* long press  */
            }
            else
            {
                HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);   /* short press */
            }
        }
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
