#pragma once

#include "include/map_block.hpp"
#include <queue>

enum unit_state {STATIONARY, MOVING, ATTACKING};


struct unit_action {
    unit_state current_state;
    map_block* destination;
    float progress;

    unit_action();
    unit_action(unit_state current_state, map_block* destination = nullptr);
};

struct unit {
    map_block* pos;

    queue<unit_action> action_queue;

    unit(map_block*); 
    ~unit() ;

    void update_unit();
    void draw_unit();
};