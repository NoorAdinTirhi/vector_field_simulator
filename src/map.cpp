#include "include/map.hpp"
#include "drawer.hpp"
#include <omp.h>

std::unique_ptr<node_map> node_map::global_map = nullptr;

node_map::node_map() = default;

node_map::~node_map() = default;


void node_map::draw_map(){};

void node_map::update_blocks(){};

void node_map::randomize_units() {
    std::random_device  rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1,100);

    int max_threads = omp_get_num_procs();
    omp_set_num_threads(MAX_THREADS);
    #pragma omp parallel for
    for (map_block* it : this->graph){
        if (distrib(gen) > 70){
            unit* new_unit = new unit(it);
            #pragma omp critical
            {
            units.push_back(new_unit);
            }
        };
    };
};

void node_map::randomize_actions() {
    std::random_device  rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1,100);
    int max_threads = omp_get_num_procs();
    omp_set_num_threads(MAX_THREADS);
    #pragma omp parallel for
    for (int i = 0; i < this->units.size(); i++){
        unit* unit = this->units[i];
        if (unit->action_queue.back().current_state != STATIONARY) continue;
        if (distrib(gen) > 95){
            set<node*> neigbors = unit->pos->graph_node->neighbors;
            vector<node*> neighbor_vector(neigbors.begin(), neigbors.end());
            float scale =  static_cast<float>(neighbor_vector.size() - 1) / 100.0;
            int chosen_neighbor_idx = std::round(distrib(gen) * scale);
            node* chosen_neighbor = neighbor_vector[chosen_neighbor_idx];
            unordered_map<node*, map_block*> mapping = map_block::node_block_map;
            assert(mapping.contains(chosen_neighbor));
            unit->action_queue.push(unit_action(MOVING, mapping[chosen_neighbor]));
        };
    };
};

void node_map::update_units() {
    omp_set_num_threads(MAX_THREADS);
    #pragma omp parallel for
    for (int i = 0; i < this->units.size(); i++) {
        unit* it = this->units[i];
        it->update_unit();
    };
};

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
            if (j < width - 1 ){
                this->block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i][j+1]->graph_node);
                this->block_matrix[i][j+1]->graph_node->add_neighbor(1, this->block_matrix[i][j]->graph_node);
            }
            if (i < height - 1){
                this->block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i+1][j]->graph_node);
                this->block_matrix[i+1][j]->graph_node->add_neighbor(1, this->block_matrix[i][j]->graph_node);
            }

            if (j < width - 1 and i < height - 1){
                this->block_matrix[i][j]->graph_node->add_neighbor(1, this->block_matrix[i+1][j+1]->graph_node);
                this->block_matrix[i+1][j+1]->graph_node->add_neighbor(1, this->block_matrix[i][j]->graph_node);
                
                this->block_matrix[i][j+1]->graph_node->add_neighbor(1, this->block_matrix[i+1][j]->graph_node);
                this->block_matrix[i+1][j]->graph_node->add_neighbor(1, this->block_matrix[i][j+1]->graph_node);
            }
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
                // #pragma omp critical
                // {
                this->block_matrix[i].push_back(curr_block);
                this->graph.push_back(curr_block);
                map_block::node_block_map.insert({curr_block->graph_node, curr_block});
                // }

                curr_block->name = format("({}.{})",i,j);
                continue;
            };
            this->block_matrix[i][j]->update_block(curr_block_pos, curr_block_dimensions);            
        };
    };
};

void checker_map::draw_map() {
    omp_set_num_threads(MAX_THREADS);
    // #pragma omp parallel for
    for(int i = 0; i < this->graph.size(); i++){
        map_block* block = this->graph[i];
        block->draw_block();
    };

    // #pragma omp parallel for
    for(int i = 0; i < this->units.size(); i++){
        unit* unit = this->units[i];
        unit->draw_unit();
    };
};
