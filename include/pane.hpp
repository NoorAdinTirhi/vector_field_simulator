#pragma once

#include "visible.hpp"
#include "pane.hpp"
#include <vector>
#include <utility>
#include <string>

struct pane : visible {
    static pane* top_pane;

    string name;
    pane* parent_pane;
    vector <pane*> my_panes;   
    
    pane();
    pane(string name, pane* parent_pane, pair<float, float> rel_pos, pair<float, float> rel_dimensions);
    ~pane();

    pair <float, float> rel_pos;
    pair <float, float> rel_dimensions;
    
    void draw() override;
    pair <float, float> get_pos() override;
    pair <float, float> get_dimensions() override;

    static pane* get_top_pane();

    void set_parent_pane(pane* parent);
    void set_relative_pos_n_dims(pair<float, float> pos, pair<float, float> dims);

};