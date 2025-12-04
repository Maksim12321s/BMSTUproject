#ifndef DIFFLEARNPAGE_H
#define DIFFLEARNPAGE_H

#include <QWidget>

class QVBoxLayout;

class DiffStudyPage : public QWidget
{
    Q_OBJECT
public:
    explicit DiffStudyPage(QWidget *parent = nullptr);
    ~DiffStudyPage();
private:
    QPixmap generateIntensityGraph(int width, int height);
    void addSeparator(QVBoxLayout *layout);

};

#endif // DIFFRACTIONWIDGET_H
