#include "include/unit.hpp"


unit_action::unit_action() = default;

unit_action::unit_action(unit_state current_state, node* destination){
    assert(current_state != STATIONARY or destination == nullptr);

    this->current_state = current_state;
    this->destination = destination;
};


unit::unit (node* pos) {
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
