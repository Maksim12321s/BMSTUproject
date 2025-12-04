#include "include/Visualisation/InterferenceWidget.h"
#include <QPainter>
#include <QResizeEvent>
#include <cmath>
#include <QLineF>


InterferenceWidget::InterferenceWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(500, 500);

    wave1 = wave2 = Wave(10,10,0);
    m_animationTimer = new QTimer(this);
    connect(m_animationTimer, &QTimer::timeout, this, &InterferenceWidget::animate);
    m_animationTimer->start(16);
    setSourceDistance(20);

}

void InterferenceWidget::setWaves(const Wave &w1, const Wave &w2)
{
    if(wave1.GetFrequency() < 1e-5 || wave2.GetFrequency() < 1e-5) return;
    wave1 = Wave(w1);
    wave2 = Wave(w2);
    qDebug() << w1.GetMaxAmplitude() << w1.GetMaxAmplitude();
    update();
}

void InterferenceWidget::animate()
{
    m_time += (1/wave1.GetFrequency()/75);
    renderPattern();
    update();
}

void InterferenceWidget::AddTimer()
{
    m_time += (1/wave1.GetFrequency()/75);
}


void InterferenceWidget::setSourceDistance(int distance)
{
    int centerX = width() / 2;
    int centerY = height() / 2;
    m_source1 = QPointF(centerX - distance / 2.0, centerY);
    m_source2 = QPointF(centerX + distance / 2.0, centerY);
    precomputeValues();
    renderPattern();
    update();
}

void InterferenceWidget::stopTimer()
{
    m_animationTimer->stop();
}

void InterferenceWidget::startTimer()
{
    m_animationTimer->start(15);
}

void InterferenceWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.drawImage(0, 0, m_image);
}

void InterferenceWidget::resizeEvent(QResizeEvent *event)
{
    m_image = QImage(event->size(), QImage::Format_RGB32);
    setSourceDistance(QLineF(m_source1, m_source2).length());
}


void InterferenceWidget::precomputeValues()
{
    if (width() == 0 || height() == 0) return;

    int numPixels = width() * height();
    m_precomputedDist1.resize(numPixels);
    m_precomputedDist2.resize(numPixels);

    for (int y = 0; y < height(); ++y) {
        for (int x = 0; x < width(); ++x) {
            QPointF currentPoint(x, y);
            int index = y * width() + x;
            m_precomputedDist1[index] = wave1.GetK() * QLineF(m_source1, currentPoint).length();
            m_precomputedDist2[index] = wave2.GetK() * QLineF(m_source2, currentPoint).length();
        }
    }
}

void InterferenceWidget::renderPattern()
{
    if (m_image.isNull() || wave1.GetMaxAmplitude() < 1e-6) return;

    double maxPossibleAmplitude = wave1.GetMaxAmplitude()  + wave2.GetMaxAmplitude();
    int w = m_image.width();
    int h = m_image.height();
    double omega_t1 = 2.0 * M_PI * wave1.GetAngleSpeed() * m_time;
    double omega_t2 = 2.0 * M_PI * wave2.GetAngleSpeed() * m_time;

    for (int y = 0; y < h; ++y) {
        QRgb *scanLine = reinterpret_cast<QRgb *>(m_image.scanLine(y));
        for (int x = 0; x < w; ++x) {
            int index = y * w + x;

            double val1 = wave1.GetMaxAmplitude() * std::cos(omega_t1 - m_precomputedDist1[index] + wave1.GetPhase());
            double val2 = wave2.GetMaxAmplitude() * std::cos(omega_t2 - m_precomputedDist2[index] + wave2.GetPhase());

            double totalValue = val1 + val2;

            int intensity = static_cast<int>(((totalValue / maxPossibleAmplitude) + 1.0) * 0.5 * 255.0);
            intensity = qBound(0, intensity, 255);

            QColor color = QColor::fromHsv(180, 255, intensity);
            scanLine[x] = color.rgb();
        }
    }
}
