#include "include/Graphic/IntencityGraphic.h"
#include <QPaintEvent>
#include <QPainter>
#include <QPainterPath>
#include <cmath>
#include <QDebug>

void IntencityGraphic::DrawAxis(QPainter& painter)
{

    painter.drawLine(x_coord, y_coord, x_coord + len_X,y_coord);
    painter.drawLine(x_coord-7 + len_X, y_coord- 4, x_coord + len_X,y_coord);
    painter.drawLine(x_coord-7 + len_X, y_coord+ 4, x_coord + len_X,y_coord);
    painter.drawLine(x_coord, y_coord+ len_Y/2, x_coord, y_coord - len_Y/2);
    painter.drawLine(x_coord - 4, y_coord + 7 - len_Y/2, x_coord, y_coord - len_Y/2);
    painter.drawLine(x_coord + 4, y_coord + 7 - len_Y/2, x_coord, y_coord - len_Y/2);
    // int e_X = static_cast<int>(floor(log10(fabs(Scale_X)))) + 1;
    // int e_Y = static_cast<int>(floor(log10(fabs((Scale_Y))))) + 1;

    int risks = 20;
    int dx = len_X * 9 / 10 / risks;
    int dy = len_Y* 9 /10 / risks;
    double dx_Real =  realLen_X* Scale_X / risks;
    double dy_Real = realLen_Y*Scale_Y/risks*2;


    //OX
    for(int i = 1;i <= risks; i++){
        painter.drawLine(x_coord + dx*i, y_coord - 4,x_coord + dx*i, y_coord+4);
        painter.drawText(QPoint(x_coord+dx*i - 5,y_coord+20),QString::number(dx_Real*i,'g',1));
    }
    //OY
    for(int i = 1;i <= risks/2; i++){
        painter.drawLine(x_coord + 4, y_coord - dy*i,x_coord - 4, y_coord - dy*i);
        // painter.drawText(QPoint(x- 30,y - dy*i),QString::number(dy_Real*i,'g',2));
        painter.drawText(QPoint(x_coord- 50,y_coord - dy*i),QString::number(dy_Real*i,'g',3));
    }
    for(int i = 1;i <= risks/2; i++){
        painter.drawLine(x_coord + 4, y_coord + dy*i,x_coord - 4, y_coord + dy*i);
        painter.drawText(QPoint(x_coord- 50,y_coord + dy*i),QString::number(-(dy_Real*i)));
    }
}

void IntencityGraphic::DrawGraphic(QPainter& painter)
{
    QPainterPath path;
    QPen pen;
    pen.setWidth(2);
    pen.setColor(QColor::fromRgb(147,161,27).toRgb());
    painter.setPen(pen);
    painter.drawPath(DrawWave(wave1,path));
    pen.setColor(QColor::fromRgb(57,57,175).toRgb());
    painter.setPen(pen);
    painter.drawPath(DrawWave(wave2,path));
}

void IntencityGraphic::paintEvent(QPaintEvent*)
{

    QPainter painter(this);
    QPen pen;
    pen.setColor(Qt::red);
    painter.setPen(pen);
    DrawAxis(painter);
    if(state == STATE::added){
        DrawGraphic(painter);
    }

    painter.end();
}

void IntencityGraphic::resizeEvent(QResizeEvent* event)
{
    logicResize(event->size());
    update();
}

void IntencityGraphic::logicResize(QSize size)
{
    len_X = size.width() * 8 /10;
    len_Y = size.height() * 8 / 10;
    x_coord = size.width() / 10;
    y_coord = size.height() / 10 + len_Y/2;

}

QPainterPath& IntencityGraphic::DrawWave(const Wave &wave,QPainterPath& path)
{
    path.clear();
    // qDebug() << wave1.GetPeriod();
    double dx = realLen_X * Scale_X / (len_X * 9 / 10);
    double Apix = len_Y*9/10/2 / (realLen_Y*Scale_Y);//количество пикселей в 1 метре с масштабом
    path.moveTo(QPoint(x_coord, y_coord - Apix*wave.GetIntencity(0,0)));
    for(int i = 1; i < len_X*9/10; i++){
        path.lineTo(QPoint(x_coord + i, y_coord - Apix*wave.GetIntencity(0,dx*i)));
    }
    return path;
}

void IntencityGraphic::CalcScales()
{
    int p = log10(std::max(wave1.GetPeriod(),wave2.GetPeriod())/realLen_X);
    int p1 = log10(std::max(wave1.GetMaxAmplitude(),wave2.GetMaxAmplitude())/realLen_Y)*2;
    Scale_X = pow(10,p);
    Scale_Y = pow(10,p1);
    // qDebug() << p << p1;;

}

IntencityGraphic::IntencityGraphic(QWidget *parent):GraphicInterface(parent)
{

    state = STATE::none;
    logicResize(this->size());
    len_X = 1000;
    len_Y = 1000;
    realLen_X = 1000;
    realLen_Y = 1;
    Scale_X = 1;
    Scale_Y = 1;
}

void IntencityGraphic::DrawWaves(const Wave& w1,const Wave& w2)
{
    state = STATE::added;
    wave1 = Wave(w1);
    wave2 = Wave(w2);
    CalcScales();
    update();
}

double IntencityGraphic::GetY(double x, int num) const
{
    double dx = realLen_X*Scale_X/(len_X*9/10);
    return ((num==1)?wave1.GetIntencity(0,dx*x):wave2.GetIntencity(0,dx*x));
}


IntencityGraphic::~IntencityGraphic()
{

}


