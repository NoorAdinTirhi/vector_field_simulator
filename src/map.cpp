#include "include/map.hpp"
#include "map_block.hpp"
#include <memory>
#include <utility>


std::unique_ptr<node_map> node_map::global_map = nullptr;

node_map::node_map() = default;

node_map::~node_map() = default;


void node_map::draw_map(){};

void node_map::update_blocks(){};

pair <float, float> checker_map::get_pos (pair<int, int> coordinates){
    Drawer* drawer = Drawer::get();
    int window_height;
    int window_width;
    SDL_GetWindowSize(drawer->gWindow, &window_width, &window_height);

    float single_pos_width = window_width * ((1 - this->spacing_x)/(this->width + this->spacing_x));
    float single_pos_height =  window_height * ((1 - this->spacing_y)/(this->height + this->spacing_y));

    float x = coordinates.first * single_pos_width + (coordinates.first + 1) * single_pos_width * this->spacing_x;
    float y = coordinates.second * single_pos_height + (coordinates.second + 1) * single_pos_height * this->spacing_y;
    
    return pair<float, float>{x,y};
};

pair <float, float> checker_map::get_dim (){
    Drawer* drawer = Drawer::get();
    int window_height;
    int window_width;
    SDL_GetWindowSize(drawer->gWindow, &window_width, &window_height);

    float single_pos_width = window_width * ((1 - this->spacing_x)/(this->width + this->spacing_x));
    float single_pos_height =  window_height * ((1 - this->spacing_y)/(this->height + this->spacing_y));

    return pair<float, float>{single_pos_width, single_pos_height};
};

checker_map::checker_map(int width, int height, float spacing_x, float spacing_y){
    assert (spacing_x < 1.0);
    assert (spacing_y < 1.0);

    this->width = width;
    this->height = height;
    this->spacing_x = spacing_x;
    this->spacing_y = spacing_y;

    this->block_matrix.resize(height);

   this->update_blocks();

    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++){
            if (j < width - 1 )
                this->block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i][j+1]->graph_node);

            if (i < height - 1)
                this->block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i+1][j]->graph_node);

            if (j < width - 1 and i < height - 1)
                this->block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i+1][j+1]->graph_node);
        };
    };
};

checker_map::~checker_map() = default;

void checker_map::update_blocks() {
    pair<float, float> curr_block_dimensions = this->get_dim();
    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++) {
            pair <float, float> curr_block_pos = this->get_pos({j, i});
            if (this->block_matrix[i].size() == j){
                rect_block* curr_block = new rect_block(new node(), curr_block_pos.first, curr_block_pos.second, curr_block_dimensions.first, curr_block_dimensions.second);
                this->block_matrix[i].push_back(curr_block);
                this->graph.push_back(curr_block);
                continue;
            };
            this->block_matrix[i][j]->update_block(curr_block_pos, curr_block_dimensions);            
        };
    };
};

void checker_map::draw_map() {
    for(map_block* block: this->graph){
        block->draw_block();
    };
};
