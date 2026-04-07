QT       += core gui
QMAKE_PROJECT_DEPTH = 0 #新加代码，防止空运行报错
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target






unix|win32: LIBS += -L$$PWD/'../../DahengImaging/GalaxySDK/Development/C++ SDK/lib/x64/' -lGxIAPICPPEx

INCLUDEPATH += $$PWD/'../../DahengImaging/GalaxySDK/Development/C++ SDK/lib/x64'
DEPENDPATH += $$PWD/'../../DahengImaging/GalaxySDK/Development/C++ SDK/lib/x64'

INCLUDEPATH += $$PWD/'../../DahengImaging/GalaxySDK/Development/C++ SDK/inc'
DEPENDPATH += $$PWD/'../../DahengImaging/GalaxySDK/Development/C++ SDK/inc'


unix|win32: LIBS += -L$$PWD/../../OpenCV480/build/x64/vc16/lib/ -lopencv_world480d

INCLUDEPATH += $$PWD/../../OpenCV480/build/include
DEPENDPATH += $$PWD/../../OpenCV480/build/include
