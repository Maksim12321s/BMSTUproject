#ifndef STUDY_PAGE
#define STUDY_PAGE
#include <QWidget>


class QPushButton;
class InterLearnPage;
class DiffStudyPage;
class QVBoxLayout;
class QScrollArea;
class QLabel;

class StudyPage : public QWidget{
    Q_OBJECT
public:
    StudyPage(QWidget*parent = nullptr);
    ~StudyPage();
signals:
    void EX();
private:
    QPushButton* diff;
    QPushButton* inter;
    QPushButton* back;
    QPushButton* exit;
    QScrollArea* scrollInter;
    QScrollArea* scrollDiff;
    QVBoxLayout* main;
    DiffStudyPage* diffPage;
    InterLearnPage* interPage;
    QLabel* title;
    QWidget* menu;
    QVBoxLayout* menuLay;
};

#endif
