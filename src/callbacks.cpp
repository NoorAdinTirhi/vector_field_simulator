#include "include/callbacks.hpp"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv){
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    Drawer::drawer = new Drawer;
    node_map::global_map = std::make_unique<checker_map>(192,108,0,0);
    node_map::global_map.get()->randomize_units();
    return SDL_APP_CONTINUE;
};

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    return Reader::get()->pollEvents(appstate, event);
};

SDL_AppResult SDL_AppIterate(void *appstate) {
    Drawer* drawer = Drawer::get();
    Reader* reader = Reader::get();

    if (reader->win_resized) {
        reader->win_resized = false;
        node_map::global_map.get()->update_blocks();
    }
    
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