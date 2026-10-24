#include "visible.hpp"
#include "reader.hpp"
#include <iostream>

void    visible::draw(){
    Drawer* drawer = Drawer::get();
    string team = "";
    if (this->is_being_hovered()) team = HOVER;
    if(this->curr_shape == shape::RECTANGLE){
        drawer->draw_rectangle(this->get_dimensions(), this->get_pos(), team);
        return;
    };  
    if (this->curr_shape == shape::CIRCLE){
        drawer->draw_circle(this->get_center(), this->get_radius(), team);
        return;
    };
};

bool    visible::is_being_hovered(){
    Reader* reader = Reader::get();
    pair<float, float> mouse_pos = reader->mouse_position;

    if(this->curr_shape == shape::RECTANGLE){
        pair<float, float> my_pos = this->get_pos();
        pair<float, float> my_dim = this->get_dimensions();
        bool x_bounded_left = mouse_pos.first >= my_pos.first;
        bool x_bounded_right = mouse_pos.first <= my_pos.first + my_dim.first;
        bool y_bounded_up = mouse_pos.second >= my_pos.second;
        bool y_bounded_down = mouse_pos.second <= my_pos.second + my_dim.second;

        return x_bounded_left and x_bounded_right and y_bounded_up and y_bounded_down;
    };  

    if (this->curr_shape == shape::CIRCLE){
        float radius = this->get_radius();
        pair<float, float> center = this->get_center();
        float distance = pow(center.first - mouse_pos.first, 2) + pow(center.second - mouse_pos.second, 2);
        return distance < pow(radius,2);
    }
};

mouse_btn visible::is_being_clicked() {
    Reader* reader = Reader::get();
    if (!is_being_hovered()) return NONE;
    if (reader->mouse_down.left > 0 or reader->mouse_down.middle > 0 or reader->mouse_down.right > 0)
        cout << reader->mouse_down.left << " " << reader->mouse_down.middle << " " << reader->mouse_down.right << endl;
    
    if (reader->mouse_down.left > 0) return mouse_btn::LEFT;
    if (reader->mouse_down.middle > 0) return mouse_btn::MIDDLE;
    if (reader->mouse_down.right > 0) return mouse_btn::RIGHT;
    return mouse_btn::NONE;
};  


pair<float, float>  visible::get_center(){assert(false);};
pair<float, float>  visible::get_pos(){assert(false);};
pair<float, float>  visible::get_dimensions(){assert(false);};
float               visible::get_radius(){assert(false);};