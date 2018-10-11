//
// Created by jetbrains on 20/07/2018.
//

#include <i2c.h>
#include "menu/screens/MainMenuScreen.h"
#include "menu/screens/FreqScreen.h"
#include "menu/screens/VolumeScreen.h"

static uint8_t mono = 0;

MainMenuScreen::MainMenuScreen(Adafruit_SSD1306 *graphics) : MenuScreen(graphics) {
    selectedIndex = 4;

    addMenuItem(new MenuItem("Frequency", FREQUENCY_ID));
    addMenuItem(new MenuItem("Volume", VOLUME_ID));
    addMenuItem(new MenuItem("Band", BAND_ID));
    switch (getType()) {
        case TRANSMITTER:
            addMenuItem(new MenuItem("Toggle Mono", TOGGLE_MONO));
            break;
        case RECEIVER:
            addMenuItem(new MenuItem("Hiz", HIZ_ID));
            break;
        case CONTROLLER:
            break;
    }
    addMenuItem(new MenuItem("Seek up", SEEK_UP_ID));
    addMenuItem(new MenuItem("Seek down", SEEK_DOWN_ID));
    addMenuItem(new MenuItem("Mute", MUTE_ID));
}


void MainMenuScreen::onClick() {
    getGraphics()->println("click");
    getGraphics()->display();
    switch ((MainMenuId) this->selectedIndex) {
        case FREQUENCY_ID: {
            NavigationController *controller = dynamic_cast<NavigationController *>(getNavigationController());
            auto *screen = new FreqScreen(getGraphics());
            screen->setType(this->getType());
            screen->setInputSources(this->getInputSources());
            controller->push(screen);
        }
            break;
        case SEEK_UP_ID:
            switch (getType()) {

                case TRANSMITTER:
                    break;
                case RECEIVER:
//                    rda5807_StartSeek(&hi2c1, true);
                    break;
                case CONTROLLER:
                    break;
            }
            break;
        case SEEK_DOWN_ID:
            switch (getType()) {

                case TRANSMITTER:
                    break;
                case RECEIVER:
//                    rda5807_StartSeek(&hi2c1, false);
                    break;
                case CONTROLLER:
                    break;
            }
            break;
        case MUTE_ID:
            this->mute = !mute;
            switch (getType()) {

                case TRANSMITTER:
                    break;
                case RECEIVER:
//                    rda5807_Mute(&hi2c1, mute);
                    break;
                case CONTROLLER:
                    break;
            }
            break;
        case VOLUME_ID: {
            NavigationController *controller = dynamic_cast<NavigationController *>(getNavigationController());
            auto *screen = new VolumeScreen(getGraphics());
            screen->setType(this->getType());
            screen->setInputSources(this->getInputSources());
            controller->push(screen);
        }
            break;
        case BAND_ID:
            break;
        case TOGGLE_MONO: {
//            kt0803m_set_mono(!kt0803m_get_mono());
        }
            break;
    }

}

void MainMenuScreen::onLongClick() {
}

DeviceType MainMenuScreen::getType() const {
    return type;
}

void MainMenuScreen::setType(DeviceType type) {
    MainMenuScreen::type = type;
}
