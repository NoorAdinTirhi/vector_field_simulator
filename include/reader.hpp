//singeltion reader object, it handles all the inputs the game gets through SDL3 interface
//it's job is to produce an object that represent the current state of the input of the player
#pragma once
#include <utility>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>

using namespace std;
union mouse_state {
    short left;
    short middle;
    short right;
};

enum mouse_btn {NONE, LEFT, MIDDLE, RIGHT};

struct Reader {
    static::Reader* reader;
    pair <float,float> mouse_position;
    mouse_state mouse_down;
    bool win_resized;

    Reader();
    ~Reader();

    static Reader* get();

    SDL_AppResult poll_events(void *appstate, SDL_Event *event);
    void reset_state();
    Uint32 register_event();
};