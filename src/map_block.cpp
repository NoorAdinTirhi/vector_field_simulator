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
bool map_block::is_being_hovered(){ assert(false); return false; };

rect_block::rect_block(node* graph_node, float x, float y, float width, float height) 
    : map_block(graph_node, x, y), dimensions{width, height}{

};

void rect_block::draw_block() {
    Drawer* drawer = Drawer::get();

    string team = "";
    if (this->is_being_hovered()) team = HOVER;

    drawer->draw_rectangle(this->dimensions, this->pos, team);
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

bool rect_block::is_being_hovered() {
    Reader* reader = Reader::get();
    pair<float, float> mouse_pos = reader->mouse_position;

    bool x_bounded_left = mouse_pos.first >= this->pos.first;
    bool x_bounded_right = mouse_pos.first <= this->pos.first + this->dimensions.first;
    bool y_bounded_up = mouse_pos.second >= this->pos.second;
    bool y_bounded_down = mouse_pos.second <= this->pos.second + this->dimensions.second;

    return x_bounded_left and x_bounded_right and y_bounded_up and y_bounded_down;
};