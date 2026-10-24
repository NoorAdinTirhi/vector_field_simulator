#pragma once
#include "drawer.hpp"
#include "reader.hpp"
#include <utility>
#include <assert.h>

using namespace std; 

enum class shape {
    RECTANGLE,
    CIRCLE
};

struct visible {
    shape curr_shape;
    virtual ~visible() = default;

    virtual void draw();
    virtual bool is_being_hovered();
    virtual mouse_btn is_being_clicked();
    virtual pair<float, float> get_center();
    virtual pair<float, float> get_pos();
    virtual pair<float, float> get_dimensions();
    virtual float get_radius();
}; 