#include "model.hpp"

model::model() = default;
model::~model() = default;

void model::draw() {
    Drawer* drawer = Drawer::get();
    node_map* global_map = node_map::global_map.get();

    map_block* my_map_block = global_map->get_map_block(this->my_unit->pos);
    pair<float, float> center = this->get_center();
    float radius = this->get_radius();
    //TODO: implement teams
    string team = "";
    if (is_being_hovered()) team = HOVER;

    drawer->draw_circle(center, radius, team);
};

bool model::is_being_hovered() {
    Reader* reader = Reader::get();
    pair<float, float> mouse_pos = reader->mouse_position;
    float radius = this->get_radius();
    pair <float, float> center;
    float distance = pow(center.first - mouse_pos.first, 2) + pow(center.second - mouse_pos.second, 2);
    
    return distance < pow(radius,2);
};

pair<float, float> model::get_center() {
    node_map* global_map = node_map::global_map.get();
    pair<float, float> center;
    unit_action curr_action;
    
    map_block* my_map_block = global_map->get_map_block(this->my_unit->pos);
    if (this->my_unit->action_queue.size() != 0) curr_action = this->my_unit->action_queue.back();
    else curr_action = unit_action(STATIONARY, nullptr);
    
    if (curr_action.current_state == STATIONARY){
        center = my_map_block->get_center();        
    }

    if (curr_action.current_state == MOVING) {
        map_block* dest_block = global_map->get_map_block(curr_action.destination);
        pair<float, float> movement_vector;
        movement_vector.first = dest_block->get_center().first - my_map_block->get_center().first;
        movement_vector.second = dest_block->get_center().second - my_map_block->get_center().second;
        pair<float, float> curr_pos_center = my_map_block->get_center();
        center = {curr_pos_center.first + movement_vector.first * curr_action.progress, curr_pos_center.second + movement_vector.second * curr_action.progress};
    };

    return center;
};

float model::get_radius() {
    node_map* global_map = node_map::global_map.get();
    map_block* my_map_block = global_map->get_map_block(this->my_unit->pos);
    pair<float, float> dims = my_map_block->get_dimensions();
    float radius = min(dims.first, dims.second)/4;
    return radius;
};