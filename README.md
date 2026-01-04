# 串口调试助手

基于 Qt 的跨平台串口调试工具，适用于 Linux、Windows 和 macOS 系统。提供数据统计、时间戳、信号控制等高级功能。

## 功能特性

### 串口配置
- 串口设备选择和自动刷新
- 波特率设置 (9600 - 2000000 bps)
  - 支持自定义波特率（可编辑输入）
  - 预设常用波特率：9600/19200/38400/57600/115200/230400/460800/921600/1M/1.5M/2M
- 数据位设置 (5/6/7/8)
- 校验位设置 (None/Even/Odd/Space/Mark)
- 停止位设置 (1/1.5/2)
- 流控制设置 (None/Hardware/Software)

### 数据发送
- 文本模式发送
- 十六进制模式发送
- 可选发送新行符 (\r\n)
- 从文件加载发送数据
- 定时自动发送
  - 可设置发送间隔（1ms - 999999ms）
  - 支持多帧数据轮询发送
  - 按行分割多帧数据，自动循环发送
- 清空发送区

### 数据接收
- 实时显示接收数据
- 文本模式显示
- 十六进制模式显示（带空格分隔）
- 自动换行显示
- 时间戳功能
  - 显示格式：[HH:mm:ss.zzz]
  - 精确到毫秒
- 自动滚动到底部
- 保存接收数据到文件
- 清空接收区

### 信号控制
- DTR (Data Terminal Ready) 信号控制
  - 数据终端就绪信号，由计算机端控制
  - 手动置位/清除
  - 实时状态反馈
  - 常用于复位单片机（Arduino、ESP32等）
  - Arduino自动下载程序时自动控制此信号
- RTS (Request To Send) 信号控制
  - 请求发送信号，用于硬件流控制
  - 手动置位/清除
  - 实时状态反馈
  - 可用于RS485收发器方向控制
  - 可配合DTR实现不同的硬件控制功能
- 典型应用：
  - 复位单片机进入Bootloader模式
  - 控制设备电源或特定引脚状态
  - RS485半双工通讯方向切换
  - 与硬件握手信号配合使用

### 数据统计
- 实时接收字节数统计
- 实时发送字节数统计
- 智能单位换算（B/KB/MB）
- 通讯时长统计
- 一键复位统计数据

## 编译要求

- Qt 5.x 或更高版本
- Qt SerialPort 模块
- C++11 或更高版本
- CMake 或 qmake

## 安装依赖

在 Ubuntu 系统上安装必要的依赖：

```bash
sudo apt update
sudo apt install -y build-essential
sudo apt install -y qt5-default qtbase5-dev
sudo apt install -y libqt5serialport5-dev
```

对于 Ubuntu 20.04 及以上版本（没有 qt5-default）：

```bash
sudo apt update
sudo apt install -y build-essential
sudo apt install -y qtbase5-dev qtchooser qt5-qmake qtbase5-dev-tools
sudo apt install -y libqt5serialport5-dev
```

## 编译运行

### 方法 1: 使用 qmake

```bash
cd /home/ubuntu/cpp_programe
qmake serialport_assistant.pro
make
./serialport_assistant
```

### 方法 2: 使用 Qt Creator

1. 打开 Qt Creator
2. 打开项目文件 `serialport_assistant.pro`
3. 配置编译套件
4. 点击运行按钮

## 使用说明

### 1. 配置串口
- 在左侧"串口配置"面板中选择串口号（如 /dev/ttyUSB0 或 /dev/ttyACM0）
- 设置波特率（支持直接输入自定义值）
- 配置数据位、校验位、停止位和流控制
- 点击"打开串口"按钮开始通讯

### 2. 发送数据
- 在"数据发送"区域输入要发送的数据
- 勾选"十六进制发送"可以十六进制格式发送（如：AA BB CC）
- 勾选"发送新行"会在数据末尾添加 \r\n
- 点击"发送数据"按钮立即发送

### 3. 定时发送
- 在发送框输入数据（支持多行）
- 设置发送间隔时间（毫秒）
- 勾选"定时发送"启动自动发送
- 多行数据会自动轮询发送（每行作为一帧）

### 4. 接收数据
- 接收到的数据自动显示在"数据接收"区域
- 勾选"十六进制显示"以十六进制格式显示
- 勾选"显示时间戳"会在每条数据前显示接收时间
- 勾选"自动换行"在每条数据后自动换行
- 点击"保存数据"可将接收内容保存到文件

### 5. 文件操作
- **保存接收数据**：点击接收区的"保存数据"按钮，选择保存位置
- **加载发送数据**：点击发送区的"加载文件"按钮，从文件加载要发送的内容

### 6. 信号控制
- 打开串口后，可以在"信号控制"面板中操作
- 勾选 DTR 复选框可置位/清除 DTR 信号
- 勾选 RTS 复选框可置位/清除 RTS 信号
- 常用于复位单片机、进入 Bootloader 模式等

### 7. 数据统计
- "数据统计"面板实时显示接收和发送的字节数
- 自动换算单位（B/KB/MB）
- 点击"复位统计"可清零计数器

## 串口权限设置

在 Linux 系统上，普通用户可能没有串口访问权限。可以通过以下方式解决：

### 临时方案（重启后失效）：
```bash
sudo chmod 666 /dev/ttyUSB0  # 根据实际串口号修改
```

### 永久方案：
```bash
# 将当前用户添加到 dialout 组
sudo usermod -a -G dialout $USER

# 注销并重新登录使更改生效
```

## 故障排除

### 找不到串口设备
- 检查串口设备是否已连接：`ls /dev/ttyUSB* /dev/ttyACM*`
- 检查设备权限：`ls -l /dev/ttyUSB0`
- 使用 `dmesg | grep tty` 查看系统日志

### 无法打开串口
- 确认串口未被其他程序占用（如 minicom、screen）
- 检查用户是否在 dialout 组中：`groups $USER`
- 尝试关闭其他可能占用串口的程序

### 编译错误
- 确认已安装 Qt SerialPort 模块
- 检查 Qt 版本：`qmake --version`
- 确保安装了开发工具链：`gcc --version`

### DTR/RTS 控制无响应
- 确认串口已打开
- 某些 USB 转串口芯片可能不支持硬件信号控制
- 检查硬件连接是否正确

### 高波特率通讯失败
- 确认硬件支持该波特率
- 检查 USB 转串口芯片规格（如 FTDI 支持最高 3Mbps，CH340 支持最高 2Mbps）
- 尝试降低波特率或更换质量更好的 USB 线缆
