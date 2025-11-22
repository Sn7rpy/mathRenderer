/*
  Copyright (C) 1997-2025 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely.
*/
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "funcs.h"
#include "parametric.h"

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;
static SDL_Texture* canvas = NULL;
static std::vector<Spiral> queue;
static int i = 0;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
    /* Create the window */
    if (!SDL_CreateWindowAndRenderer("Hello World", 800, 600, SDL_WINDOW_FULLSCREEN, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    int w = 0, h = 0;
    SDL_GetRenderOutputSize(renderer, &w, &h);
    canvas = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_TARGET, w, h);

    SDL_SetRenderTarget(renderer, canvas);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);
    SDL_SetRenderTarget(renderer, NULL);

    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }

    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (event->key.key == SDLK_ESCAPE) {
            return SDL_APP_SUCCESS;
        }
    }

    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event->button.button == SDL_BUTTON_LEFT) {
            float x = event->button.x;
            float y = event->button.y;
            queue.push_back(Spiral(renderer, 0.01, { x,y },0));
        }
    }

    return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void* appstate)
{
    const char* message = "women ^-^";
    int w = 0, h = 0;
    //float x, y;
    const float scale = 1.0f;
    double circle_steps = 0.001;
    const double pi = 2 * std::acos(0.0);

    /* Center the message and scale it up */
    SDL_GetRenderOutputSize(renderer, &w, &h);
    SDL_SetRenderScale(renderer, scale, scale);
    //x = ((w / scale) - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * SDL_strlen(message)) / 2;
    //y = ((h / scale) - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE) / 2;

    SDL_SetRenderTarget(renderer, canvas);

    for (Spiral& func : queue) {
        func.run();
    }


    //SDL_RenderDebugText(renderer, x, y, message);
    //SetColorRainbow(renderer, i);
    //SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    
    float spiral_scale = 0.01f;
    Point center = { (w / scale) / 2,(h / scale) / 2 };


    
    //for (int n = 1; n <= 128; n++) {
    //    DrawRainbowSpiral(renderer, i, spiral_scale,center, n * pi / 64);
    //}
    

    //DrawDVDPattern(renderer, i);

    double a = 128;
    double b = 200;
    double c = 4;
    double n = 6;

    //DrawParametricFunction(renderer, center, Epicycloid, i, a, b);
    
    //DrawParametricFunction(renderer, center, Epitrochoid, i, a, b, c);

    //DrawParametricFunction(renderer, center, Lissajous, i, a, b, c, n);

    //DrawParametricFunction(renderer, center, Astroid, i, a);

    SDL_SetRenderTarget(renderer, NULL);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_RenderTexture(renderer,canvas,NULL,NULL);

    //SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    

    //SDL_RenderPoint(renderer, c_x, c_y);

    SDL_RenderPresent(renderer);

    i += 1;

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
}

