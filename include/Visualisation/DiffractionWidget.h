#ifndef DIFRACTIONWIDGET_H
#define DIFRACTIONWIDGET_H
#include <QWidget>
#include "include/Wave/Wave.h"
#include <QPainter>
#include <QImage>
#include <QVBoxLayout>
#include <QTimer>


class difractionwidget: public QWidget
{
    Wave w;
    int gapsKol;
    int gapLenght;
    int Wallcoords;
    int FlatWaveBorder;
    double time = 0;

    void DrawFlatWave();
    void DrawWall();
    void DrawDiff();
    void RenderPicture();
    void CalcCoords();
    QImage picture;
    int N_SOURCES = 20;
    QTimer* timer;
    QVector<QPointF> m_precomputedData;

    void precomputeGeometricData();
public slots:
    void stopTimer();
    void startTimer();
protected:
    void paintEvent(QPaintEvent*) override;
    void resizeEvent(QResizeEvent*) override;
private slots:
    void addTime();

public:
    difractionwidget(const Wave&, QWidget* parent = nullptr);
    difractionwidget(QWidget* parent = nullptr);
    void setGapsKol(int n);
    void setGapLegth(int num); //во сколько раз больше длины волны
    void setWave(const Wave&);
    ~difractionwidget();
};

#endif // DIFRACTIONWIDGET_H
