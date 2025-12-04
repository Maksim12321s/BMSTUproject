#include "include/StudyRepo/InterStudyPage.h"
#include <QPainterPath>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QFont>
#include <QPainter>
#include <QPixmap>
#include <QImage>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

InterLearnPage::InterLearnPage(QWidget *parent) : QWidget(parent)
{
    this->setStyleSheet("background-color: #2b2b2b; color: #ffffff;");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 20, 20, 20);


    QLabel *mainTitle = new QLabel("Интерференция света", this);
    QFont titleFont = mainTitle->font();
    titleFont.setPointSize(22);
    titleFont.setBold(true);
    mainTitle->setFont(titleFont);
    mainTitle->setAlignment(Qt::AlignCenter);
    layout->addWidget(mainTitle);

    QLabel *defLabel = new QLabel(
        "<p style='font-size: 14px; line-height: 1.4; text-align: justify;'>"
        "<b>Интерференция</b> — это явление наложения двух или более <i>когерентных</i> волн, "
        "приводящее к перераспределению энергии колебаний в пространстве (чередование максимумов и минимумов интенсивности)."
        "</p>", this);
    defLabel->setWordWrap(true);
    layout->addWidget(defLabel);
    QFrame *generalFrame = new QFrame(this);
    generalFrame->setStyleSheet("background-color: #383838; border-radius: 8px; padding: 10px;");
    QVBoxLayout *genLayout = new QVBoxLayout(generalFrame);

    QLabel *genTitle = new QLabel("Условия интерференции (разность хода &Delta;):", generalFrame);
    genTitle->setStyleSheet("color: #aaaaaa; font-weight: bold;");
    genLayout->addWidget(genTitle);

    QLabel *genFormulas = new QLabel(this);
    genFormulas->setText(
        "<table width='100%'>"
        "<tr>"
        "<td align='center' style='padding: 10px;'>"
        "<b style='color: #81c784; font-size: 16px;'>Максимум:</b><br>"
        "<span style='font-family: monospace; font-size: 16px;'>&Delta; = k &middot; &lambda;</span>"
        "</td>"
        "<td align='center' style='padding: 10px;'>"
        "<b style='color: #e57373; font-size: 16px;'>Минимум:</b><br>"
        "<span style='font-family: monospace; font-size: 16px;'>&Delta; = (2k+1) &middot; &lambda;/2</span>"
        "</td>"
        "</tr>"
        "</table>"
        );
    genLayout->addWidget(genFormulas);
    layout->addWidget(generalFrame);

    addSeparator(layout);


    QLabel *newtonTitle = new QLabel("Кольца Ньютона", this);
    QFont subTitleFont = newtonTitle->font();
    subTitleFont.setPointSize(18);
    subTitleFont.setBold(true);
    newtonTitle->setFont(subTitleFont);
    newtonTitle->setStyleSheet("color: #4dabf7; margin-top: 10px;");
    layout->addWidget(newtonTitle);

    QLabel *newtonDef = new QLabel(
        "<p style='font-size: 14px; line-height: 1.4; text-align: justify;'>"
        "Классический пример интерференции в тонких пленках. Наблюдается при отражении света "
        "от воздушного зазора между плоской стеклянной пластиной и плосковыпуклой линзой "
        "большого радиуса кривизны."
        "</p>", this);
    newtonDef->setWordWrap(true);
    layout->addWidget(newtonDef);


    QLabel *schematicLabel = new QLabel(this);
    QPixmap schematicPix = generateSchematic(500, 320);
    schematicLabel->setPixmap(schematicPix);
    schematicLabel->setAlignment(Qt::AlignCenter);
    schematicLabel->setStyleSheet("border: 1px solid #555; border-radius: 5px; margin-top: 10px; margin-bottom: 5px;");
    layout->addWidget(schematicLabel);

    QLabel *schemaDesc = new QLabel(
        "<span style='font-size: 12px; color: #aaaaaa;'>"
        "Рис. 1. Геометрия установки. R — радиус линзы, r<sub>m</sub> — радиус кольца, &delta;<sub>m</sub> — толщина зазора."
        "</span>", this);
    schemaDesc->setAlignment(Qt::AlignCenter);
    layout->addWidget(schemaDesc);

    QLabel *mathTitle = new QLabel("Геометрия и вывод формул:", this);
    mathTitle->setStyleSheet("font-weight: bold; font-size: 16px; color: #aaaaaa; margin-top: 10px;");
    layout->addWidget(mathTitle);

    QLabel *geomText = new QLabel(
        "<p style='font-size: 14px; text-align: justify;'>"
        "Из прямоугольного треугольника (см. рис.) по теореме Пифагора:<br>"
        "R<sup>2</sup> = (R &minus; &delta;<sub>m</sub>)<sup>2</sup> + r<sub>m</sub><sup>2</sup>.<br>"
        "Учитывая, что &delta;<sub>m</sub> очень мало (&delta;<sup>2</sup> &approx; 0), получаем связь:"
        "</p>", this);
    layout->addWidget(geomText);


    QLabel *deltaFormula = new QLabel(
        "<div style='font-size: 16px; font-weight: bold; text-align: center; margin: 5px;'>"
        "r<sub>m</sub><sup>2</sup> = 2 &middot; R &middot; &delta;<sub>m</sub>"
        "</div>", this);
    layout->addWidget(deltaFormula);

    QLabel *pathDiffText = new QLabel(
        "<p style='font-size: 14px; text-align: justify;'>"
        "Оптическая разность хода &Delta; складывается из двойного прохода луча через зазор (2&delta;<sub>m</sub>) "
        "и потери полволны (&lambda;/2) при отражении от пластины (оптически более плотной среды):<br>"
        "<b>&Delta; = 2&delta;<sub>m</sub> + &lambda;/2</b>"
        "</p>", this);
    pathDiffText->setWordWrap(true);
    layout->addWidget(pathDiffText);


    QFrame *finalFrame = new QFrame(this);
    finalFrame->setStyleSheet("background-color: #383838; border-radius: 8px; padding: 10px;");
    QVBoxLayout *finalLayout = new QVBoxLayout(finalFrame);


    QLabel *darkTitle = new QLabel("Радиусы темных колец (минимумы):", finalFrame);
    darkTitle->setStyleSheet("color: #e57373; font-weight: bold;");
    finalLayout->addWidget(darkTitle);

    QLabel *darkFormula = new QLabel(
        "<div style='font-size: 18px; font-family: Serif; text-align: center; margin-bottom: 10px;'>"
        "r<sub>m</sub> = &radic;<span style='text-decoration: overline;'>m &middot; &lambda; &middot; R</span>"
        "</div>", finalFrame);
    finalLayout->addWidget(darkFormula);

    QLabel *darkLegend = new QLabel("<span style='color:#ccc; font-size:12px;'>m = 0, 1, 2... (центр темный)</span>", finalFrame);
    finalLayout->addWidget(darkLegend);


    QFrame *sep = new QFrame();
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("background-color: #555;");
    finalLayout->addWidget(sep);


    QLabel *brightTitle = new QLabel("Радиусы светлых колец (максимумы):", finalFrame);
    brightTitle->setStyleSheet("color: #81c784; font-weight: bold; margin-top: 5px;");
    finalLayout->addWidget(brightTitle);

    QLabel *brightFormula = new QLabel(this);
    brightFormula->setText(
        "<table width='100%'><tr><td align='center'>"
        "<div style='font-size: 18px; font-family: Serif;'>"
        "r<sub>m</sub> = &radic;<span style='text-decoration: overline;'>"
        "(m &minus; 0.5) &middot; &lambda; &middot; R"
        "</span>"
        "</div>"
        "</td></tr></table>"
        );
    finalLayout->addWidget(brightFormula);

    QLabel *brightLegend = new QLabel("<span style='color:#ccc; font-size:12px;'>m = 1, 2, 3...</span>", finalFrame);
    finalLayout->addWidget(brightLegend);

    layout->addWidget(finalFrame);
    layout->addStretch();
}

InterLearnPage::~InterLearnPage()
{

}

QPixmap InterLearnPage::generateSchematic(int width, int height)
{
    QPixmap pixmap(width, height);
    pixmap.fill(QColor("#1e1e1e"));

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);


    double centerX = width / 2.0 + 40;
    double groundY = height - 50.0;
    double R_visual = 300.0;

    double Cy = groundY - R_visual;
    QPointF pC(centerX, Cy);
    QPointF pO(centerX, groundY);

    double r_val = 130.0;
    double vertLeg = std::sqrt(R_visual * R_visual - r_val * r_val);

    double A_prime_y = Cy + vertLeg;
    QPointF pA_prime(centerX - r_val, A_prime_y);
    QPointF pO_prime(centerX, A_prime_y);
    QPointF pA(centerX - r_val, groundY);

    QLinearGradient plateGrad(0, groundY, 0, height);
    plateGrad.setColorAt(0, QColor(60, 90, 140, 150));
    plateGrad.setColorAt(1, QColor(30, 40, 60, 50));
    painter.fillRect(0, groundY, width, height - groundY, plateGrad);


    painter.setPen(QPen(QColor("#64b5f6"), 2));
    painter.drawLine(0, groundY, width, groundY);

    QPainterPath lensPath;
    QRectF circleRect(centerX - R_visual, Cy - R_visual, R_visual * 2, R_visual * 2);
    lensPath.arcMoveTo(circleRect, 240);
    lensPath.arcTo(circleRect, 240, 60);

    QLinearGradient lensGrad(centerX, Cy, centerX, groundY);
    lensGrad.setColorAt(0.8, QColor(60, 90, 140, 10));
    lensGrad.setColorAt(1.0, QColor(60, 90, 140, 100));

    QPainterPath lensFill = lensPath;
    lensFill.lineTo(centerX, groundY);
    painter.fillPath(lensFill, lensGrad);

    painter.setPen(QPen(QColor("#64b5f6"), 2));
    painter.drawPath(lensPath);


    painter.setPen(QPen(Qt::white, 2));

    QPen axisPen(QColor("#888888"), 1, Qt::DashLine);
    painter.setPen(axisPen);
    painter.drawLine(centerX, 20, centerX, height);

    QPen geomPen(Qt::white, 2);
    painter.setPen(geomPen);

    painter.drawLine(pC, pA_prime);

    painter.drawLine(pC, pO_prime);

    painter.drawLine(pA_prime, pO_prime);

    painter.drawLine(pA, pA_prime);

    QPen dimPen(QColor("#aaaaaa"), 1);
    painter.setPen(dimPen);
    painter.drawLine(pA, pO);


    QFont font = painter.font();
    font.setFamily("Arial");
    font.setBold(true);
    font.setPointSize(12);
    painter.setFont(font);
    painter.setPen(Qt::white);


    painter.drawText(pC + QPointF(10, 10), "C");
    painter.drawText(pO_prime + QPointF(10, -5), "O'");
    painter.drawText(pA_prime + QPointF(-25, -5), "A'");
    painter.drawText(pO + QPointF(10, 20), "O");
    painter.drawText(pA + QPointF(-5, 20), "A");


    font.setItalic(true); font.setPointSize(14); painter.setFont(font);

    QPointF midR = (pC + pA_prime) / 2.0;
    painter.drawText(midR + QPointF(10, 0), "R");


    painter.drawText(centerX - r_val / 2.0 - 10, groundY + 25, "r");
    font.setPointSize(10); painter.setFont(font);
    painter.drawText(centerX - r_val / 2.0, groundY + 30, "m");


    font.setPointSize(14); painter.setFont(font);
    painter.drawText(pA_prime.x() - 25, pA_prime.y() + 15, "δ");
    font.setPointSize(10); painter.setFont(font);
    painter.drawText(pA_prime.x() - 15, pA_prime.y() + 20, "m");


    painter.setPen(QPen(QColor("#aaaaaa"), 1));
    int bracketY = groundY + 5;
    painter.drawLine(pA.x(), bracketY, pA.x(), bracketY + 5);
    painter.drawLine(pA.x(), bracketY + 5, pO.x(), bracketY + 5);
    painter.drawLine(pO.x(), bracketY + 5, pO.x(), bracketY);

    return pixmap;
}



void InterLearnPage::addSeparator(QVBoxLayout *layout)
{
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    line->setStyleSheet("background-color: #555555; margin: 15px 0;");
    layout->addWidget(line);
}
