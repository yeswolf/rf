//
// Created by jetbrains on 09.03.2020.
//

#include "display_tests.h"
#include "catch.hpp"
#include <drivers/common/BitUtils.h>
#include <SDL2/SDL.h>
#include <menu/screens/BootScreen.h>

#define HOR_RES   1024
#define VERT_RES  768

typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
  uint32_t buffer[HOR_RES * VERT_RES];
} monitor_t;

monitor_t m;


TEST_CASE("Display")
{
  SECTION("Simulator")
  {
    Adafruit_SSD1306* graphics = new Adafruit_SSD1306(&hspi1);
    BootScreen* b = new BootScreen(graphics);

    SDL_Init(SDL_INIT_VIDEO);              // Initialize SDL2

    m.window = SDL_CreateWindow("TFT Simulator",
                                SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                HOR_RES, VERT_RES, 0);       /*last param. SDL_WINDOW_BORDERLESS to hide borders*/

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
        if(event.type == SDL_QUIT)
          break;
        SDL_UpdateTexture(m.texture, NULL, m.buffer, HOR_RES * sizeof(uint32_t));
        SDL_RenderClear(m.renderer);
        SDL_RenderCopy(m.renderer, m.texture, NULL, NULL);
        SDL_RenderPresent(m.renderer);
      }
    }

    // Clean up
    SDL_Quit();

  }
}
