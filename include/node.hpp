#pragma once

//underlying representation of the position on the map
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <iostream>
#include <string>
#include <map>

using namespace std;

struct node {
	node();
	~node();

	std::map<int, node> neighbors;
};
