#ifndef GRAPHICPAGE_H
#define GRAPHICPAGE_H


#include <QWidget>
#include <QPushButton>
#include <QFrame>
#include <QVBoxLayout>
#include <QLabel>
#include <QHBoxLayout>
#include <QToolBar>
#include "include/Graphic/GraphicInterface.h"
#include <QAction>
#include <QObject>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QPainter>

class GraphicPage: public QWidget
{
    double Scale_X = 1;
    double Scale_Y = 1;

    QToolBar * tools;
    QHBoxLayout * main;
    GraphicInterface *graphic;

    QVBoxLayout* aside;
    QPushButton* addCursors;
    QPushButton* deleteCursors;
    QAction* addX;
    QAction* addY;
    QAction* minX;
    QAction* minY;

    QWidget* graphicInfo;
    QLabel* deltaX;
    QLabel* deltaY;
    QLabel* X1;
    QLabel* X2;
    QLabel* Y1;
    QLabel* Y2;
    QVBoxLayout* Layoutinfo;

    void DrawCursors(QPainter& painter);
    void CalcCurs();
    enum class States{none,placed,replace,deleted};
    enum class DrugStates{released,pressed};
    enum class MouseButton{right,left,none};
    enum class WaveNum{first, second, none};
    DrugStates drug = DrugStates::released;
    MouseButton mouse = MouseButton::none;
    int Cur1_pos;
    WaveNum wave = WaveNum::none;
    int Cur2_pos;
    States state;
    int lenCurs;
    int start;
    int end;
    void SetLabels();

    QPushButton* firstWave;
    QPushButton* secondWave;
    QHBoxLayout* selectwave;


protected:
    void paintEvent(QPaintEvent*) override;
    void resizeEvent(QResizeEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;
private slots:
    void AddScale();
    void AddCursors();
    void DeleteCursors();
    void SelectGraphic();
public:
    void SetGraphic(GraphicInterface*);
    explicit GraphicPage(GraphicInterface*,QWidget* parent = nullptr);
    ~GraphicPage();
};

#endif // GRAPHICPAGE_H
