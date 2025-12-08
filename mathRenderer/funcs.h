#pragma once
#include <SDL3/SDL.h>
#include <cmath>
#include <utility>
#include <vector>
#include <functional>


struct Point {
	double x,y;
};

void SetColorRainbow(SDL_Renderer* renderer, int iterator, float phase =0);

void DrawDVDPattern(SDL_Renderer* renderer, int iterator, Point origin ={0,0});

void DrawSpiral(SDL_Renderer* renderer, int iterator, float speed, Point origin, float phase = 0);

void DrawRainbowSpiral(SDL_Renderer* renderer, int iterator, float speed, Point origin, float phase = 0);

void DrawIndependentSpiral(SDL_Renderer* renderer, float speed, Point origin);

template<typename FX, typename FY, typename... Args>
void DrawSplitParametricFunction(SDL_Renderer* renderer,Point origin, FX func_x, FY func_y, Args&&... args) {
	double p_x = func_x(std::forward<Args>(args)...)+origin.x;
	double p_y = func_y(std::forward<Args>(args)...)+origin.y;
	SDL_RenderPoint(renderer, p_x, p_y);
}

template<typename F1, typename... Args>
void DrawParametricFunction(SDL_Renderer* renderer, Point origin, F1 func, Args&&... args) {
	double p_x = func(std::forward<Args>(args)...).x + origin.x;
	double p_y = func(std::forward<Args>(args)...).y + origin.y;
	SDL_RenderPoint(renderer, p_x, p_y);
}

class Spiral {
	SDL_Renderer* rndr;
	int iterator;
	double spd;
	Point orgn;
	double chi;
public:
	Spiral(SDL_Renderer* renderer, double speed, Point origin, double phase);
	void run();
};


void DrawCartesianPlane(SDL_Renderer* renderer, Point origin, Point edge);

void DrawOffsetGrid(SDL_Renderer* renderer, const int numLines, const int offset, Point edge);


/*
class MouseRenderer {
private:
	std::vector<std::function<void()>> queue;

public:
	MouseRenderer();
	template<typename F1, typename... Args>
	void addToQueue(F1 func, Args&&... args) {
		queue.push_back([&]() {
			func(std::forward<Args>(args)...)
			});
	};
	void runQueue();
};
*/