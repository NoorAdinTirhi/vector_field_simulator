#include "include/callbacks.hpp"
#include "map.hpp"
#include <SDL3/SDL_timer.h>
#include <cstddef>



Uint32 update_map(void *userdata, SDL_TimerID timer_id, Uint32 interval) {
    node_map::global_map.get()->update_units(); 
    node_map::global_map.get()->randomize_actions();
    return interval;
};

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv){
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    Drawer::drawer = new Drawer;
    Reader::reader = new Reader;

    // pane::top_pane = new pane ("title menu pane", nullptr, {0.005, 0.005}, {.99 , .99});
    // button* test_button = new button("test_button");
    // pane::top_pane->my_panes.push_back(test_button);

    // test_button->set_parent_pane(pane::top_pane);
    // test_button->set_relative_pos_n_dims({.2,.2}, {.6,.6});

    pane::top_pane = new pane("map_pane", nullptr, {0.005, 0.005}, {.99 , .99});
    node_map::global_map = std::make_unique<checker_map>(192,108,0,0);
    node_map::global_map.get()->randomize_units();
    pane::get_top_pane()->my_panes.push_back(node_map::global_map.get());
    
    node_map::global_map.get()->name = "map";
    node_map::global_map.get()->rel_dimensions = {0.99, 0.99};
    node_map::global_map.get()->rel_pos = {0.005, 0.005};
    node_map::global_map.get()->parent_pane = pane::get_top_pane();
    node_map::global_map.get()->update_blocks();


    SDL_TimerID timerID = SDL_AddTimer(50, update_map, NULL);
    return SDL_APP_CONTINUE;
};

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    return Reader::get()->poll_events(appstate, event);
};

SDL_AppResult SDL_AppIterate(void *appstate) {
    Drawer* drawer = Drawer::get();
    Reader* reader = Reader::get();

    // if (reader->win_resized) {
    //     node_map::global_map.get()->update_blocks();
    // }

    SDL_SetRenderDrawColor(drawer->gRenderer, 0, 0, 0, 255);
    SDL_RenderClear(drawer->gRenderer);

    pane::get_top_pane()->draw();

    SDL_RenderPresent(drawer->gRenderer);
    reader->reset_state();

    return SDL_APP_CONTINUE;
};


void SDL_AppQuit (void *appstate, SDL_AppResult result) {
    free(Drawer::get());
    node_map::global_map.reset();

};
