#pragma once

#include <stdio.h>
#include <stdlib.h>

#include <string>
#include <vector>
#include <iostream>

#include "map_block.hpp"

struct node_map {
	std::vector<node> grapgh;


	node_map ();
	~node_map ();
};
