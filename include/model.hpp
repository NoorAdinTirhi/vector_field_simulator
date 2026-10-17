#pragma once
#include "visible.hpp"
#include "unit.hpp"
#include "map.hpp"
#include <vector>

using namespace std;
struct map;
struct model : visible {
    unit* my_unit;
    model();
    ~model();
    
    pair<float, float> get_center() override;
    float get_radius() override;
};