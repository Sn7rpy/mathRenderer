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
static SDL_Texture* target_canvas = NULL;
static SDL_Texture* stream_canvas = NULL;
static std::vector<Spiral> queue;

const int sinRes = 4096;
static double sinTable[sinRes];
const double pi = 2 * std::acos(0.0);
const int phaseGreen = sinRes / 3;
const int phaseBlue = 2 * sinRes / 3;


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
	target_canvas = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_TARGET, w, h);

	stream_canvas = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, w, h);

	SDL_SetRenderTarget(renderer, target_canvas);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	SDL_RenderClear(renderer);
	SDL_SetRenderTarget(renderer, NULL);

	for (int k = 0; k < sinRes; k++) {
		sinTable[k] = std::sin(k * 2 * pi / sinRes);
	}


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
	static int i = 0;

	/* Center the message and scale it up */
	SDL_GetRenderOutputSize(renderer, &w, &h);
	SDL_SetRenderScale(renderer, scale, scale);
	//x = ((w / scale) - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * SDL_strlen(message)) / 2;
	//y = ((h / scale) - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE) / 2;

	Point center = { (w / scale) / 2,(h / scale) / 2 };
	Point corner = { w,h };


	void* pixels;
	int pitch;

	SDL_LockTexture(stream_canvas, NULL, &pixels, &pitch);

	Uint32* pixelBuffer = (Uint32*)pixels;

	const int mask = sinRes - 1;
	

	for (int x = 0; x < w; x++) {
		for (int y = 0; y < h; y++) {
			double ex = x - center.x;
			double why = y - center.y;
			double r = sqrt(ex * ex + why * why);

			unsigned int ints_index = (unsigned int)((r + i*4)*sinRes/16);
			Uint8 Intensity = (Uint8)(127 * sinTable[ints_index&mask] + 128);

			unsigned int color_index = (unsigned int)(i * sinRes / 64);
			Uint8 green = (Uint8)(127 * sinTable[(color_index + phaseGreen)&mask] + 128);
			Uint8 blue = (Uint8)(127 * sinTable[(color_index+phaseBlue) &mask] + 128);
			Uint8 red = (Uint8)(127 * sinTable[i&mask] + 128);

			int index = y * (pitch / 4) + x;
			pixelBuffer[index] = (Intensity << 24) | (blue << 16) | (green << 8) | red;
		}
	}
	SDL_UnlockTexture(stream_canvas);


	SDL_SetRenderTarget(renderer, target_canvas);

	


	//for (Spiral& func : queue) {
	//    func.run();
	//}


	//SDL_RenderDebugText(renderer, x, y, message);
	SetColorRainbow(renderer, i);
	//SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	
	float spiral_scale = 0.01f;
	

	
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

	//DrawParametricFunction(renderer, center, ParametricCircle, i, a);
	


	//DrawCartesianPlane(renderer, center, corner);

	SDL_SetRenderTarget(renderer, NULL);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	SDL_RenderTexture(renderer, stream_canvas, NULL, NULL);

	SDL_RenderTexture(renderer,target_canvas,NULL,NULL);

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

