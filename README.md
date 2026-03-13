
Arduino UNO Q 包含了一个 STM32U585AI 模块, 但是是通过Arduino IDE或 App Lab 非常不习惯. 尽管通过其Linux侧可以通过 `arduino-debug` 和 `gdb` 来本地调试, 但依旧不够方便.  

目前已知的是, QRB2210和STM32U585之间的 UART 被 `Arduino-Router` 默认占用, 尽管从原理图上看还包含了 SPI 通信方式, 但目前并没有非常方便的切换方法.

为了能够方便的查看STM32U585的日志输出, 我决定充分利用二者之间的SWD调试连接的 RTT 输出, 同时启用Zephyr的控制终端. 由于 PC 与 Q 只能通过 USB 进行连接,而 USB 是与 QRB2210 连接的, 因此暂时只能是 Q Linux 侧通过openocd启动一个gdbserver, 而 PC 则可以通过网络或者 adb 转发端口与之相连.

## 本质命令如下:  
```bash
# UNO Q 侧
CMDS="bindto 0.0.0.0;reset_config srst_only srst_push_pull;init;reset run;rtt setup 0x20000410 0x10 {SEGGER RTT};rtt start;rtt server start 9090 0"
/opt/openocd/bin/openocd -d2 -s /opt/openocd/ -f openocd_gpiod.cfg -c "$CMDS"

# PC 侧
adb forward tcp:3333 tcp:3333
# 启动 gdb 
## 通过 adb 的话
(gdb) target extended-remote :3333 
## 通过网络的话
(gdb) target extended-remote UNO_Q_IP:3333

## 加载 elf 文件
(gdb) file zephyr.elf
(gdb) load

## 运行
(gdb) continue

# 启动 RTT 窗口
telnet UNO_Q_IP 9090
```

## 通过 vscode 调试

vscode 调试需要安装 `Cortex-Debug` 插件, 配置已经准备好.
需要注意的是, 由于 gdbserver 是外部的机器, 因此 cortex-debug 插件的 RTT 功能无法工作, 但运气不错的是 vscode 内置的串口监视器能够通过TCP连接, 这样就不需要再去借助另一个工具,或者`tasks.json`里新增窗口了, 效果如下:


![alt text](assets/image.png)