#include "include/callbacks.hpp"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv){

};

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS; // Safely clean up and exit
    }
    return SDL_APP_CONTINUE;
};

SDL_AppResult SDL_AppIterate(void *appstate) {
    
}


void SDL_AppQuit (void *appstate, SDL_AppResult result) {

};