#pragma once

#include "node.hpp"
#include <utility>

//this is the object that will handle visualisation of nodes
// mainly the position and shape of the node

struct map_block {
    node graph_node;

    map_block(node graph_node);
    ~map_block();
};


struct square_block : map_block {

};
