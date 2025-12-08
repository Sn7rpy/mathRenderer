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

void DrawCartesianPlane(SDL_Renderer* renderer, Point origin, Point edge)
{


    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderLine(renderer, origin.x, 0, origin.x, edge.y);
    SDL_RenderLine(renderer, 0, origin.y, edge.x, origin.y);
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

void DrawGrid(SDL_Renderer* renderer, const int numLines, int w, int h) {
    
    double w_step = (w) / numLines;
    double h_step = (h) / numLines;


    for (int n = 1; n < numLines; n++) {
        double w_point = n * w_step;
        double h_point = n * h_step;

        SDL_RenderLine(renderer, w_point, 0, w_point, h);
        SDL_RenderLine(renderer, 0, h_point, w, h_point);
    }
}

void DrawOffsetGrid(SDL_Renderer* renderer, const int numLines, const int offset, Point edge) {
    double w_step = (edge.x) / numLines;
    double h_step = (edge.y) / numLines;
    //have to fix this
    //double w_points[numLines];
    //double h_points[numLines];

    for (int n = 0; n < numLines; n++) {
        //w_points[n] = n * w_step;
        //h_points[n] = n * h_step;
    }

    for (int n = 0; n < numLines; n++) {
        int offset_n = (n + offset) % numLines;
        //SDL_RenderLine(renderer, w_points[n], 0, w_points[offset_n], edge.y);
        //SDL_RenderLine(renderer, 0, h_points[n], edge.x, h_points[offset_n]);
    }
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
