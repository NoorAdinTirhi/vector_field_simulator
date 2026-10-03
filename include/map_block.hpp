#pragma once

#include "node.hpp"
#include "drawer.hpp"
#include <utility>

//this is the object that will handle visualisation of nodes
// mainly the position and shape of the node

struct map_block {
    node* graph_node;

    pair <float, float> pos;

    map_block(node* graph_node, float x, float y);
    ~map_block();

    virtual void draw_block();
    virtual void update_block();
    virtual void update_block(pair<float, float> coordindates, pair<float, float> dimensions);
    
};


struct rect_block : map_block {
    pair<float, float> dimensions;

    rect_block (node* graph_node, float x, float y, float width, float height);
    ~rect_block();

    void draw_block() override;

    void update_block(pair<float, float> coordindates, pair<float, float> dimensions) override;
};
