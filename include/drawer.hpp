//singelton drawer object that handels all the interfaces concerning the creations of the game
//this object will draw all the representations for game internals
#pragma once


struct Drawer {
    static Drawer drawer;


    Drawer();
    ~Drawer ();

    static Drawer get();
};