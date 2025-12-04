#ifndef INTERFERENCEWIDGET_H
#define INTERFERENCEWIDGET_H

#include <QWidget>
#include <QImage>
#include <QPointF>
#include <QTimer>
#include <QVector>
#include "include/Wave/Wave.h"
#include <QCloseEvent>

class InterferenceWidget : public QWidget
{
    Q_OBJECT

public:
    explicit InterferenceWidget(QWidget *parent = nullptr);
    void setWaves(const Wave&, const Wave&);
public slots:
    void setSourceDistance(int distance);
    void stopTimer();
    void startTimer();

private slots:
    void animate();
    void AddTimer();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
private:
    void renderPattern();
    void precomputeValues();

    QImage m_image;
    QTimer *m_animationTimer;

    QPointF m_source1;
    QPointF m_source2;
    double m_time;

    Wave wave1;
    Wave wave2;


    QVector<double> m_precomputedDist1;
    QVector<double> m_precomputedDist2;
signals:
    void CLOSED();
};

#endif // INTERFERENCEWIDGET_H
