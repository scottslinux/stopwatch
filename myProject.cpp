#include <iostream>
#include "raylib.h"
#include <cstdlib>

#include "watchFace.h"



using namespace std;

Vector2 getScale()
{
    Vector2 windowdim;

    //open temp window and collect monitor info..then close it
    
    InitWindow(10,10,"Temp Window");

    float winpx=GetMonitorWidth(0)*.25;
    float winpy=GetMonitorHeight(0)*.25;
    float winwidth=winpx*2;
    float winheight=winpy*2;

    windowdim.x=winwidth;
    windowdim.y=winheight;

    cout<<"******************************************\n";
    cout<<"Monwidth: "<<GetMonitorWidth(0)<<endl;
    cout<<"winwidth: "<<winwidth<<"  winheight: "<<winheight<<endl;
    cout<<"******************************************\n";


    CloseWindow();

    



    return windowdim;
}

//------------------------------------------------//

int main()
{

    Font digital;



    Vector2 windim=getScale();

    float winwidth=windim.x;
    float winheight=windim.y;
    

    



    //open actual application window
    InitWindow(winwidth,winheight,"Stop Watch");
    float winpx=GetMonitorWidth(0)*0.25f;
    float winpy=GetMonitorHeight(0)*0.25f;

    watchFace gShock;



    SetWindowPosition(winpx,winpy);

    float scaleFx=GetMonitorWidth(0)/2880.0f;

    
    digital=LoadFontEx("./resources/digital-7.ttf",150,0,0);



    while(!WindowShouldClose())
    {
        BeginDrawing();


            ClearBackground(DARKGRAY);

            
            gShock.updateWatch();
            gShock.drawWatch();





        EndDrawing();

    }



    return 0;
    
}