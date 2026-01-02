#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>
#include <future>
using namespace std;

struct calc{
    float start, end;
    int radius;
};

class Rect{
    public:
        SDL_Rect rect;
        int r, g, b;
        Rect(int x, int y, int w, int h, int red, int green, int blue) : r{red}, b{blue}, g{green} {
            rect.h = h;
            rect.w = w;
            rect.x = x;
            rect.y = y;
        }; 
        void editCoo(int x, int y){
            rect.y = y;
            rect.x = x;
        }
        void editColor(int red, int green, int blue){
            r = red;
            g = green;
            b = blue;
        }
        void editDim(int w, int h){
            rect.w = w;
            rect.h = h;
        }
};

class Circle{
    public:
        int x, y, rad, r, g, b;
        float s, e, inc;
        Circle(int xcoo, int ycoo, int radius, float start, float end, float increment, int red, int green, int blue) : x{xcoo}, y{ycoo}, rad{radius}, s{start}, e{end}, inc{increment}, r{red}, g{green}, b{blue} {};
        void editCoo(int xc, int yc){
            x=xc;
            y=yc;
        }
        void editStart(float ang){
            s = ang;
        }
        void editEnd(float ang){
            e = ang;
        }
        void editRad(int r){
            rad = r;
        }
};

class Window{
    private:
        int init = SDL_Init(SDL_INIT_VIDEO);
        SDL_Window *window;
        SDL_Event event;
        SDL_Surface *surface = SDL_GetWindowSurface(window);
        const SDL_PixelFormatDetails* fmt = SDL_GetPixelFormatDetails(surface->format);
    public:
        Window(const char* title, int width, int height) : window{SDL_CreateWindow(title, width, height, SDL_WINDOW_OPENGL)} {};
        uint32_t getEvent(){
            SDL_PollEvent(&event);
            return event.type;
        }
        bool quit(){
            if (getEvent() == SDL_EVENT_QUIT)
            {
                SDL_DestroyWindow(window);
                SDL_Quit();
                return true;
            }
            else{
                return false;
            }
        }

        void addRect(Rect r){
            SDL_FillSurfaceRect(surface, &r.rect, SDL_MapRGB(fmt, nullptr, r.r, r.g, r.b));
        }

        void addCircle(Circle c){
            Rect rec(c.x, c.y, 1, 1, c.r, c.g, c.b);
            for (float ang = 0; ang < 2*M_PI-(c.s-c.e); ang += c.inc)
            {
                for (int i = 0; i < c.rad; i++)
                {
                    rec.editCoo(c.x + i*cos(ang+c.s), c.y + i*sin(ang+c.s));
                    this->addRect(rec);
                }
                

            }
            
        }
        
        void addCircle_2(Circle c){
            Rect rec(c.x, c.y, 1, 1, c.r, c.g, c.b);
            for (float ang = 0; ang < 2*M_PI-(2*M_PI-(c.e-c.s)); ang += c.inc)
            {
                for (int i = 0; i < c.rad; i++)
                {
                    rec.editCoo(c.x + i*cos(ang+c.s), c.y + i*sin(ang+c.s));
                    this->addRect(rec);
                }
                

            }
            
        }

        void update() {
            SDL_UpdateWindowSurface(window);
        }
};

struct Coordinates{
    float x, y;
};

class Mouse{
    public:
        Window* win;
        Mouse(Window* w) : win{w} {};
        struct Coordinates getCoo(){
            struct Coordinates coo;
            
            SDL_GetMouseState(&coo.x, &coo.y);
            return coo;
        }
};

Window window("Ray Tracing", 640, 480);

void circleThread(Circle c){
    window.addCircle(c);
}

void circleThread_2(Circle c){
    window.addCircle_2(c);
}

struct calc calc(Circle s, Circle p){
    struct calc temp;

    double dx = p.x - s.x;
    double dy = p.y - s.y;
    double d  = sqrt(dx*dx + dy*dy);

    temp.radius = sqrt(d*d - p.rad*p.rad);

    float mid   = atan2(dy, dx);
    float theta = asin(p.rad / d);

    temp.start = mid - theta;
    temp.end   = mid + theta;

    return temp;
}


int main(){
    
    Rect bg(0, 0, 640, 480, 0, 0, 0);
    Circle sun(0, 0, 50, 0, 2*M_PI, M_PI/180, 255, 255, 255), ray(0, 0, sqrt(pow(640, 2)+pow(480,2)), 0, 0, 2*M_PI/180, 255, 200, 80);
    Circle planet(0, 0, 50, 0, 2*M_PI, M_PI/180, 0, 255, 255), ray_2(0, 0, 0, 0, 0, 2*M_PI/180, 255, 200, 80);
    Mouse mouse(&window);
    struct Coordinates mouseCoo;
    struct calc calculations;
    float planet_path_ang = 0;
    while (!window.quit())
    {
        if (planet_path_ang == 2*M_PI)
        {
            planet_path_ang = 0;
        }
        else{
            planet_path_ang += 2*M_PI/180;
        }
        
        window.addRect(bg);
        mouseCoo = mouse.getCoo();
        cout << mouseCoo.x << '\t' << mouseCoo.y << endl;
        ray.editCoo(mouseCoo.x, mouseCoo.y);
        sun.editCoo(mouseCoo.x, mouseCoo.y);
        planet.editCoo(320+(150*cos(planet_path_ang)), 240+(150*sin(planet_path_ang)));
        ray_2.editCoo(mouseCoo.x, mouseCoo.y);
        calculations = calc(sun, planet);
        ray.editStart(calculations.end);
        ray.editEnd(calculations.start);
        ray_2.editStart(calculations.start);
        ray_2.editEnd(calculations.end);
        ray_2.editRad(calculations.radius);
        auto f1 = async(launch::async, circleThread, ray);
        auto f2 = async(launch::async, circleThread_2, ray_2);
        auto f3 = async(launch::async, circleThread, sun);
        auto f4 = async(launch::async, circleThread, planet);
        f1.get();
        f2.get();
        f3.get();
        f4.get();
        window.update();
    }
    
    return 0;
}