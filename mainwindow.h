#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDateTime>
#include <QMainWindow>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QStringList>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:
  void on_btnOpen_clicked();
  void on_btnSend_clicked();
  void on_btnClearReceive_clicked();
  void on_btnClearSend_clicked();
  void on_btnRefresh_clicked();
  void on_checkAutoSend_stateChanged(int state);
  void on_btnSaveReceive_clicked();
  void on_btnLoadSend_clicked();
  void on_checkDTR_stateChanged(int state);
  void on_checkRTS_stateChanged(int state);
  void on_btnResetStats_clicked();
  void readData();
  void autoSendData();
  void updateStatistics();

private:
  Ui::MainWindow *ui;
  QSerialPort *serialPort;
  QTimer *autoSendTimer;
  QTimer *statsTimer;
  QStringList frameList; // 存储多行帧数据
  int currentFrameIndex; // 当前发送的帧索引

  // 数据统计
  quint64 rxBytes;     // 接收字节数
  quint64 txBytes;     // 发送字节数
  QDateTime startTime; // 通讯开始时间

  void initSerialPort();
  void updatePortList();
  void sendData();
  void sendSingleFrame(const QString &frame);
  void parseFrameList();
  void resetStatistics();
  void saveReceivedData();
  void loadSendData();
};

#endif // MAINWINDOW_H
