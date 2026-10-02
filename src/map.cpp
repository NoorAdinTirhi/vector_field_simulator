#include "include/map.hpp"
#include "map_block.hpp"
#include <memory>


node_map::node_map() {};

node_map::~node_map() = default;

std::unique_ptr<node_map> node_map::global_map = nullptr;

void node_map::draw_map(){};

pair <float, float> checker_map::get_pos (pair<int, int> coordinates){
    Drawer* drawer = Drawer::get();
    int window_height;
    int window_width;
    SDL_GetWindowSize(drawer->gWindow, &window_width, &window_height);

    float single_pos_width = window_width / (1.0 + this->spacing_x * this->width);
    float single_pos_height =  window_height / (1.0 + this->spacing_y * this->height);

    return pair<float, float>{coordinates.first * single_pos_width, coordinates.second * single_pos_height};
};

pair <float, float> checker_map::get_dim (){
    Drawer* drawer = Drawer::get();
    int window_height;
    int window_width;
    SDL_GetWindowSize(drawer->gWindow, &window_width, &window_height);

    float single_pos_width = window_width / (1.0 + this->spacing_x * this->width);
    float single_pos_height =  window_height / (1.0 + this->spacing_y * this->height);

    return pair<float, float>{(1 - this->spacing_x)* single_pos_width, (1 - this->spacing_y) * single_pos_height};
};

checker_map::checker_map(int width, int height, float spacing_x, float spacing_y){
    assert (spacing_x < 1.0);
    assert (spacing_y < 1.0);

    this->width = width;
    this->height = height;
    this->spacing_x = spacing_x;
    this->spacing_y = spacing_y;

    block_matrix.resize(height);

    pair<float, float> dimensions = this->get_dim();
    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++) {
            pair <float, float> curr_block_pos = this->get_pos({i, j});

            rect_block* curr_block = new rect_block(new node(), dimensions.first, dimensions.second, curr_block_pos.first, curr_block_pos.second);
            
            block_matrix[i].push_back(curr_block);
        };
        // block_matrix[i].resize(width);
    };

    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++){
            if (j < width - 1 )
                block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i][j+1]->graph_node);

            if (i < height - 1)
                block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i+1][j]->graph_node);

            if (j < width - 1 and i < height - 1)
                block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i+1][j+1]->graph_node);
        };
    };
};

checker_map::~checker_map() = default;

void checker_map::draw_map() {
    for(map_block* block: this->graph){
        block->draw_block();
    };
};