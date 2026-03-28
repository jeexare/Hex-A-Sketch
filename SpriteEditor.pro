QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    canvas.cpp \
    frame.cpp \
    main.cpp \
    mainwindow.cpp \
    model.cpp \
    newspritedialog.cpp

HEADERS += \
    frame.h \
    mainwindow.h \
    model.h \
    canvas.h \
    newspritedialog.h

FORMS += \
    mainwindow.ui \
    newspritedialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    uml_spriteeditor_brainstorm.qmodel

RESOURCES += \
    resources.qrc
    Backgrounds.qrc \
    Icons.qrc
