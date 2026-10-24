#include "include/reader.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_stdinc.h>
#include <iostream>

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
    };
    if (event->type == SDL_EVENT_MOUSE_MOTION){
        this->mouse_position = {event->motion.x, event->motion.y};
    };
    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN){
        short clicks = static_cast<short>(event->button.clicks);
        if ( event->button.button == SDL_BUTTON_LEFT) {
            this->mouse_down.left = clicks;
            this->mouse_down.middle = 0;
            this->mouse_down.right = 0;
            return SDL_APP_CONTINUE;
        }else {
            this->mouse_down.left = 0;
        };

        if ( event->button.button == SDL_BUTTON_MIDDLE) {
            this->mouse_down.left = 0;
            this->mouse_down.middle = clicks;
            this->mouse_down.right = 0;
            return SDL_APP_CONTINUE;
        }else {
            this->mouse_down.middle = 0;
        };

        if ( event->button.button == SDL_BUTTON_RIGHT) {
            this->mouse_down.left = 0;
            this->mouse_down.middle = 0;
            this->mouse_down.right = clicks;
            return SDL_APP_CONTINUE;
        }else {
            this->mouse_down.right = 0;
        };

        // this->mouse_down.middle = event->button.button == SDL_BUTTON_MIDDLE ? event->button.clicks : 0;
        // this->mouse_down.right = event->button.button == SDL_BUTTON_RIGHT ? event->button.clicks  : 0;
    };
    
    return SDL_APP_CONTINUE;
};

void Reader::reset_state() {
    this->mouse_down.left = 0;
    this->mouse_down.middle = 0;
    this->mouse_down.right = 0;

    this->win_resized = false;
};

Uint32 Reader::register_event() {
    return SDL_RegisterEvents(1);
};