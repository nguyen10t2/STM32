#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

extern "C" {
    #include "main.h"
    #include "math.h"
    #include "cmsis_os.h"
    extern osMessageQueueId_t myQueue01Handle;
}

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void ButtonClicked();
    virtual void TickEvent();
protected:
    uint8_t tickCount = 0;
};

#endif // SCREEN1VIEW_HPP
