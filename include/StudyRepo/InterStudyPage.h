#ifndef INTERLEARNPAGE_H
#define INTERLEARNPAGE_H

#include <QWidget>

class QVBoxLayout;

class InterLearnPage : public QWidget
{
    Q_OBJECT
public:
    explicit InterLearnPage(QWidget *parent = nullptr);
    ~InterLearnPage();
private:
    void addSeparator(QVBoxLayout *layout);
    QPixmap generateSchematic(int width, int height);

};

#endif // INTERFERENCEWIDGET_H
