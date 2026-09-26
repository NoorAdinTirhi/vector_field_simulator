#include "include/drawer.hpp"
#include <SDL3/SDL_render.h>

Drawer* Drawer::drawer = nullptr;

Drawer::Drawer() {
    bool sdl_init_result = SDL_CreateWindowAndRenderer("front line game", WINDOW_HEIGHT, WINDOW_WIDTH, SDL_WINDOW_RESIZABLE, &this->gWindow, &this->gRenderer);
    assert (sdl_init_result);

    Drawer::drawer = this;
};


Drawer* Drawer::get() {
    if (Drawer::drawer != nullptr) 
        return Drawer::drawer;
    
    Drawer::drawer = new Drawer();

    return Drawer::drawer;
};

void Drawer::draw_rectangle(pair<float, float> dimensions, pair<float, float> pos) {
}