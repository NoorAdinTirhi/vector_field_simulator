#pragma once

#include <unordered_map>

#include "node.hpp"
#include "drawer.hpp"
#include <utility>
#include <reader.hpp>
#include "visible.hpp"

//this is the object that will handle visualisation of nodes
// mainly the position and curr_shape of the node

struct map_block : visible {
    node* graph_node;
    pair <float, float> pos;
    string name;

    map_block(node* graph_node, float x, float y);
    ~map_block();

    virtual void update_block();
    virtual void update_block(pair<float, float> coordindates, pair<float, float> dimensions);
    virtual pair<float, float> get_pos() override;
    virtual pair<float, float> get_center() override;
    virtual pair<float, float> get_dimensions() override;
};


struct rect_block : map_block {
    pair<float, float> dimensions;

    rect_block (node* graph_node, float x, float y, float width, float height);
    ~rect_block();

    void update_block(pair<float, float> coordindates, pair<float, float> dimensions) override;
    pair<float, float> get_pos() override;
    pair<float, float> get_center() override;
    pair<float, float> get_dimensions() override;
};
