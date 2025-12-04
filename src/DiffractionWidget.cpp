#include "include/Visualisation/DiffractionWidget.h"
#include <QResizeEvent>
#include <QDebug>
#include <math.h>
#include <cmath>
void difractionwidget::DrawFlatWave()
{

    int height = picture.height();
    for(int i = 0; i < Wallcoords-1; i++){
        int intencity = static_cast<int>((w.GetAmplitude(i,time)/w.GetMaxAmplitude() + 1)*0.5 * 255);
        for(int j = 0; j < height; j++){
            QColor color = QColor::fromHsv(236,94,intencity);
            picture.setPixel(QPoint(i,j),color.rgb());
        }
    }
    // for(int i = 0; i < 3; i++){
    //     int intencity = static_cast<int>((w.CalcAmplitude(time, Wallcoords-1+i)/w.A + 1)*0.5 * 255);
    //     for(int j = picture.height() / 2 - gapLenght/2; j < picture.height() / 2 + gapLenght/2; j++){
    //         QColor color = QColor::fromHsv(236,94,intencity);
    //         picture.setPixelColor(QPoint(Wallcoords-1+i,j),color);
    //     }
    // }
}

void difractionwidget::DrawWall()
{

    int height = picture.height();
    QColor color = QColor::fromRgb(255,251,0,255);
    for(int i = 0; i < picture.height(); i++){
        if(i < (height/(gapsKol+1) - gapLenght/2) || (i > (height/(gapsKol+1) +gapLenght/2))){
            picture.setPixelColor(QPoint(Wallcoords-1,i),color);
            picture.setPixelColor(QPoint(Wallcoords,i),color);
            picture.setPixelColor(QPoint(Wallcoords+1,i),color);
        }
    }
}

void difractionwidget::DrawDiff()
{
    int height = picture.height();
    int width = picture.width();
    double omega_t = w.GetAngleSpeed() * time;
    double cos_wt = std::cos(omega_t);
    double sin_wt = std::sin(omega_t);
    for(int i = Wallcoords + 2; i < picture.width(); i++ ){
        for(int j = 0; j < height; j++){
            const QPointF& sums = m_precomputedData[j * width + i];
            double total_amplitude = w.GetMaxAmplitude() * (cos_wt * sums.x() + sin_wt * sums.y());
            int intencity = static_cast<int>((total_amplitude/(w.GetMaxAmplitude()*N_SOURCES) + 1)*0.5*255);
            QColor color = QColor::fromHsv(236,94,intencity);
            picture.setPixelColor(i,j,color.rgb());
        }

    }
}

void difractionwidget::RenderPicture()
{
    picture.fill(Qt::black);
    DrawWall();
    DrawFlatWave();
    DrawDiff();
}

void difractionwidget::CalcCoords()
{
    Wallcoords = picture.width() * 40 / 100;;
}


void difractionwidget::precomputeGeometricData()
{
    int w = picture.width();
    int h = picture.height();
    if (w <= 0 || h <= 0) return;

    m_precomputedData.clear();
    m_precomputedData.resize(w * h);

    double k = this->w.GetAngleSpeed() / this->w.GetSpeed();
    double source_step = gapLenght / N_SOURCES;
    int GapCoord = h / (gapsKol + 1) - gapLenght / 2;

    QVector<double> source_y_coords(N_SOURCES);
    for (int t = 0; t < N_SOURCES; ++t) {
        source_y_coords[t] = GapCoord + (t + 0.5) * source_step;
    }

    for (int i = Wallcoords + 2; i < w; ++i) {
        double dx_sq = std::pow(i - (Wallcoords + 1), 2);

        for (int j = 0; j < h; ++j) {
            double sum_cos_kr = 0.0;
            double sum_sin_kr = 0.0;

            for (int t = 0; t < N_SOURCES; ++t) {
                double dy = j - source_y_coords[t];
                double r = std::sqrt(dx_sq + dy * dy);

                double kr = k * r;
                sum_cos_kr += std::cos(kr);
                sum_sin_kr += std::sin(kr);
            }
            m_precomputedData[j * w + i] = QPointF(sum_cos_kr, sum_sin_kr);
        }
    }
}

void difractionwidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.drawImage(0,0,picture);
}

void difractionwidget::resizeEvent(QResizeEvent * event)
{
    picture = QImage(event->size(),QImage::Format_RGB32);
    CalcCoords();
    precomputeGeometricData();
    RenderPicture();
    update();
}

void difractionwidget::stopTimer()
{
    timer->stop();
}

void difractionwidget::startTimer()
{
    timer->start(16);
}

void difractionwidget::addTime()
{
    time += (1/w.GetFrequency()/100);
    RenderPicture();
    update();
}


difractionwidget::difractionwidget(const Wave &wave, QWidget *parent):QWidget(parent),w(wave)
{
    gapsKol = 1;
    gapLenght = 20;

    setMinimumSize(500,500);
    CalcCoords();
    RenderPicture();
    timer = new QTimer(this);
    timer->start(16);
    connect(timer, &QTimer::timeout,this,&difractionwidget::addTime);
}

difractionwidget::difractionwidget(QWidget *parent):QWidget(parent)
{
    gapsKol = 1;
    setMinimumSize(500,500);
    Wallcoords = 200;
    w = Wave(1,10,0);
    gapLenght = w.GetWaveLength();
    CalcCoords();
    precomputeGeometricData();
    RenderPicture();
    timer = new QTimer(this);
    timer->start(16);
    connect(timer, &QTimer::timeout,this,&difractionwidget::addTime);
}

void difractionwidget::setGapLegth(int num)
{
    if(num < 1e-4 || num > 10) return;
    gapLenght = num*w.GetMaxAmplitude();
    precomputeGeometricData();
    RenderPicture();
    update();
}

void difractionwidget::setWave(const Wave &wave)
{
    w = wave;
}

difractionwidget::~difractionwidget()
{

}



