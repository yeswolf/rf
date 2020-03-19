#ifndef RADIO_BOOTSCREEN_H
#define RADIO_BOOTSCREEN_H

#include <common/Settings.h>
#include "base/Screen.h"


class BootScreen : public Screen {
public:
  BootScreen(Adafruit_SSD1306 *graphics);

  void render() override;

  void onClick() override;

  void onLongClick() override;

  void onForward() override;

  void onBackward() override;

  Mode type;

  Mode getType() const;

  virtual ~BootScreen() = default;

  void setType(Mode type);
};

#endif //RADIO_BOOTSCREEN_H
