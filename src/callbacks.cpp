#include "include/callbacks.hpp"
#include "drawer.hpp"
#include "map.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <memory>

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv){
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    Drawer::drawer = new Drawer;
    node_map::global_map = std::make_unique<checker_map>(2,10,0.1,0.1);
    node_map::global_map.get()->randomize_units();
    return SDL_APP_CONTINUE;
};

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS; // Safely clean up and exit
    }
    if (event->type == SDL_EVENT_WINDOW_RESIZED) {
        node_map::global_map.get()->update_blocks();
    }
    
    return SDL_APP_CONTINUE;
};

SDL_AppResult SDL_AppIterate(void *appstate) {
    Drawer* drawer = Drawer::get();

    node_map::global_map.get()->update_units();
    node_map::global_map.get()->randomize_actions();

    SDL_SetRenderDrawColor(drawer->gRenderer, 0, 0, 0, 255);
    SDL_RenderClear(drawer->gRenderer);

    node_map::global_map.get()->draw_map();

    SDL_RenderPresent(drawer->gRenderer);

    return SDL_APP_CONTINUE;
};


void SDL_AppQuit (void *appstate, SDL_AppResult result) {
    free(Drawer::get());
    node_map::global_map.reset();

};