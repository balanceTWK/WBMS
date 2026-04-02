# wBMS

无线BMS通信模组设计

## 握手流程

**1.终端处于出厂设置时：**

```mermaid
sequenceDiagram
	participant A as 网关
    participant B as 终端1
    B->>B: 获取网关mac
	Note Left of B: 终端1的slot time为0
    A->>B: 广播数据（其他）
    A->>B: 广播数据（其他）
    loop MacCheck
    	A-->>B: 广播数据（mac）
    	B-->>A: 使用 slot time 0 随机发送请求网关分配slot time
    	B->>B: 检查本机mac是否被网关分配了slot time
        A-->>B: 广播数据（mac）：终端获取到网关分配的 slot time
        Note Left of B: 此时终端1分配到slot time，退出循环。
    end
    A->>B: 广播数据（其他）
    B->>A: 发送数据
```

**2.终端已经被分配过时隙时：**

```mermaid
sequenceDiagram
	participant A as 网关
    participant B as 终端1
    B->>B: 获取网关mac
	Note Left of B: 终端1的slot time不为0
    A->>B: 广播数据（其他）
    A->>B: 广播数据（其他）
    loop MacCheck
    	A-->>B: 广播数据（mac）
    	B->>B: 检查本机slot time与网关分配的slot time是否对应。
        Note Left of B: 终端1判断mac与网关分配的slot time对应，退出循环。
    end
    A->>B: 广播数据（其他）
    B->>A: 发送数据
```
