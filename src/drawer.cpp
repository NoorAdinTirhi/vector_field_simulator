#include "include/drawer.hpp"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include <cmath>
#include <string>
#include <iostream>
#include <format>
Drawer* Drawer::drawer = nullptr;

Drawer::Drawer() {
    bool sdl_init_result = SDL_CreateWindowAndRenderer("front line game", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &this->gWindow, &this->gRenderer);
    assert (sdl_init_result);
};


Drawer* Drawer::get() {
    if (Drawer::drawer != nullptr) 
        return Drawer::drawer;
    
    Drawer::drawer = new Drawer();

    return Drawer::drawer;
};

void Drawer::draw_rectangle(pair<float, float> dimensions, pair<float, float> pos) {
    SDL_FRect* checker_block = new SDL_FRect;
    
    checker_block->w = dimensions.first;
    checker_block->h = dimensions.second;
    checker_block->x = pos.first;
    checker_block->y = pos.second;

    SDL_SetRenderDrawColorFloat(this->gRenderer, 255, 0, 0, 255);
    SDL_RenderRect(this->gRenderer, checker_block);
}


void Drawer::draw_circle(pair<float, float> center, float radius) {
    int y;
    float step = STEP;
    SDL_SetRenderDrawColorFloat(this->gRenderer, 255, 0, 0, 255);
    for(float x = -radius; x < radius + step; x += step){
        if (x > radius) {x = radius;};
        y = sqrt(pow(radius,2) - pow(x,2));

        SDL_RenderPoint(this->gRenderer, x + center.first, y + center.second);
        SDL_RenderPoint(this->gRenderer, x + center.first, -y + center.second);

    };
};