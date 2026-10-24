#include "pane.hpp"
#include "drawer.hpp"
#include "reader.hpp"
#include "visible.hpp"
#include <iostream>

pane* pane::top_pane = nullptr;

pane::pane() = default;

pane::pane(string name, pane* parent_pane, pair<float, float> rel_pos, pair<float, float> rel_dimensions) {
    this->name = name;
    this->parent_pane = parent_pane;
    if (this->parent_pane != nullptr){
        this->parent_pane->my_panes.push_back(this);
    };
    this->curr_shape = shape::RECTANGLE;

    this->rel_pos = rel_pos;
    this->rel_dimensions = rel_dimensions;
};

pane::~pane() {
    for (pane* item : this->my_panes){
        delete item;
    };
};

pane* pane::get_top_pane() {
    if (pane::top_pane == nullptr)
        pane::top_pane = new pane("top_pane", nullptr, {1.0, 1.0}, {1.0, 1.0}); 

    return pane::top_pane;
};

pair <float, float> pane::get_pos() {
    pair<float, float> parent_pane_pos;
    pair<float, float> parent_plane_dimensions;
    string parent_pane_name = "window";
    if (this->parent_pane == nullptr){
        Drawer* drawer = Drawer::get();
        assert(drawer != nullptr);
        parent_pane_pos = {0,0};
        parent_plane_dimensions =  drawer->get_window_size();
    }else{
        parent_pane_pos =  this->parent_pane->get_pos();
        parent_plane_dimensions = this->parent_pane->get_dimensions();
        parent_pane_name = this->parent_pane->name;
        // cout << "["<< parent_pane_name << "]" << " : " << "{" << std::format("{},{}", parent_pane_pos.first, parent_pane_pos.second ) << "}" << endl;
    };
    pair<float, float> my_pos;
    my_pos.first = parent_pane_pos.first + this->rel_pos.first * parent_plane_dimensions.first;
    my_pos.second = parent_pane_pos.second + this->rel_pos.second * parent_plane_dimensions.second;
    return my_pos;
};

pair <float, float> pane::get_dimensions() {
    pair<float, float> parent_pane_dimensions;
    if (this->parent_pane == nullptr){
        Drawer* drawer = Drawer::get();
        assert(drawer != nullptr);
        parent_pane_dimensions =  drawer->get_window_size();
    } else {
        parent_pane_dimensions = this->parent_pane->get_dimensions();
    };
    pair<float, float> my_dimensions;
    my_dimensions.first = parent_pane_dimensions.first * this->rel_dimensions.first;
    my_dimensions.second = parent_pane_dimensions.second * this->rel_dimensions.second;
    return my_dimensions;
};

void pane::draw() {
    Drawer* drawer = Drawer::get();
    string team = "";
    if (this->is_being_hovered()) team = HOVER;    
    drawer->draw_rectangle(this->get_dimensions(), this->get_pos(), team);

    for(pane* sub_pane : this->my_panes){
        sub_pane->draw();
    };
};

void pane::set_parent_pane(pane* parent){
    this->parent_pane = parent;
};

void pane::set_relative_pos_n_dims(pair<float, float> rel_pos, pair<float, float> rel_dims){
    this->rel_pos = rel_pos;
    this->rel_dimensions = rel_dims;
};