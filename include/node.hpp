#pragma once

//underlying representation of the position on the map
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <iostream>
#include <string>
#include <map>
#include <set>

using namespace std;

struct node {
	node();
	~node();

	std::map<int, node*> ordered_neighbors;
	std::set<node*> neighbors;

	void add_neighbor (int cost, node* neighbor);
};
