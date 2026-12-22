/* Episode 04 - printf over SWV (ITM) - no UART needed, debug session only
 * CubeMX: SYS Debug = Trace Asynchronous Sw  (adds SWO on PB3)
 * CubeIDE: Debug Configurations > Debugger > Serial Wire Viewer: Enable,
 *          Core Clock = your HCLK in MHz, then open "SWV ITM Data Console" */

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN 0 */
int _write(int file, char *ptr, int len)
{
    (void)file;
    for (int i = 0; i < len; i++)
    {
        ITM_SendChar((uint32_t)*ptr++);   /* ITM stimulus port 0 */
    }
    return len;
}
/* USER CODE END 0 */

/* USER CODE BEGIN WHILE */
while (1)
{
    printf("tick = %lu ms\n", (unsigned long)HAL_GetTick());
    HAL_Delay(1000);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
/* USER CODE END 3 */
