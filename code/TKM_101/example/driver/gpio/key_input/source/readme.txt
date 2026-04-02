功能介绍：按键外部触发示例
外设使用：
    PA6         UART1_RX
    PA7         UART1_TX
    PB0         KEY_GPIO 
    PA0         LED_GPIO
示例说明：
    当外部按键处于低电平，且保持10ms后，调试串口打印“exit0!”。

注意：
    GPIOA0~7不能触发外部中断，GPIOB0~7分别对应8个外部中断源。
