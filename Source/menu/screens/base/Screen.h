//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_SCREEN_H
#define RADIO_SCREEN_H


#include <vector>
#include <menu/sources/InputSource.h>
#include "NavigationController.h"
#include "IScreen.h"

class Screen : public IScreen
{
private:
    NavigationController *navigationController;
    std::vector<InputSource *> inputSources;
public:
    std::vector<InputSource *> getInputSources();

    void setInputSources(std::vector<InputSource *> inputSources);

private:
    uint32_t lastTime;
    uint32_t period;

    void onEvent(Event *const pEvent);

public:


public:
    Screen(Adafruit_SSD1306 *graphics);

    void addInputSource(InputSource *source);


    void setNavigationController(IScreen *pController) override;

    IScreen *getNavigationController() override;

    void render() override;

    void clear() override;

    void itr(EventType type) override;

    Adafruit_SSD1306 *getGraphics() override;

    void setGraphics(Adafruit_SSD1306 *graphics) override;

    virtual void onClick()= 0;

    virtual void onLongClick() = 0;

    void onKeyDown();

    void onKeyUp();

    virtual void onForward() = 0;

    virtual void onBackward()= 0;

    bool isDisplayed();

    void hide() override;

    virtual ~Screen() = default;

};


#endif //RADIO_SCREEN_H
