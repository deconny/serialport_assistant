QT       += core gui serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# 项目信息
TARGET = serialport_assistant
TEMPLATE = app

# 包含路径
INCLUDEPATH += include

# 源文件路径
SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp

# 头文件路径
HEADERS += \
    include/mainwindow.h

# UI文件路径
FORMS += \
    ui/mainwindow.ui

# 资源文件
RESOURCES += resources/resources.qrc

# 应用图标
win32:RC_ICONS = resources/icons/icon.ico
macx:ICON = resources/icons/icon.icns

# 输出目录设置
DESTDIR = $$PWD
OBJECTS_DIR = build/obj
MOC_DIR = build/moc
RCC_DIR = build/rcc
UI_DIR = build/ui

# 禁用已弃用的API
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

# 部署设置
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
