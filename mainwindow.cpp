#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow),
      serialPort(new QSerialPort(this)), autoSendTimer(new QTimer(this)),
      statsTimer(new QTimer(this)), currentFrameIndex(0), rxBytes(0),
      txBytes(0) {
  ui->setupUi(this);
  initSerialPort();
  updatePortList();
  resetStatistics();

  // 连接串口数据接收信号
  connect(serialPort, &QSerialPort::readyRead, this, &MainWindow::readData);

  // 连接定时器信号
  connect(autoSendTimer, &QTimer::timeout, this, &MainWindow::autoSendData);

  // 统计更新定时器 (每秒更新)
  connect(statsTimer, &QTimer::timeout, this, &MainWindow::updateStatistics);
  statsTimer->start(1000);
}

MainWindow::~MainWindow() {
  if (statsTimer->isActive()) {
    statsTimer->stop();
  }
  if (autoSendTimer->isActive()) {
    autoSendTimer->stop();
  }
  if (serialPort->isOpen()) {
    serialPort->close();
  }
  delete ui;
}

void MainWindow::initSerialPort() {
  // 初始化波特率下拉框
  ui->comboBaudRate->addItem("9600");
  ui->comboBaudRate->addItem("19200");
  ui->comboBaudRate->addItem("38400");
  ui->comboBaudRate->addItem("57600");
  ui->comboBaudRate->addItem("115200");
  ui->comboBaudRate->addItem("230400");
  ui->comboBaudRate->addItem("460800");
  ui->comboBaudRate->addItem("921600");
  ui->comboBaudRate->addItem("1000000");
  ui->comboBaudRate->addItem("1500000");
  ui->comboBaudRate->addItem("2000000");
  ui->comboBaudRate->setCurrentText("115200");
  ui->comboBaudRate->setEditable(true); // 允许用户输入自定义波特率

  // 初始化数据位下拉框
  ui->comboDataBits->addItem("5");
  ui->comboDataBits->addItem("6");
  ui->comboDataBits->addItem("7");
  ui->comboDataBits->addItem("8");
  ui->comboDataBits->setCurrentText("8");

  // 初始化校验位下拉框
  ui->comboParity->addItem("None");
  ui->comboParity->addItem("Even");
  ui->comboParity->addItem("Odd");
  ui->comboParity->addItem("Space");
  ui->comboParity->addItem("Mark");
  ui->comboParity->setCurrentText("None");

  // 初始化停止位下拉框
  ui->comboStopBits->addItem("1");
  ui->comboStopBits->addItem("1.5");
  ui->comboStopBits->addItem("2");
  ui->comboStopBits->setCurrentText("1");

  // 初始化流控制下拉框
  ui->comboFlowControl->addItem("None");
  ui->comboFlowControl->addItem("Hardware");
  ui->comboFlowControl->addItem("Software");
  ui->comboFlowControl->setCurrentText("None");
}

void MainWindow::updatePortList() {
  ui->comboPort->clear();
  const auto infos = QSerialPortInfo::availablePorts();
  for (const QSerialPortInfo &info : infos) {
    ui->comboPort->addItem(info.portName());
  }
}

void MainWindow::on_btnOpen_clicked() {
  if (serialPort->isOpen()) {
    // 关闭串口
    serialPort->close();
    ui->btnOpen->setText("打开串口");
    ui->statusbar->showMessage("串口已关闭", 3000);

    // 启用配置控件
    ui->comboPort->setEnabled(true);
    ui->comboBaudRate->setEnabled(true);
    ui->comboDataBits->setEnabled(true);
    ui->comboParity->setEnabled(true);
    ui->comboStopBits->setEnabled(true);
    ui->comboFlowControl->setEnabled(true);
    ui->btnRefresh->setEnabled(true);
  } else {
    // 配置串口参数
    serialPort->setPortName(ui->comboPort->currentText());
    serialPort->setBaudRate(ui->comboBaudRate->currentText().toInt());

    // 设置数据位
    switch (ui->comboDataBits->currentText().toInt()) {
    case 5:
      serialPort->setDataBits(QSerialPort::Data5);
      break;
    case 6:
      serialPort->setDataBits(QSerialPort::Data6);
      break;
    case 7:
      serialPort->setDataBits(QSerialPort::Data7);
      break;
    case 8:
      serialPort->setDataBits(QSerialPort::Data8);
      break;
    default:
      serialPort->setDataBits(QSerialPort::Data8);
      break;
    }

    // 设置校验位
    QString parity = ui->comboParity->currentText();
    if (parity == "None") {
      serialPort->setParity(QSerialPort::NoParity);
    } else if (parity == "Even") {
      serialPort->setParity(QSerialPort::EvenParity);
    } else if (parity == "Odd") {
      serialPort->setParity(QSerialPort::OddParity);
    } else if (parity == "Space") {
      serialPort->setParity(QSerialPort::SpaceParity);
    } else if (parity == "Mark") {
      serialPort->setParity(QSerialPort::MarkParity);
    }

    // 设置停止位
    QString stopBits = ui->comboStopBits->currentText();
    if (stopBits == "1") {
      serialPort->setStopBits(QSerialPort::OneStop);
    } else if (stopBits == "1.5") {
      serialPort->setStopBits(QSerialPort::OneAndHalfStop);
    } else if (stopBits == "2") {
      serialPort->setStopBits(QSerialPort::TwoStop);
    }

    // 设置流控制
    QString flowControl = ui->comboFlowControl->currentText();
    if (flowControl == "None") {
      serialPort->setFlowControl(QSerialPort::NoFlowControl);
    } else if (flowControl == "Hardware") {
      serialPort->setFlowControl(QSerialPort::HardwareControl);
    } else if (flowControl == "Software") {
      serialPort->setFlowControl(QSerialPort::SoftwareControl);
    }

    // 打开串口
    if (serialPort->open(QIODevice::ReadWrite)) {
      ui->btnOpen->setText("关闭串口");
      ui->statusbar->showMessage("串口已打开: " + ui->comboPort->currentText(),
                                 3000);

      // 禁用配置控件
      ui->comboPort->setEnabled(false);
      ui->comboBaudRate->setEnabled(false);
      ui->comboDataBits->setEnabled(false);
      ui->comboParity->setEnabled(false);
      ui->comboStopBits->setEnabled(false);
      ui->comboFlowControl->setEnabled(false);
      ui->btnRefresh->setEnabled(false);
    } else {
      QMessageBox::critical(this, "错误",
                            "无法打开串口: " + serialPort->errorString());
    }
  }
}

void MainWindow::on_btnSend_clicked() { sendData(); }

void MainWindow::sendData() {
  if (!serialPort->isOpen()) {
    QMessageBox::warning(this, "警告", "串口未打开！");
    return;
  }

  QString text = ui->textSend->toPlainText();
  if (text.isEmpty()) {
    return;
  }

  QByteArray data;

  if (ui->checkHexSend->isChecked()) {
    // 十六进制发送
    QString hexStr = text.replace(" ", "").replace("\n", "").replace("\r", "");
    if (hexStr.length() % 2 != 0) {
      QMessageBox::warning(this, "警告", "十六进制数据长度必须为偶数！");
      return;
    }

    for (int i = 0; i < hexStr.length(); i += 2) {
      bool ok;
      QString byteStr = hexStr.mid(i, 2);
      quint8 byte = byteStr.toUInt(&ok, 16);
      if (!ok) {
        QMessageBox::warning(this, "警告", "无效的十六进制数据！");
        return;
      }
      data.append(byte);
    }
  } else {
    // 文本发送
    data = text.toUtf8();
    if (ui->checkSendNewLine->isChecked()) {
      data.append("\r\n");
    }
  }

  qint64 bytesWritten = serialPort->write(data);
  if (bytesWritten == -1) {
    QMessageBox::critical(this, "错误",
                          "发送数据失败: " + serialPort->errorString());
  } else {
    txBytes += bytesWritten;
    ui->statusbar->showMessage(QString("已发送 %1 字节").arg(bytesWritten),
                               3000);
  }
}

void MainWindow::readData() {
  QByteArray data = serialPort->readAll();
  rxBytes += data.size();

  // 添加时间戳
  if (ui->checkShowTimestamp->isChecked()) {
    QString timestamp =
        QDateTime::currentDateTime().toString("[HH:mm:ss.zzz] ");
    ui->textReceive->insertPlainText(timestamp);
  }

  if (ui->checkHexReceive->isChecked()) {
    // 十六进制显示
    QString hexStr;
    for (int i = 0; i < data.size(); ++i) {
      hexStr +=
          QString("%1 ").arg((quint8)data[i], 2, 16, QChar('0')).toUpper();
    }
    ui->textReceive->insertPlainText(hexStr);

    // 添加换行
    if (ui->checkAutoNewLine->isChecked()) {
      ui->textReceive->insertPlainText("\n");
    }
  } else {
    // 文本显示
    QString text = QString::fromUtf8(data);
    ui->textReceive->insertPlainText(text);

    // 添加换行
    if (ui->checkAutoNewLine->isChecked()) {
      ui->textReceive->insertPlainText("\n");
    }
  }

  // 自动滚动到底部
  ui->textReceive->moveCursor(QTextCursor::End);
}

void MainWindow::on_btnClearReceive_clicked() { ui->textReceive->clear(); }

void MainWindow::on_btnClearSend_clicked() { ui->textSend->clear(); }

void MainWindow::on_btnRefresh_clicked() {
  updatePortList();
  ui->statusbar->showMessage("已刷新串口列表", 3000);
}

void MainWindow::resetStatistics() {
  rxBytes = 0;
  txBytes = 0;
  startTime = QDateTime::currentDateTime();
  updateStatistics();
}

void MainWindow::updateStatistics() {
  // 格式化字节数显示
  auto formatBytes = [](quint64 bytes) -> QString {
    if (bytes < 1024) {
      return QString("%1 B").arg(bytes);
    } else if (bytes < 1024 * 1024) {
      return QString("%1 KB").arg(bytes / 1024.0, 0, 'f', 2);
    } else {
      return QString("%1 MB").arg(bytes / (1024.0 * 1024.0), 0, 'f', 2);
    }
  };

  ui->labelRxBytes->setText(formatBytes(rxBytes));
  ui->labelTxBytes->setText(formatBytes(txBytes));
}

void MainWindow::on_btnResetStats_clicked() {
  resetStatistics();
  ui->statusbar->showMessage("已复位数据统计", 3000);
}

void MainWindow::on_btnSaveReceive_clicked() { saveReceivedData(); }

void MainWindow::saveReceivedData() {
  QString fileName = QFileDialog::getSaveFileName(
      this, "保存接收数据", "", "Text Files (*.txt);;All Files (*)");

  if (fileName.isEmpty()) {
    return;
  }

  QFile file(fileName);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    QMessageBox::critical(this, "错误", "无法打开文件: " + file.errorString());
    return;
  }

  QTextStream out(&file);
  out << ui->textReceive->toPlainText();
  file.close();

  ui->statusbar->showMessage("数据已保存: " + fileName, 3000);
}

void MainWindow::on_btnLoadSend_clicked() { loadSendData(); }

void MainWindow::loadSendData() {
  QString fileName = QFileDialog::getOpenFileName(
      this, "加载发送数据", "", "Text Files (*.txt);;All Files (*)");

  if (fileName.isEmpty()) {
    return;
  }

  QFile file(fileName);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QMessageBox::critical(this, "错误", "无法打开文件: " + file.errorString());
    return;
  }

  QTextStream in(&file);
  QString content = in.readAll();
  file.close();

  ui->textSend->setPlainText(content);
  ui->statusbar->showMessage("数据已加载: " + fileName, 3000);
}

void MainWindow::on_checkDTR_stateChanged(int state) {
  if (!serialPort->isOpen()) {
    ui->checkDTR->setChecked(false);
    QMessageBox::warning(this, "警告", "请先打开串口！");
    return;
  }

  bool dtr = (state == Qt::Checked);
  if (serialPort->setDataTerminalReady(dtr)) {
    ui->statusbar->showMessage(QString("DTR 已%1").arg(dtr ? "置位" : "清除"),
                               2000);
  } else {
    QMessageBox::warning(this, "错误", "设置 DTR 失败！");
    ui->checkDTR->setChecked(!dtr);
  }
}

void MainWindow::on_checkRTS_stateChanged(int state) {
  if (!serialPort->isOpen()) {
    ui->checkRTS->setChecked(false);
    QMessageBox::warning(this, "警告", "请先打开串口！");
    return;
  }

  bool rts = (state == Qt::Checked);
  if (serialPort->setRequestToSend(rts)) {
    ui->statusbar->showMessage(QString("RTS 已%1").arg(rts ? "置位" : "清除"),
                               2000);
  } else {
    QMessageBox::warning(this, "错误", "设置 RTS 失败！");
    ui->checkRTS->setChecked(!rts);
  }
}

void MainWindow::on_checkAutoSend_stateChanged(int state) {
  if (state == Qt::Checked) {
    // 启动定时发送
    if (!serialPort->isOpen()) {
      QMessageBox::warning(this, "警告", "请先打开串口！");
      ui->checkAutoSend->setChecked(false);
      return;
    }

    QString text = ui->textSend->toPlainText();
    if (text.isEmpty()) {
      QMessageBox::warning(this, "警告", "发送内容为空！");
      ui->checkAutoSend->setChecked(false);
      return;
    }

    // 解析多行帧数据
    parseFrameList();
    currentFrameIndex = 0;

    // 设置定时器间隔并启动
    int interval = ui->spinInterval->value();
    autoSendTimer->setInterval(interval);
    autoSendTimer->start();

    ui->statusbar->showMessage(QString("定时发送已启动，间隔: %1 ms，共 %2 帧")
                                   .arg(interval)
                                   .arg(frameList.size()),
                               3000);
  } else {
    // 停止定时发送
    autoSendTimer->stop();
    ui->statusbar->showMessage("定时发送已停止", 3000);
  }
}

void MainWindow::parseFrameList() {
  frameList.clear();
  QString text = ui->textSend->toPlainText();

  // 按行分割，每一行作为一帧数据
  QStringList lines = text.split('\n', Qt::SkipEmptyParts);

  for (const QString &line : lines) {
    QString trimmed = line.trimmed();
    if (!trimmed.isEmpty()) {
      frameList.append(trimmed);
    }
  }

  // 如果没有换行符，则只有一帧
  if (frameList.isEmpty() && !text.isEmpty()) {
    frameList.append(text.trimmed());
  }
}

void MainWindow::autoSendData() {
  if (frameList.isEmpty()) {
    parseFrameList();
    if (frameList.isEmpty()) {
      autoSendTimer->stop();
      ui->checkAutoSend->setChecked(false);
      return;
    }
  }

  // 发送当前帧
  QString currentFrame = frameList[currentFrameIndex];
  sendSingleFrame(currentFrame);

  // 移动到下一帧（轮询）
  currentFrameIndex = (currentFrameIndex + 1) % frameList.size();

  // 显示当前发送的是第几帧
  ui->statusbar->showMessage(
      QString("自动发送: 第 %1/%2 帧")
          .arg(currentFrameIndex == 0 ? frameList.size() : currentFrameIndex)
          .arg(frameList.size()),
      500);
}

void MainWindow::sendSingleFrame(const QString &frame) {
  if (!serialPort->isOpen()) {
    return;
  }

  QByteArray data;

  if (ui->checkHexSend->isChecked()) {
    // 十六进制发送
    QString hexStr = frame;
    hexStr = hexStr.replace(" ", "").replace("\n", "").replace("\r", "");
    if (hexStr.length() % 2 != 0) {
      return;
    }

    for (int i = 0; i < hexStr.length(); i += 2) {
      bool ok;
      QString byteStr = hexStr.mid(i, 2);
      quint8 byte = byteStr.toUInt(&ok, 16);
      if (!ok) {
        return;
      }
      data.append(byte);
    }
  } else {
    // 文本发送
    data = frame.toUtf8();
    if (ui->checkSendNewLine->isChecked()) {
      data.append("\r\n");
    }
  }

  qint64 bytesWritten = serialPort->write(data);
  if (bytesWritten > 0) {
    txBytes += bytesWritten;
  }
}
