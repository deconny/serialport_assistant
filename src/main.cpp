#include "mainwindow.h"
#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);

  // 设置应用程序图标
  a.setWindowIcon(QIcon(":/icons/icon.png"));

  MainWindow w;
  w.show();
  return a.exec();
}
