#include "funcs.h"

void SetColorRainbow(SDL_Renderer* renderer, int iterator, float phase)
{
    const double pi = 2 * std::acos(0.0);

    int green = 127 * std::sin(iterator * pi / 1024 + 4 * pi / 3 + phase) + 128;
    int blue = 127 * std::sin(iterator * pi / 1024 + 2 * pi /3  + phase) + 128;
    int red = 127 * std::sin(iterator * pi / 1024 + phase) + 128;


    SDL_SetRenderDrawColor(renderer, red, blue, green, 255);
    return;
}

void DrawDVDPattern(SDL_Renderer* renderer, int iterator, Point origin)
{
    int w = 0, h = 0;
    float scaleX, scaleY;
    SDL_GetRenderOutputSize(renderer, &w, &h);
    SDL_GetRenderScale(renderer, &scaleX, &scaleY);

    static float dvd_x = origin.x;
    static float dvd_y = origin.y;
    
    SDL_RenderPoint(renderer, dvd_x, dvd_y);

    int n_x = static_cast<int>((iterator+ origin.x) / (w / scaleX - 1));
    int n_y = static_cast<int>((iterator+ origin.y) / (h / scaleY - 1));

    
    dvd_x += std::pow(-1, n_x);
    dvd_y += std::pow(-1, n_y);
}

void DrawSpiral(SDL_Renderer* renderer, int iterator, float speed, Point origin, float phase)
{
    const double pi = 2 * std::acos(0.0);

    double s_x = speed * iterator * std::sin(pi / (360+ speed * iterator) * iterator+phase) + origin.x;
    double s_y = speed * iterator * std::cos(pi / (360+ speed * iterator) * iterator+phase) + origin.y;

    SDL_RenderPoint(renderer, s_x, s_y);
}

void DrawRainbowSpiral(SDL_Renderer* renderer, int iterator, float speed,Point origin, float phase)
{
    SetColorRainbow(renderer, iterator, phase);
    DrawSpiral(renderer, iterator, speed,origin, phase);
}

void DrawIndependentSpiral(SDL_Renderer* renderer, float speed, Point origin)
{
    //this doesnt work cause the iterator ends up being shared by all of the spirals
    static int iterator = 0;
    SetColorRainbow(renderer, iterator);
    DrawSpiral(renderer, iterator, speed, origin);

    iterator++;
}

Spiral::Spiral(SDL_Renderer* renderer, double speed, Point origin, double phase) {
        iterator = 0;
        rndr = renderer;
        spd = speed;
        orgn = origin;
        chi = phase;
    }
void Spiral::run() {
        DrawRainbowSpiral(rndr, iterator, spd, orgn, chi);
        iterator++;
    }

/*
class MouseRenderer {
private:
    std::vector<std::function<void()>> queue;

public:
    MouseRenderer() {
    }
    void runQueue()
    {
        for (const auto& func : queue) {
            func();
        }
    }
};
*/
