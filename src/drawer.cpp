#include "include/drawer.hpp"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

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

    SDL_SetRenderDrawColorFloat(gRenderer, 255, 0, 0, 255);
    SDL_RenderRect(gRenderer, checker_block);
}