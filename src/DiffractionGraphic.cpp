#include "include/Graphic/DiffractionGraphic.h"
#include <QPaintEvent>
#include <QPainter>
#include <QPainterPath>
#include <cmath>
#include <QDebug>

void DiffractionGraphic::DrawAxis(QPainter& painter)
{

    painter.drawLine(x_coord-len_X/2,y_coord,x_coord + len_X/2,y_coord);
    painter.drawLine(x_coord+len_X/2 - 7,y_coord+5,x_coord + len_X/2,y_coord);
    painter.drawLine(x_coord+len_X/2 - 7,y_coord -5,x_coord + len_X/2,y_coord);
    painter.drawLine(x_coord,y_coord,x_coord,y_coord-len_Y);
    painter.drawLine(x_coord + 5,y_coord - len_Y+7,x_coord,y_coord-len_Y);
    painter.drawLine(x_coord - 5,y_coord - len_Y+7,x_coord,y_coord-len_Y);
    int risks = 20;
    int dx = len_X * 9 / 10 / risks;
    int dy = len_Y* 9 /10 / risks;
    double dx_Real =  realLen_X* Scale_X / risks;
    double dy_Real = realLen_Y*Scale_Y/risks*2;


    //OX
    // for(int i = 1;i <= risks; i++){
    //     painter.drawLine(x_coord + dx*i, y_coord - 4,x_coord + dx*i, y_coord+4);
    //     painter.drawText(QPoint(x_coord+dx*i - 5,y_coord+20),QString::number(dx_Real*i,'g',1));
    // }
    //OY
    // for(int i = 1; i<= risks; i++){
    // }
}

void DiffractionGraphic::DrawGraphic(QPainter& painter)
{
    QPainterPath path;
    QPen pen;
    pen.setWidth(2);
    pen.setColor(QColor::fromRgb(147,161,27).toRgb());
    painter.setPen(pen);
    // painter.drawPath(DrawWave(wave1,path));
    painter.drawPath(DrawPart1(path));
    painter.drawPath(DrawPart2(path));
}

void DiffractionGraphic::paintEvent(QPaintEvent*)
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

void DiffractionGraphic::resizeEvent(QResizeEvent* event)
{
    logicResize(event->size());
    update();
}

void DiffractionGraphic::logicResize(QSize size)
{
    len_X = size.width() * 8 /10;
    len_Y = size.height() * 7/10;
    x_coord = size.width() / 10 + len_X/2;
    y_coord = size.height() / 10 + size.height() * 7 / 10;

}

QPainterPath &DiffractionGraphic::DrawPart1(QPainterPath &path)
{
    path.clear();
    double N = 10;
    double dx = realLen_X * Scale_X / (len_X * 8 / 10);
    double Apix = len_Y*9/10 / (realLen_Y*Scale_Y);//количество пикселей в 1 метре с масштабом
    double d = 2*GapLength;

    double start = -0.0001;
    double delta = 0.5*wave1.GetK()*d*(start);
    double u = 0.5*wave1.GetK()*GapLength*(start);
    double sin_u = sin(u) / u;
    double sin_p = sin(delta*N)/delta;
    path.moveTo(x_coord,y_coord - Apix*sin_u*sin_u*sin_p*sin_p);
    for(int i = 0; i < len_X; i++){
        delta = 0.5*wave1.GetK()*d*(start + dx*i);
        u = 0.5*wave1.GetK()*GapLength*(start + dx*i);
        sin_u = sin(u) / u;
        sin_p = sin(delta*N)/delta;
        path.lineTo(x_coord + i, y_coord - Apix*sin_u*sin_u*sin_p*sin_p);
        // qDebug() << x_coord - len_X/2 + i << y_coord - Apix*sin_u*sin_u*sin_p*sin_p;
    }
    return path;

}

QPainterPath &DiffractionGraphic::DrawPart2(QPainterPath &path)
{

    path.clear();
    double N = 10;
    double dx = realLen_X * Scale_X / (len_X * 8 / 10);
    double Apix = len_Y*9/10 / (realLen_Y*Scale_Y);//количество пикселей в 1 метре с масштабом
    double d = 2*GapLength;

    double start = 0.0001;
    double delta = 0.5*wave1.GetK()*d*(start);
    double u = 0.5*wave1.GetK()*GapLength*(start);
    double sin_u = sin(u) / u;
    double sin_p = sin(delta*N)/delta;
    path.moveTo(x_coord,y_coord - Apix*sin_u*sin_u*sin_p*sin_p);
    for(int i = 0; i < len_X; i++){
        delta = 0.5*wave1.GetK()*d*(start - dx*i);
        u = 0.5*wave1.GetK()*GapLength*(start - dx*i);
        sin_u = sin(u) / u;
        sin_p = sin(delta*N)/delta;
        path.lineTo(x_coord - i, y_coord - Apix*sin_u*sin_u*sin_p*sin_p);
        // qDebug() << x_coord - len_X/2 + i << y_coord - Apix*sin_u*sin_u*sin_p*sin_p;
    }
    return path;
}

QPainterPath& DiffractionGraphic::DrawWave(const Wave &wave,QPainterPath& path)
{
    path.clear();
    double N = 500;
    double dx = realLen_X * Scale_X / (len_X * 8 / 10);
    double Apix = len_Y*9/10 / (realLen_Y*Scale_Y);//количество пикселей в 1 метре с масштабом
    double d = 2*GapLength;

    double start = -1;
    double delta = 0.5*wave.GetK()*d*(-1);
    double u = 0.5*wave.GetK()*GapLength*(-1);
    double sin_u = sin(u) / u;
    double sin_p = sin(delta*N)/delta;
    path.moveTo(x_coord - len_X/2,y_coord - Apix*sin_u*sin_u*sin_p*sin_p);
    for(int i =1 ; i < 2*len_X; i++){
        delta = 0.5*wave.GetK()*d*(start + dx*i);
        u = 0.5*wave.GetK()*GapLength*(start + dx*i);
        sin_u = sin(u) / u;
        sin_p = sin(delta*N)/delta;
        path.lineTo(x_coord - len_X/2 + i, y_coord - Apix*sin_u*sin_u*sin_p*sin_p);
        qDebug() << x_coord - len_X/2 + i << y_coord - Apix*sin_u*sin_u*sin_p*sin_p;
    }
    return path;
}

void DiffractionGraphic::CalcScales()
{
    int p = log10(wave1.GetPeriod())/realLen_X;
    int p1 = log10(wave1.GetMaxAmplitude()/realLen_Y)*2;
    Scale_X = pow(10,p);
    Scale_Y = pow(10,p1);
    // qDebug() << p << p1;;

}

DiffractionGraphic::DiffractionGraphic(QWidget *parent):GraphicInterface(parent)
{

    state = STATE::none;
    logicResize(this->size());
    // len_X = 1000;
    // len_Y = 1000;
    realLen_X = 1;
    realLen_Y = 1;
    Scale_X = 1;
    Scale_Y = 1;
}

void DiffractionGraphic::DrawWaves(const Wave &w1)
{
    state = STATE::added;
    wave1 = w1;
    realLen_X = 1;
    realLen_Y = 1;
    // CalcScales();
    GapLength = wave1.GetWaveLength();

    update();
}

double DiffractionGraphic::GetY(double x, int num) const
{
    double dx = realLen_X*Scale_X/(len_X*8/10);
    return ((num==1)?wave1.GetAmplitude(dx*x,0):wave1.GetAmplitude(dx*x,0));
}

void DiffractionGraphic::SetGapLength(double Gap)
{
    GapLength = Gap;
    update();
}





DiffractionGraphic::~DiffractionGraphic()
{

}

