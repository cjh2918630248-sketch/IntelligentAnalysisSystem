QT += core gui charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

INCLUDEPATH += ./openxlsx/include/OpenXLSX
LIBS += $$PWD/openxlsx/lib/OpenXLSXd.lib

SOURCES += \
    CalXLSX.cpp \
    docxwriter.cpp \
    enterwidget.cpp \
    loadingwidget.cpp \
    main.cpp \
    mainwidget.cpp \
    reportwidget.cpp

HEADERS += \
    CalXLSX.h \
    docxwriter.h \
    enterwidget.h \
    loadingwidget.h \
    mainwidget.h \
    reportwidget.h

FORMS += \
    mainwidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
