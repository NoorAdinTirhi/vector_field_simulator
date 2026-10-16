#include "visible.hpp"
#include "reader.hpp"
#include "drawer.hpp"
#include <SDL3/SDL_events.h>
#include <string>

struct button : visible {
    std::string text;
    Uint32 event_type;

    pair<float, float> pos;


    button(pair<float, float>, string, Uint32);
    ~button();

    void draw() override;

};