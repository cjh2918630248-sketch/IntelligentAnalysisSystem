QT += core gui charts sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

qmake_project_depth = 0

INCLUDEPATH += ./openxlsx/include/OpenXLSX
LIBS += $$PWD/openxlsx/lib/OpenXLSXd.lib

SOURCES += \
    CalXLSX.cpp \
    databasemanager.cpp \
    docxwriter.cpp \
    enterwidget.cpp \
    loadingwidget.cpp \
    loginwidget.cpp \
    main.cpp \
    mainwidget.cpp \
    reportmanagerwidget.cpp \
    reportwidget.cpp

HEADERS += \
    CalXLSX.h \
    databasemanager.h \
    docxwriter.h \
    enterwidget.h \
    loadingwidget.h \
    loginwidget.h \
    mainwidget.h \
    reportmanagerwidget.h \
    reportwidget.h

FORMS += \
    mainwidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Windows: 部署 QMYSQL 插件依赖（Debug/Release 各复制对应版本）
win32 {
    MYSQL_LIB = "C:/Program Files/MySQL/MySQL Server 8.0/lib/libmysql.dll"
    exists($$MYSQL_LIB) {
        QMAKE_POST_LINK += $$escape_expand(\\n\\t) copy /Y \"$$MYSQL_LIB\" \"$$OUT_PWD\\\"
        CONFIG(debug, debug|release) {
            QMAKE_POST_LINK += $$escape_expand(\\n\\t) if not exist \"$$OUT_PWD\\sqldrivers\" mkdir \"$$OUT_PWD\\sqldrivers\"
            QMAKE_POST_LINK += $$escape_expand(\\n\\t) copy /Y \"$$[QT_INSTALL_PLUGINS]/sqldrivers/qsqlmysqld.dll\" \"$$OUT_PWD\\sqldrivers\\\"
        }
        CONFIG(release, debug|release) {
            QMAKE_POST_LINK += $$escape_expand(\\n\\t) if not exist \"$$OUT_PWD\\sqldrivers\" mkdir \"$$OUT_PWD\\sqldrivers\"
            QMAKE_POST_LINK += $$escape_expand(\\n\\t) copy /Y \"$$[QT_INSTALL_PLUGINS]/sqldrivers/qsqlmysql.dll\" \"$$OUT_PWD\\sqldrivers\\\"
        }
    }
}
