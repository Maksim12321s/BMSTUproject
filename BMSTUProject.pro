QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/DiffModelPage.cpp \
    src/DiffStudyPage.cpp \
    src/DiffWaveModel.cpp \
    src/GraphicInterface.cpp \
    src/IntencityGraphic.cpp \
    src/InterStudyPage.cpp \
    src/LearnPage.cpp \
    src/MainPage.cpp \
    src/QuestionWidget.cpp \
    src/TestWidget.cpp \
    src/TestWidgetInterface.cpp \
    src/TestingSystem.cpp \
    src/WaveModelSettingPage.cpp \
    src/main.cpp \
    src/mainwindow.cpp \
    src/DiffractionGraphic.cpp \
    src/DiffractionVisualPage.cpp \
    src/DiffractionWidget.cpp \
    src/GraphicPage.cpp \
    src/InterferenceGraphic.cpp \
    src/InterferenceVisualPage.cpp \
    src/InterferenceWidget.cpp \
    src/TestPage.cpp \
    src/Wave.cpp \
    src/WaveModelSetting.cpp \
    src/test.cpp

HEADERS += \
    include/Graphic/DiffractionGraphic.h \
    include/Graphic/GraphicInterface.h \
    include/Graphic/IntencityGraphic.h \
    include/Graphic/InterferenceGraphic.h \
    include/StudyRepo/DiffStudyPage.h \
    include/StudyRepo/InterStudyPage.h \
    include/StudyRepo/LearnPage.h \
    include/TestingSys/QuestionWidget.h \
    include/TestingSys/TestInterface.h \
    include/TestingSys/TestWidget.h \
    include/TestingSys/TestWidgetInterface.h \
    include/TestingSys/TestingSystem.h \
    include/TestingSys/test.h \
    include/Visualisation/DiffractionWidget.h \
    include/Visualisation/InterferenceWidget.h \
    include/Wave/DiffWaveModel.h \
    include/Wave/Wave.h \
    include/Wave/WaveModelSetting.h \
    include/pages/DiffModelPage.h \
    include/pages/DiffractionVisualPage.h \
    include/pages/GraphicPage.h \
    include/pages/InterferenceVisualPage.h \
    include/pages/MainPage.h \
    include/pages/TestPage.h \
    include/pages/WaveModelSetting.h \
    include/pages/WaveModelSettingPage.h \
    include/pages/mainwindow.h \
    src/LearnPage.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
