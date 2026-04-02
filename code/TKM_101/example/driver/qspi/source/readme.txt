功能介绍：外部qspi flash读写示例
外设使用：
    PA6         UART1_RX
    PA7         UART1_TX
示例说明：
    qspi flash型号为：GD25LD80。
    1、读取flash id号
    2、擦除flash一个分区
    3、读取该分区，验证擦除成功
    4、初始化一个数组
    5、将该数组写入flash 
    6、读取该分区，验证写入成功