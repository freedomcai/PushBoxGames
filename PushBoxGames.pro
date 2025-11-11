QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwidget.cpp

HEADERS += \
    mainwidget.h

FORMS += \
    mainwidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    build/images/0.png \
    build/images/1.png \
    build/images/2.png \
    build/images/3.png \
    build/images/4.png \
    build/images/5.png \
    build/images/logo.png \
    build/maps/1.map \
    images/0.png \
    images/1.png \
    images/2.png \
    images/3.png \
    images/4.png \
    images/5.png \
    images/logo.png \
    maps/1.map
