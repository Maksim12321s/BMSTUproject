#include "include/StudyRepo/DiffStudyPage.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QFont>
#include <QPainter>
#include <QPixmap>
#include <cmath>
#include <QPainterPath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

DiffStudyPage::DiffStudyPage(QWidget *parent) : QWidget(parent)
{

    this->setStyleSheet("background-color: #2b2b2b; color: #ffffff;");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 20, 20, 20);

    QLabel *titleLabel = new QLabel("Дифракция Фраунгофера на щели", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setWordWrap(true);
    layout->addWidget(titleLabel);


    QLabel *introLabel = new QLabel(
        "<p style='font-size: 14px; line-height: 1.4; text-align: justify;'>"
        "Рассмотрим бесконечную щель шириной <b>b</b>, на которую нормально падает "
        "плоская монохроматическая волна. Дифракционная картина наблюдается на удаленном экране "
        "(в фокальной плоскости линзы)."
        "</p>", this);
    introLabel->setWordWrap(true);
    layout->addWidget(introLabel);

    addSeparator(layout);


    QLabel *graphTitle = new QLabel("Распределение интенсивности:", this);
    graphTitle->setStyleSheet("font-weight: bold; font-size: 16px; color: #4dabf7;");
    layout->addWidget(graphTitle);

    QLabel *imageLabel = new QLabel(this);
    QPixmap graphPix = generateIntensityGraph(600, 250);
    imageLabel->setPixmap(graphPix);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setStyleSheet("border: 1px solid #444; border-radius: 5px; margin: 5px;");
    layout->addWidget(imageLabel);

    QLabel *graphDesc = new QLabel(
        "<span style='font-size: 12px; color: #aaaaaa;'>"
        "Рис. 1. Зависимость интенсивности от угла дифракции. Центральный пик (k=0) самый яркий."
        "</span>", this);
    graphDesc->setAlignment(Qt::AlignCenter);
    layout->addWidget(graphDesc);

    addSeparator(layout);

    QLabel *mathTitle = new QLabel("Математическое описание:", this);
    mathTitle->setStyleSheet("font-weight: bold; font-size: 16px; color: #aaaaaa;");
    layout->addWidget(mathTitle);

    QLabel *intensityText = new QLabel(
        "<p style='font-size: 14px;'>Интенсивность света <i>I</i> под углом &theta; определяется формулой:</p>", this);
    layout->addWidget(intensityText);


    QFrame *formulaFrame = new QFrame(this);
    formulaFrame->setStyleSheet("background-color: #383838; border-radius: 8px; padding: 10px;");
    QVBoxLayout *fLayout = new QVBoxLayout(formulaFrame);

    QLabel *mainFormula = new QLabel(this);

    mainFormula->setText(
        "<table border='0' cellspacing='0' cellpadding='0' width='100%'>"
        "<tr><td align='center'>"
        "<table cellspacing='0' cellpadding='0'>"
        "<tr>"
        // Левая часть: I(theta) = I0 * (
        "<td valign='middle' style='font-size: 18px; padding-right: 5px; font-family: Serif;'>"
        "I(&theta;) = I<sub>0</sub> &middot; <span style='font-size: 28px;'>(</span>"
        "</td>"

        // Дробь: sin(u) / u
        "<td valign='middle' align='center'>"
        "<table cellspacing='0' cellpadding='0'>"
        "<tr><td align='center' style='font-size: 18px; font-family: Serif; padding-bottom: 2px; border-bottom: 2px solid white;'>sin(u)</td></tr>"
        "<tr><td align='center' style='font-size: 18px; font-family: Serif; padding-top: 2px;'>u</td></tr>"
        "</table>"
        "</td>"

        // Правая часть: )^2
        "<td valign='middle' style='font-size: 18px; padding-left: 5px; font-family: Serif;'>"
        "<span style='font-size: 28px;'>)</span><sup>2</sup>"
        "</td>"
        "</tr>"
        "</table>"
        "</td></tr>"
        "</table>"
        );
    fLayout->addWidget(mainFormula);

    QLabel *uDefinitionText = new QLabel("<br>Где параметр <b>u</b> равен:", formulaFrame);
    uDefinitionText->setStyleSheet("font-size: 14px;");
    fLayout->addWidget(uDefinitionText);

    QLabel *uFormula = new QLabel(this);
    uFormula->setText(
        "<table border='0' cellspacing='0' cellpadding='0' width='100%'>"
        "<tr><td align='center'>"
        "<table cellspacing='0' cellpadding='0'>"
        "<tr>"
        // u = pi *
        "<td valign='middle' style='font-size: 18px; padding-right: 5px; font-family: Serif;'>"
        "u = &pi; &middot;"
        "</td>"
        // Дробь
        "<td valign='middle' align='center'>"
        "<table cellspacing='0' cellpadding='0'>"
        "<tr><td align='center' style='font-size: 18px; font-family: Serif; padding-bottom: 2px; border-bottom: 2px solid white;'>b &middot; sin &theta;</td></tr>"
        "<tr><td align='center' style='font-size: 18px; font-family: Serif; padding-top: 2px;'>&lambda;</td></tr>"
        "</table>"
        "</td>"
        "</tr>"
        "</table>"
        "</td></tr>"
        "</table>"
        );
    fLayout->addWidget(uFormula);
    layout->addWidget(formulaFrame);

    addSeparator(layout);

    // --- Условия минимумов ---
    QLabel *minTitle = new QLabel("Условие минимумов:", this);
    minTitle->setStyleSheet("font-weight: bold; font-size: 16px; color: #e57373;");
    layout->addWidget(minTitle);

    QLabel *minDesc = new QLabel(
        "<p style='font-size: 14px;'>"
        "Минимумы интенсивности (темные полосы) наблюдаются, когда числитель дроби обращается в ноль (sin u = 0), "
        "но u &ne; 0."
        "</p>", this);
    minDesc->setWordWrap(true);
    layout->addWidget(minDesc);

    QFrame *minFrame = new QFrame(this);
    minFrame->setStyleSheet("background-color: #383838; border-radius: 8px; padding: 10px;");
    QVBoxLayout *minLayout = new QVBoxLayout(minFrame);

    QLabel *minFormula = new QLabel(
        "<div style='font-size: 18px; font-family: monospace; font-weight: bold; text-align: center; color: #ffffff;'>"
        "b &middot; sin &theta; = k &middot; &lambda;"
        "</div>", minFrame);

    QLabel *minLegend = new QLabel(
        "<span style='color: #cccccc; font-size: 13px;'>"
        "k = &plusmn;1, &plusmn;2, &plusmn;3... (целые числа, кроме 0)<br>"
        "k = 0 соответствует главному максимуму."
        "</span>", minFrame);

    minLayout->addWidget(minFormula);
    minLayout->addWidget(minLegend);
    layout->addWidget(minFrame);

    layout->addStretch();
}

DiffStudyPage::~DiffStudyPage()
{

}

void DiffStudyPage::addSeparator(QVBoxLayout *layout)
{
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    line->setStyleSheet("background-color: #555555; margin-top: 15px; margin-bottom: 15px;");
    layout->addWidget(line);
}

QPixmap DiffStudyPage::generateIntensityGraph(int width, int height)
{
    QPixmap pixmap(width, height);
    pixmap.fill(QColor("#1e1e1e"));

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Оси
    painter.setPen(QPen(QColor("#888888"), 1));
    painter.drawLine(0, height - 20, width, height - 20);
    painter.drawLine(width / 2, 0, width / 2, height);

    double xMin = -4.0 * M_PI;
    double xMax = 4.0 * M_PI;
    double scaleX = width / (xMax - xMin);
    double scaleY = (height - 40);

    QPainterPath path;
    bool firstPoint = true;

    painter.setPen(QPen(QColor("#00e5ff"), 2));

    for (int i = 0; i < width; ++i) {
        double u = xMin + i * (xMax - xMin) / width;
        double intensity = 0.0;
        if (std::abs(u) < 1e-6) {
            intensity = 1.0;
        } else {
            double sinc = std::sin(u) / u;
            intensity = sinc * sinc;
        }

        double py = (height - 20) - intensity * scaleY;

        if (firstPoint) {
            path.moveTo(i, py);
            firstPoint = false;
        } else {
            path.lineTo(i, py);
        }
    }

    QPainterPath fillPath = path;
    fillPath.lineTo(width, height - 20);
    fillPath.lineTo(0, height - 20);
    fillPath.closeSubpath();

    QColor fillColor("#00e5ff");
    fillColor.setAlpha(50);
    painter.fillPath(fillPath, QBrush(fillColor));

    painter.drawPath(path);

    painter.setPen(QColor("#ffffff"));
    painter.drawText(width/2 + 5, 15, "I/I₀");
    painter.drawText(width - 20, height - 25, "u");

    return pixmap;
}
