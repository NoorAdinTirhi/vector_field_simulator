#pragma once

#include "map_block.hpp"
#include "node.hpp"
#include <queue>
#include <cmath>
#include <reader.hpp>
enum unit_state {STATIONARY, MOVING, ATTACKING};


struct unit_action {
    unit_state current_state;
    node* destination;
    float progress;

    unit_action();
    unit_action(unit_state current_state, node* destination = nullptr);
};

struct unit {
    node* pos;
    queue<unit_action> action_queue;

    unit(node*); 
    ~unit() ;

    void update_unit();
};