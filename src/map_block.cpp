#include "include/map_block.hpp"

unordered_map<node*, map_block*>  map_block::node_block_map;

map_block::map_block(node* graph_node, float x, float y) 
    : graph_node(graph_node), pos{x,y}{

};

void map_block::draw_block() { assert(false); };

void map_block::update_block(){assert(false);};
void map_block::update_block(pair<float, float> coordinates, pair<float, float> dimensions){assert(false);};
pair<float, float> map_block::get_center() {assert (false);};
pair<float, float> map_block::get_dimensions(){ assert(false); };

rect_block::rect_block(node* graph_node, float x, float y, float width, float height) 
    : map_block(graph_node, x, y), dimensions{width, height}{

};

void rect_block::draw_block() {
    Drawer* drawer = Drawer::get();

    drawer->draw_rectangle(this->dimensions, this->pos);
};

void rect_block::update_block(pair<float, float> coordinates, pair<float,float> dimensions) {
    this->pos.first = coordinates.first;
    this->pos.second = coordinates.second;
    this->dimensions.first = dimensions.first;
    this->dimensions.second = dimensions.second;
};

pair<float, float> rect_block::get_center() {
    pair<float, float> center;
    center.first = this->pos.first;
    center.second = this->pos.second;
    center.first += this->dimensions.first/2;
    center.second += this->dimensions.second/2;

    return center;
};

pair<float, float> rect_block::get_dimensions() {
    return this->dimensions;
};