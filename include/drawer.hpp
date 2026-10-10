//singelton drawer object that handels all the interfaces concerning the creations of the game
//this object will draw all the representations for game internals
#pragma once

#include <SDL3/SDL_pixels.h>
#include <SDL3_image/SDL_image.h>

#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_pixels.h>

#include <unordered_map>
#include <utility>
#include <string>
#include <assert.h>
#include <omp.h>
#include <cmath>

using namespace std;

#define WINDOW_HEIGHT 1080
#define WINDOW_WIDTH 1920
#define STEP 0.1
#define MAX_THREADS 16
#define HOVER "hover"

struct Drawer {
    static Drawer* drawer;

    SDL_Window* gWindow{ nullptr };
    SDL_Renderer* gRenderer { nullptr };

    unordered_map<string, SDL_Color> team_colors;


    Drawer();
    ~Drawer ();

    static Drawer* get();

    void draw_checker (int width, int height);
    void draw_rectangle (pair<float, float> dimensions, pair<float, float> pos, string team);
    void draw_circle (pair<float,float> center, float radius, string team);
    void init_colors_map();
};