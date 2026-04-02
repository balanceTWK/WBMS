功能介绍：外部spi flash读写示例
外设使用：
    PA6         UART1_RX
    PA7         UART1_TX
    GA2         IO_SPI0_CLK
    GA3         IO_SPI0_TXD
    GA4         IO_SPI0_RXD
    GA5         IO_GPIO
示例说明：
    spi flash型号为：GD25LD40。
    1、读取flash一个分区
    2、擦除flash一个分区
    3、初始化一个数组
    4、将该数组写入flash 
    5、读取该分区，验证写入成功