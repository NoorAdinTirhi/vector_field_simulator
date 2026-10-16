#include "button.hpp"


button::button(pair<float, float> pos, string text, Uint32 event_type){
    this->pos = pos;
    this->text = text;
    this->event_type = event_type;
};

button::~button() = default;


void button::draw() {
    
};




