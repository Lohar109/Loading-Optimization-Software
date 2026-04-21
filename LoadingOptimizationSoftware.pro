QT += core gui
QT += 3dcore 3drender 3dinput 3dextras 3danimation 3dlogic widgets
QT += charts
QT += printsupport
QT += core gui widgets printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    aboutus.cpp \
    contactus.cpp \
    forgotpassword.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    profile.cpp \
    register.cpp \
    saveddata.cpp

HEADERS += \
    aboutus.h \
    contactus.h \
    forgotpassword.h \
    login.h \
    mainwindow.h \
    profile.h \
    register.h \
    saveddata.h

FORMS += \
    aboutus.ui \
    contactus.ui \
    forgotpassword.ui \
    login.ui \
    mainwindow.ui \
    profile.ui \
    register.ui \
    saveddata.ui

DISTFILES += products_data.json


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Resource.qrc \
    res.qrc
