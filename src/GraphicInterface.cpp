#include "include/Graphic/GraphicInterface.h"


GraphicInterface::GraphicInterface(QWidget *parent):QWidget(parent)
{

}

double GraphicInterface::GetRealX(double x)
{
    double dx = realLen_X*Scale_X/len_X;
    return dx*x;
}

void GraphicInterface::SetScale(double x, double y)
{

    if(x <= 0 || y <= 0) return;
    Scale_X = x;
    Scale_Y = y;
    update();
}

double GraphicInterface::GetScaleX() const
{
    return Scale_X;
}

double GraphicInterface::GetScaleY() const
{
    return Scale_Y;
}

QPoint GraphicInterface::GetStartCoords() const
{
    return QPoint(x_coord,y_coord);
}

QPair<int, int> GraphicInterface::GetLen() const
{
    return QPair<int,int>(len_X,len_Y);
}
