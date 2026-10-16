#include "include/reader.hpp"

Reader* Reader::reader = nullptr;

Reader::Reader() = default;

Reader::~Reader() = default;

Reader* Reader::get() {
    if(reader != nullptr) {return reader;};

    reader = new Reader();
    return reader;
};

SDL_AppResult Reader::poll_events(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS; // Safely clean up and exit
    }
    if (event->type == SDL_EVENT_WINDOW_RESIZED) {
        win_resized = true;
    }
    if (event->type == SDL_EVENT_MOUSE_MOTION){
        mouse_position = {event->motion.x, event->motion.y};
    }
    
    return SDL_APP_CONTINUE;
};