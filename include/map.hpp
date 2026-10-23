#pragma once

#include <stdio.h>
#include <stdlib.h>

#include <vector>
#include <memory>
#include <assert.h>
#include <random>
#include <omp.h>
#include "map_block.hpp"
#include "unit.hpp"
#include "model.hpp"
#include "pane.hpp"

struct model;

struct node_map : pane{
	// owns the single active map; assign with std::make_unique<SomeDerivedMap>(...)
	static std::unique_ptr<node_map> global_map;
	
	std::vector<map_block*> graph;
	std::vector<model*> models;

	unordered_map<node*, map_block*> node_block_map;
	unordered_map<unit*, model*> unit_model_map;


	node_map ();
	virtual ~node_map ();

	void virtual draw() override;
	void virtual update_blocks ();
	void virtual update_units ();
	void randomize_units();
	void randomize_actions();
	map_block* get_map_block(node* node);
	model* get_model(unit* unit);

	// pair<float, float> get_pos() override;
	// pair<float, float> get_dimensions() override;
};

struct checker_map : node_map {
	int width;
	int height;
	float spacing_x;
	float spacing_y;

	vector<vector<map_block*>> block_matrix;
	
	checker_map (int width, int height, float spacing_x, float spacing_y);
	
	~checker_map ();

	void draw() override;
	void update_blocks() override;
	// void update_units() override;

	pair <float, float> get_box_pos(pair<int, int> coordinates);
	pair <float, float> get_box_dimensions();
	
};

