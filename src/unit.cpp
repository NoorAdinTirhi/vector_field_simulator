#include "include/unit.hpp"


unit_action::unit_action() = default;

unit_action::unit_action(unit_state current_state, map_block* destination){
    assert(current_state != STATIONARY or destination == nullptr);

    this->current_state = current_state;
    this->destination = destination;
};


unit::unit (map_block* pos) {
    this->pos = pos;
};

unit::~unit() = default;


void unit::update_unit() {
    if (this->action_queue.size() == 0){
        this->action_queue.push(unit_action(STATIONARY));
    }
    assert(this->action_queue.size() != 0);

    unit_action* curr_action = &this->action_queue.back();

    if (curr_action->current_state == STATIONARY){
        this->action_queue.pop();
        return;
    }

    if (curr_action->current_state == MOVING) {
        curr_action->progress += 0.2;
        if (curr_action->progress >= 1.0){
            this->pos = curr_action->destination;
            this->action_queue.pop();
        }
        return;
    }

    if (curr_action->current_state == ATTACKING){
        //TODO write som,ething herre
    }
}
void unit::draw_unit() {
    Drawer* drawer = Drawer::get();
    pair<float, float> dims = this->pos->get_dimensions();
    float radius = min(dims.first, dims.second)/4;
    pair<float, float> center;
    
    unit_action curr_action;
    if (this->action_queue.size() != 0) curr_action = this->action_queue.back();
    else curr_action = unit_action(STATIONARY, nullptr);
    
    if (curr_action.current_state == STATIONARY){
        center = this->pos->get_center();        
    }

    if (curr_action.current_state == MOVING) {
        pair<float, float> movement_vector;
        movement_vector.first = curr_action.destination->get_center().first - this->pos->get_center().first;
        movement_vector.second = curr_action.destination->get_center().second - this->pos->get_center().second;
        pair<float, float> curr_pos_center = this->pos->get_center();
        center = {curr_pos_center.first + movement_vector.first * curr_action.progress, curr_pos_center.second + movement_vector.second * curr_action.progress};

        // cout << format("[%{}]", curr_action.progress * 100) << "drawing unit moving form " << std::format("{} to {}", this->pos->name, curr_action.destination->name) << " at " << std::format("({}.{})", center.first, center.second) << endl;
    };
    string team = "";
    if (is_being_hovered(center, radius)) team = HOVER;
    drawer->draw_circle(center, radius, team);
};

bool unit::is_being_hovered(pair<float, float> center,  float radius) {
    Reader* reader = Reader::get();
    pair<float, float> mouse_pos = reader->mouse_position;

    float distance = pow(center.first - mouse_pos.first, 2) + pow(center.second - mouse_pos.second, 2);
    
    return distance < pow(radius,2);
};