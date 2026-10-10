#pragma once

#include <unordered_map>

#include "node.hpp"
#include "drawer.hpp"
#include <utility>
#include <reader.hpp>

//this is the object that will handle visualisation of nodes
// mainly the position and shape of the node

struct map_block {
    node* graph_node;
    pair <float, float> pos;
    string name;

    static unordered_map<node*, map_block*> node_block_map;

    map_block(node* graph_node, float x, float y);
    ~map_block();

    virtual void draw_block();
    virtual void update_block();
    virtual void update_block(pair<float, float> coordindates, pair<float, float> dimensions);
    virtual pair<float, float> get_center();
    virtual pair<float, float> get_dimensions();
    virtual bool is_being_hovered();
};


struct rect_block : map_block {
    pair<float, float> dimensions;

    rect_block (node* graph_node, float x, float y, float width, float height);
    ~rect_block();

    void draw_block() override;

    void update_block(pair<float, float> coordindates, pair<float, float> dimensions) override;
    pair<float, float> get_center() override;
    pair<float, float> get_dimensions() override;
    bool is_being_hovered() override;
};
