#include "include/pages/GraphicPage.h"
#include <QPair>
#include <QDebug>
void GraphicPage::DrawCursors(QPainter& painter)
{
    QPen pen;
    pen.setWidth(2);
    pen.setColor(Qt::darkBlue);
    painter.setPen(pen);
    int y = graphic->pos().y() + graphic->GetStartCoords().y();
    painter.drawLine(Cur1_pos,y-lenCurs/2,Cur1_pos,y + lenCurs/2);
    pen.setColor(Qt::darkGreen);
    painter.setPen(pen);
    painter.drawLine(Cur2_pos,y-lenCurs/2,Cur2_pos,y + lenCurs/2);
}

void GraphicPage::CalcCurs()
{
    QPoint relative_start = graphic->GetStartCoords();
    QPair<int,int> lens = graphic->GetLen();
    lenCurs = lens.second;
    start = graphic->pos().x() + relative_start.x();
    end = graphic->pos().x() + relative_start.x() + lens.first;
}

void GraphicPage::SetLabels()
{
    double y1;
    double y2;
    double x1;
    double x2;
    if(wave == WaveNum::first){
        y1 = graphic->GetY(Cur1_pos - start,1);
        y2 = graphic->GetY(Cur2_pos - start,1);
        x1 = graphic->GetRealX(Cur1_pos - start);
        x2 = graphic->GetRealX(Cur2_pos - start);
    }else{
        x1 = graphic->GetRealX(Cur1_pos - start);
        x2 = graphic->GetRealX(Cur2_pos - start);
        y1 = graphic->GetY(Cur1_pos - start,2);
        y2 = graphic->GetY(Cur2_pos - start,2);
    }
    X1->setText(QString("X1 = ") + QString::number(x1,'g',4));
    X2->setText(QString("X2 = ") + QString::number(x2,'g',4));
    Y1->setText(QString("Y1 = ") + QString::number(y1,'g',4));
    Y2->setText(QString("Y2 = ") + QString::number(y2,'g',4));
    deltaX->setText(QString("X2-X1 = ") + QString::number(x2-x1,'g',4));
    deltaY->setText(QString("Y2-Y1 = ") + QString::number(y2-y1,'g',4));
}

void GraphicPage::paintEvent(QPaintEvent *)
{;
    QPainter painter;
    painter.begin(this);
    if(state == States::none){
        DrawCursors(painter);
    }else if((state == States::replace )&& drug == DrugStates::pressed){
        DrawCursors(painter);
    }
    painter.end();

}

void GraphicPage::resizeEvent(QResizeEvent *)
{
    CalcCurs();
    Cur1_pos = start;
    Cur2_pos = end;
    update();
}

void GraphicPage::mousePressEvent(QMouseEvent *event)
{

    if(event->pos().x() >= start && event->pos().x() <= end && state == States::placed){
        drug = DrugStates::pressed;
        if(event->button() == Qt::LeftButton){
            mouse = MouseButton::left;
            Cur1_pos = event->pos().x();
            state = States::replace;
            setCursor(Qt::ClosedHandCursor);
        }else if(event->button() == Qt::RightButton){
            mouse = MouseButton::right;
            state = States::replace;
            Cur2_pos = event->pos().x();
            setCursor(Qt::ClosedHandCursor);
        }
        SetLabels();
        update();
    }

}

void GraphicPage::mouseMoveEvent(QMouseEvent * event)
{
    if(drug == DrugStates::pressed && mouse != MouseButton::none){
        int x = event->pos().x();
        if(x > end) x = end;
        if (x < start) x = start;
        if(mouse == MouseButton::left){
            Cur1_pos = x;
            state = States::replace;
        }else if(mouse == MouseButton::right){
            Cur2_pos = x;
            state = States::replace;
        }
        SetLabels();
        update();
    }

}

void GraphicPage::mouseReleaseEvent(QMouseEvent *)
{
    if(state != States::deleted){
        state = States::placed;
    }else{

        state = States::deleted;
    }
    drug = DrugStates::released;
    mouse = MouseButton::none;
    setCursor(Qt::ArrowCursor);

}

void GraphicPage::AddScale()
{
    QObject* obj = sender();
    if(!obj) return;
    QAction* but = reinterpret_cast<QAction*>(obj);
    if(but == addX){
        Scale_X*=2;
    }else if(but == addY){
        Scale_Y*=2;
    }else if(but == minX){
        Scale_X/=2;
    }else if(but == minY){
        Scale_Y/=2;
    }else{
        return;
    }
    graphic->SetScale(Scale_X,Scale_Y);
    SetLabels();
}

void GraphicPage::AddCursors()
{
    CalcCurs();
    state = States::placed;
    Cur1_pos = start;
    Cur2_pos = end;
    graphicInfo->show();
    update();
}

void GraphicPage::DeleteCursors()
{
    state = States::deleted;
    graphicInfo->hide();
    update();
}

void GraphicPage::SelectGraphic()
{
    QObject* obj = sender();
    if(!obj) return;
    QPushButton* but = reinterpret_cast<QPushButton*>(obj);
    if(but == firstWave){
        wave = WaveNum::first;
        firstWave->setDisabled(true);
        secondWave->setDisabled(false);
    }else if(but == secondWave){
        wave = WaveNum::second;
        firstWave->setDisabled(false);
        secondWave->setDisabled(true);
    }else{
        wave = WaveNum::none;
    }
    SetLabels();
}

void GraphicPage::SetGraphic(GraphicInterface *gr)
{
    main->removeWidget(graphic);
    graphic->hide();
    graphic = gr;
    main->insertWidget(0,graphic,5);
    graphic->show();
}

GraphicPage::GraphicPage(GraphicInterface* gr,QWidget* parent):QWidget(parent),graphic(gr) {


    main = new QHBoxLayout(this);
    // main->addWidget(graphic);
    setMinimumSize(QSize(1000,1000));
    aside = new QVBoxLayout(this);


    graphicInfo = new QWidget(this);
    Layoutinfo = new QVBoxLayout(graphicInfo);
    X1 = new QLabel("X1",graphicInfo);
    X2 = new QLabel("X2",graphicInfo);
    deltaX = new QLabel("X2-X1",graphicInfo);
    Y1 = new QLabel("Y1",graphicInfo);
    Y2 = new QLabel("Y2",graphicInfo);
    deltaY = new QLabel("Y2-Y1",graphicInfo);

    firstWave = new QPushButton("firstWave",this);
    secondWave = new QPushButton("seconfWave", this);
    selectwave = new QHBoxLayout(this);
    selectwave->addWidget(firstWave);
    selectwave->addWidget(secondWave);

    Layoutinfo->addLayout(selectwave);
    Layoutinfo->addWidget(X1);
    Layoutinfo->addWidget(X2);
    Layoutinfo->addWidget(Y1);
    Layoutinfo->addWidget(Y2);
    Layoutinfo->addWidget(deltaX);
    Layoutinfo->addWidget(deltaY);


    addCursors = new QPushButton("AddCursors",this);
    deleteCursors = new QPushButton("DeleteCursors",this);


    tools = new QToolBar(this);
    addX = new QAction("+X");
    addY = new QAction("+Y");
    minX = new QAction("-X");
    minY = new QAction("-Y");



    connect(addX,&QAction::triggered,this,&GraphicPage::AddScale);
    connect(addY,&QAction::triggered,this,&GraphicPage::AddScale);
    connect(minX,&QAction::triggered,this,&GraphicPage::AddScale);
    connect(minY,&QAction::triggered,this,&GraphicPage::AddScale);
    connect(addCursors,&QPushButton::clicked,this,&GraphicPage::AddCursors);
    connect(deleteCursors,&QPushButton::clicked,this,&GraphicPage::DeleteCursors);
    connect(firstWave, &QPushButton::clicked, this, &GraphicPage::SelectGraphic);
    connect(secondWave, &QPushButton::clicked, this, &GraphicPage::SelectGraphic);

    tools->addAction(addX);
    tools->addAction(minX);
    tools->addAction(addY);
    tools->addAction(minY);
    aside->addWidget(tools);
    aside->addWidget(addCursors);
    aside->addWidget(deleteCursors);
    aside->addSpacing(20);
    aside->addWidget(graphicInfo);
    graphicInfo->hide();
    aside->addStretch();
    main->addWidget(graphic,5);
    main->addLayout(aside,1);

    Scale_X = graphic->GetScaleX();
    Scale_Y = graphic->GetScaleY();
    state = States::deleted;
}

GraphicPage::~GraphicPage(){

}
