#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

class MainPage;
class testpage;
class TestingSystem;
class WaveSettings;
class InterferencePage;
class InterferenceWidget;
class WaveGraphic;
class GraphicPage;
class IntencityGraphic;
class difractionwidget;
class DiffractionPage;
class DiffModelPage;
class DiffractionModel;
class StudyPage;
class DiffractionGraphic;

class MainWindow : public QMainWindow
{
    Q_OBJECT
    QWidget* CentralWidget;
    MainPage* mainpage;
    QVBoxLayout* mainLayout;
    testpage* TestPage;
    TestingSystem* testingSys;
    WaveSettings* InterSettings;
    InterferenceWidget * InterVisualWid;
    InterferencePage* InterVisualPage;
    WaveGraphic* graphicWidget;
    GraphicPage* graphic;
    IntencityGraphic* intenceWidget;
    DiffractionGraphic* diffWidget;

    DiffractionPage* DiffVisualPage;
    difractionwidget* DiffVisualWid;

    DiffractionModel * diffModel;
    DiffModelPage * DiffSettings;

    StudyPage* study;
private slots:
    void ShowInterference();
    void ShowDiffraction();
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:

};
#endif // MAINWINDOW_H
