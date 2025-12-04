#ifndef DIFFRACTIONGRAPHIC_H
#define DIFFRACTIONGRAPHIC_H
#include <QWidget>
#include "GraphicInterface.h"
#include "include/Wave/Wave.h"


class DiffractionGraphic: public GraphicInterface{
    Q_OBJECT
private:
    Wave wave1;
    enum class STATE{none, added};
    STATE state;
    double GapLength;
protected:
    void DrawAxis(QPainter& painter) override;
    void DrawGraphic(QPainter& painter) override;
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void logicResize(QSize size);
    QPainterPath& DrawPart1(QPainterPath& path);
    QPainterPath& DrawPart2(QPainterPath& path);

    QPainterPath& DrawWave(const Wave&, QPainterPath&);
    void CalcScales();
public:
    DiffractionGraphic(QWidget* parent = nullptr);
    void DrawWaves(const Wave& wave1);
    double GetY(double x, int num) const override;


    void SetGapLength(double Gap);

    ~DiffractionGraphic() override;
};

#endif
