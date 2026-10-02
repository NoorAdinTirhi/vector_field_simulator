#include "include/loop_handler.hpp"


void loop_handler::main_loop() {
    while (true) {
        if (node_map::global_map) node_map::global_map->draw_map();
    };
};