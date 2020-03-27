//
// Created by jetbrains on 09.03.2020.
//

#include "display_tests.h"
#include "catch.hpp"
#include <drivers/common/BitUtils.h>
#include <SDL2/SDL.h>
#include <menu/screens/BootScreen.h>
#include <menu/screens/MainMenuScreen.h>
#include <menu/sources/EncoderInputSource.h>
#include <drivers/DesktopKeyboardInputSource.h>
#include <menu/sources/KeyboardInputSource.h>
#include <common/Globals.h>

#define HOR_RES   128
#define VERT_RES  64
#define SCALE     3
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
  uint32_t buffer[HOR_RES * VERT_RES * SCALE *SCALE];
} monitor_t;

monitor_t m;


TEST_CASE("Display")
{
  SECTION("Simulator")
  {
//    Adafruit_SSD1306 *display = new Adafruit_SSD1306(&hspi1);
//    BootScreen *b = new BootScreen(display);
//    NavigationController nav;
//    MainMenuScreen menu(display);
    DesktopKeyboardInputSource kbd;
    KeyboardInputSource skbd(GPIOA, GPIO_PIN_1);
    display.clearDisplay();

    std::vector <InputSource*> inputSources;
    inputSources.push_back(&kbd);
    inputSources.push_back(&skbd);
    nav.setInputSources(inputSources);

    nav.push(&menuScreen);
    SDL_Init(SDL_INIT_VIDEO);              // Initialize SDL2

    m.window = SDL_CreateWindow("sim",
                                SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                HOR_RES * SCALE, VERT_RES * SCALE,
                                0);       /*last param. SDL_WINDOW_BORDERLESS to hide borders*/

    m.renderer = SDL_CreateRenderer(m.window, -1, 0);
    m.texture = SDL_CreateTexture(m.renderer,
                                  SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, HOR_RES,
                                  VERT_RES);
    SDL_SetTextureBlendMode(m.texture, SDL_BLENDMODE_BLEND);
    memset(m.buffer, 0x44, HOR_RES * VERT_RES * sizeof(uint32_t));
    // Check that the m.window was successfully created
    if (m.window == NULL)
    {
      // In the case that the m.window could not be made...
      printf("Could not create m.window: %s\n", SDL_GetError());
    }

    // The m.window is open: could enter program loop here (see SDL_PollEvent())
    SDL_Event event;
    while (true)
    {
      while (SDL_PollEvent(&event))
      {
        SDL_PollEvent(&event);
        switch (event.type)
        {
          case SDL_QUIT:
          {
            return;
          }
          case SDL_KEYUP:
          {
            kbd.lastCode = event.key.keysym.scancode;
            switch (event.key.keysym.scancode)
            {
              case SDL_SCANCODE_RETURN:
                skbd.getPin()->High();
                nav.itr(KEYBOARD);
                break;
              default:
                break;
            }
          }
            break;
          case SDL_KEYDOWN:
          {
            kbd.lastCode = event.key.keysym.scancode;
            switch (event.key.keysym.scancode)
            {
              case SDL_SCANCODE_UP:
                nav.itr(ENCODER);
                break;
              case SDL_SCANCODE_DOWN:
                nav.itr(ENCODER);
                break;
              case SDL_SCANCODE_RETURN:
                skbd.getPin()->Low();
                nav.itr(KEYBOARD);
                break;
              default:
                break;
            }
          }
        }
        display.display();
        const uint8_t *buffer = display.getBuffer();
        for (int y = 0; y < VERT_RES; y++)
        {
          for (int x = 0; x < HOR_RES; x++)
          {
            uint8_t value = bitg(buffer[x + (y / 8) * HOR_RES], 1 << (y & 7));
            if (value)
            {
              m.buffer[y * HOR_RES + x] = 0xFFFFFFFF;
            } else
            {
              m.buffer[y * HOR_RES + x] = 0x00000000;
            }
          }
        }
        SDL_UpdateTexture(m.texture, NULL, m.buffer, HOR_RES * sizeof(uint32_t));
        SDL_RenderClear(m.renderer);
        SDL_RenderCopy(m.renderer, m.texture, NULL, NULL);
        SDL_RenderPresent(m.renderer);
      }
      sys.TickInc();

    }

    // Clean up
    SDL_Quit();

  }
}
