#ifndef INTERFERENCEGRAPHIC_H
#define INTERFERENCEGRAPHIC_H
#include <QWidget>
#include "GraphicInterface.h"
#include "include/Wave/Wave.h"


class WaveGraphic: public GraphicInterface{
    Q_OBJECT
private:
    Wave wave1;
    Wave wave2;
    enum class STATE{none, added};
    STATE state;
protected:
    void DrawAxis(QPainter& painter) override;
    void DrawGraphic(QPainter& painter) override;
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void logicResize(QSize size);
    QPainterPath& DrawWave(const Wave&, QPainterPath&);
    void CalcScales();
public:
    WaveGraphic(QWidget* parent = nullptr);
    void DrawWaves(const Wave& wave1, const Wave& wave2);
    double GetY(double x, int num) const override;
    ~WaveGraphic() override;
};

#endif
