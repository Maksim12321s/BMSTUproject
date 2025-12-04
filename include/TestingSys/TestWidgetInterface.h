#ifndef TESTWIDGETINTERFACE_H
#define TESTWIDGETINTERFACE_H
#include <QWidget>


class TestWidgetInterface:public QWidget{
    Q_OBJECT
protected:
    enum class States{none, answered};
    bool ok;
    States AnswState;
public slots:
    virtual void MakeAnsw() = 0;
    virtual void Reset() = 0;
public:
    TestWidgetInterface(QWidget* parent=nullptr);
    bool AnswStatus() const;
    virtual ~TestWidgetInterface() = default;
};

#endif
