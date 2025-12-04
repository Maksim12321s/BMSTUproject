#ifndef INTERFACEGRAPHIC_H
#define INTERFACEGRAPHIC_H
#include <QWidget>

class GraphicInterface:public QWidget{
protected:
    int x_coord; //center x
    int y_coord; //center y
    int len_X;
    int len_Y;
    double realLen_X;
    double realLen_Y;
    double Scale_X;
    double Scale_Y;
    virtual void DrawAxis(QPainter& painter) = 0;
    virtual void DrawGraphic(QPainter& painter) = 0;
    virtual void paintEvent(QPaintEvent* event) =0;
    virtual void resizeEvent(QResizeEvent* event) =0;
public:
    GraphicInterface(QWidget* parent = nullptr);
    virtual double GetY(double x, int num) const = 0;
    double GetRealX(double x);

    void SetScale(double x, double y);
    QPoint GetStartCoords() const;
    QPair<int,int> GetLen() const;
    double GetScaleX() const;
    double GetScaleY() const;
    virtual ~GraphicInterface() = default;
};

#endif
