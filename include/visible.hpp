#pragma once

#include <utility>
#include <assert.h>

using namespace std; 

enum class shape {
    RECTANGLE,
    CIRCLE
};

struct visible {
    virtual ~visible() = default;

    virtual void draw();
    virtual bool is_being_hovered();
    virtual pair<float, float> get_center();
    virtual pair<float, float> get_pos();
    virtual pair<float, float> get_dimensions();
    virtual float get_radius();
}; 