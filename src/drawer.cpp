#include "include/drawer.hpp"

Drawer* Drawer::drawer = nullptr;

Drawer::Drawer() {
    bool sdl_init_result = SDL_CreateWindowAndRenderer("front line game", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &this->gWindow, &this->gRenderer);
    
    assert (sdl_init_result);
    // SDL_SetWindowFullscreen(gWindow, true);
    this->init_colors_map();
};


Drawer* Drawer::get() {
    if (Drawer::drawer != nullptr) 
        return Drawer::drawer;
    
    Drawer::drawer = new Drawer();

    return Drawer::drawer;
};

void Drawer::draw_rectangle(pair<float, float> dimensions, pair<float, float> pos, string team) {
    SDL_FRect* checker_block = new SDL_FRect;
    
    checker_block->w = dimensions.first;
    checker_block->h = dimensions.second;
    checker_block->x = pos.first;
    checker_block->y = pos.second;

    SDL_Color color = SDL_Color(255,0,0,255);
    assert (this->team_colors.contains(team));
    color = this->team_colors[team];
    
    #pragma omp critical
    {
    SDL_SetRenderDrawColorFloat(this->gRenderer, color.r, color.g, color.b, color.a);
    SDL_RenderRect(this->gRenderer, checker_block);
    }
}


void Drawer::draw_circle(pair<float, float> center, float radius, string team) {
    int y;
    float step = STEP;
    SDL_Color color = SDL_Color(255,0,0,255);
    assert (this->team_colors.contains(team));
    color = this->team_colors[team];
    SDL_SetRenderDrawColorFloat(this->gRenderer, color.r, color.g, color.b, color.a);

    for(float x = -radius; x < radius + step; x += step){
        if (x > radius) {x = radius;};
        y = sqrt(pow(radius,2) - pow(x,2));

        #pragma omp critical 
        {
        SDL_RenderPoint(this->gRenderer, x + center.first, y + center.second);
        SDL_RenderPoint(this->gRenderer, x + center.first, -y + center.second);
        }

    };
};

void Drawer::init_colors_map() {
    this->team_colors.insert({"", SDL_Color(255,0,0,255)});
    this->team_colors.insert({HOVER, SDL_Color(0,255,255,255)});
};