#include "pane.hpp"
#include "drawer.hpp"
#include "reader.hpp"

pane* pane::top_pane = nullptr;


pane::pane(string name, pane* parent_pane, pair<float, float> rel_pos, pair<float, float> rel_dimensions) {
    this->name = name;
    this->parent_pane = parent_pane;
    if (this->parent_pane != nullptr){
        this->parent_pane->my_panes.push_back(this);
    };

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
    if (this->parent_pane == nullptr)
        return {0,0};
    //TODO : I should porbably cache this somehow
    pair<float, float> parent_pane_pos = this->parent_pane->get_pos();
    pair<float, float> parent_pane_dimensions = this->parent_pane->get_dimensions();
    pair<float, float> my_pos;
    my_pos.first = parent_pane_pos.first + this->rel_pos.first * parent_pane_dimensions.first;
    my_pos.second = parent_pane_pos.second + this->rel_pos.second * parent_pane_dimensions.second;
    return my_pos;
};

pair <float, float> pane::get_dimensions() {
    if (this->parent_pane == nullptr){
        Drawer* drawer = Drawer::get();
        assert(drawer != nullptr);
        return drawer->get_window_size();
    }
    //TODO : I should probably cache this somehow
    pair<float, float> parent_pane_dimensions = this->parent_pane->get_dimensions();
    pair<float, float> my_dimensions;
    my_dimensions.first = parent_pane_dimensions.first * this->rel_dimensions.first;
    my_dimensions.second = parent_pane_dimensions.second * this->rel_dimensions.second;
    return my_dimensions;
};

void pane::draw() {
    Drawer* drawer = Drawer::get();
    assert (drawer != nullptr);
    pair<float, float> my_pos = this->get_pos();
    pair<float, float> my_dimensions = this->get_dimensions();

    string team = "";
    //TODO:implement a general draw() and is_being_hovered() that works depending on the visible::shape
    // this->is_being_hovered()
    
    drawer->draw_rectangle(this->get_dimensions(), this->get_pos(), team);
    for (pane* item : this->my_panes){
        item->draw();
    };
};