#include "button.hpp"
#include "reader.hpp"
#include "visible.hpp"


button::button(string text){
    this->text = text;
    this->event_type = Reader::get()->register_event();
    this->curr_shape = shape::RECTANGLE;
};

button::~button() = default;

void button::draw() { 
    Drawer* drawer = Drawer::get();
    string team = "";
    if (this->is_being_hovered()) team = HOVER;    
    drawer->draw_rectangle(this->get_dimensions(), this->get_pos(), team);

    drawer->drawText(this->text, this->get_dimensions().second, this->get_pos());
};





