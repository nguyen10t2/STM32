#include <gui/screen1_screen/Screen1View.hpp>
#include "touchgfx/widgets/canvas/Circle.hpp"

Screen1View::Screen1View()
{

}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::ButtonClicked()
{
    HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13);
}

void Screen1View::TickEvent()
{
    tickCount += 2;
    tickCount = tickCount % 240;

    float x = tickCount / 55.0f;
    float y = sin(x) + sin(2 * x) + sin(3 * x) + 1;
    uint8_t msg;

    if (osMessageQueueGetCount(myQueue01Handle) > 0) {
        osMessageQueueGet(myQueue01Handle, &msg, NULL, 0);
        if (msg == 1) {
            circle1.moveTo((uint16_t)floor(x * 55), 200 - (uint16_t)floor(y * 50));
            circle1.invalidate();
        }
    }
}