#include "include/node.hpp"

node::node () {};


void node::add_neighbor (int cost, node* neighbor){
    if (!this->neighbors.contains(neighbor)){
        this->ordered_neighbors.emplace(cost, neighbor);
        this->neighbors.emplace(neighbor);
    }

    if (neighbor->neighbors.contains(this)){
        neighbor->ordered_neighbors.emplace(cost, this);
        neighbor->neighbors.emplace(this);
    }
};
