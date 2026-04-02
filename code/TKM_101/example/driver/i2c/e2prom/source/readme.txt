功能介绍：I2C读写E2PROM示例
外设使用：
    PA6         UART1_RX
    PA7         UART1_TX
    GA0         IO_I2C0_SDA
    GA1         IO_I2C0_SCL
示例说明：
    E2PROM型号为：AT24C08M。
    1、读取该分区数据并打印
    2、对buf数组赋值
    3、将赋值的数组写入到E2PROM中
    4、读取数据
