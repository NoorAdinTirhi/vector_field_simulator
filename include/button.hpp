#include "visible.hpp"
#include "reader.hpp"
#include "drawer.hpp"
#include <SDL3/SDL_events.h>
#include "pane.hpp"
#include <string>

struct button : pane {
    std::string text;
    Uint32 event_type;


    // button(pair<float, float> pos, string text, Uint32 event_type);
    // ~button();

    void draw() override;

};