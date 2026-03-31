QT       += core gui widgets network

TEMPLATE = app

CONFIG += c++17

CONFIG -= debug_and_release debug_and_release_target

SOURCES += \
        infogui.cpp \
        main.cpp \
        nrx.cpp \
        nrxgui.cpp \
        logform.cpp

HEADERS += \
        infogui.h \
        nrx.h \
        nrxgui.h \
        logform.h

FORMS += \
        infogui.ui \
        nrxgui.ui \
        logform.ui


RESOURCES += \
        res.qrc
