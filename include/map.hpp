#pragma once

#include <stdio.h>
#include <stdlib.h>

#include <vector>
#include <memory>
#include <assert.h>
#include <random>
#include <format>
#include <omp.h>
#include "map_block.hpp"
#include "drawer.hpp"
#include "unit.hpp"

struct node_map {
	// owns the single active map; assign with std::make_unique<SomeDerivedMap>(...)
	static std::unique_ptr<node_map> global_map;
	
	std::vector<map_block*> graph;
	std::vector<unit*> units;


	node_map ();
	virtual ~node_map ();

	void virtual draw_map();
	void virtual update_blocks ();
	void virtual update_units ();
	void randomize_units();
	void randomize_actions();
};

struct checker_map : node_map {
	int width;
	int height;
	float spacing_x;
	float spacing_y;

	vector<vector<map_block*>> block_matrix;
	
	checker_map (int width, int height, float spacing_x, float spacing_y);
	
	~checker_map ();

	void draw_map() override;
	void update_blocks() override;
	// void update_units() override;

	pair <float, float> get_pos(pair<int, int> coordinates);
	pair <float, float> get_dim();
	
};

