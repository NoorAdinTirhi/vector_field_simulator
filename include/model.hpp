#pragma once
#include "visible.hpp"
#include "unit.hpp"
#include "map.hpp"
#include <vector>

using namespace std;
struct map;
struct model : visible {
    unit* my_unit;
    vector<shape> shape_cycle;// this should probably be it's own type instead of a generic vector

    model();
    ~model();

    void draw() override;
    bool is_being_hovered() override;
    pair<float, float> get_center() override;
    float get_radius() override;
};