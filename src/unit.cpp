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
        return;
    }
    unit_action curr = this->action_queue.back();
    this->action_queue.pop();

    if (curr.current_state == MOVING) {
        //TODO : there's some checks that need to be done here to mkae the game fun lol
        this->pos = curr.destination;
    }

    if (curr.current_state == ATTACKING){
        //TODO write som,ething herre
        
    }
}
void unit::draw_unit() {
    
}