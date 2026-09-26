#include "include/map_block.hpp"


map_block::map_block(node* graph_node, float x, float y) 
    : graph_node(graph_node), pos{x,y}{

}

void map_block::draw_block() {
}

rect_block::rect_block(node* graph_node, float x, float y, float width, float height) 
    : map_block(graph_node, x, y), dimensions{width, height}{

}

void rect_block::draw_block() {
    Drawer* drawer = Drawer::get();

    drawer->draw_rectangle(this->dimensions, this->pos);
}