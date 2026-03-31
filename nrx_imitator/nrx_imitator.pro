QT       += core gui network widgets

TEMPLATE = app

CONFIG += c++17
CONFIG -= debug_and_release debug_and_release_target

SOURCES += \
        main.cpp \
        serverform.cpp \

HEADERS += \
        serverform.h \

FORMS += \
        serverform.ui
