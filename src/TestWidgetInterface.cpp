#include "include/TestingSys/TestWidgetInterface.h"

TestWidgetInterface::TestWidgetInterface(QWidget *parent):QWidget(parent),AnswState(States::none)
{

}

bool TestWidgetInterface::AnswStatus() const
{
    if(AnswState == States::none){
        return false;
    }
    return ok;
}
