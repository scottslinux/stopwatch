#pragma once

#include <iostream>
#include <cstdlib>
#include "raylib.h"


class watchFace{

private:

    Font digital={0};
    Vector2 digitxy;

    enum class states{running,stopped,reset};
    states currstate;

    

    float elapsedTime=0;
    float dt=0;
    float eventTimer=0.0;
    bool evntflag=false;

    float radius=0;
    float wx=0;     //window x,y dimensions
    float wy=0;     

public:

    watchFace();
    ~watchFace();   

    void updateWatch();
    void drawWatch();
    void keepTime();
    void getInput();


};
