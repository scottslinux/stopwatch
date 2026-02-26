#include "watchFace.h"


#include <iostream>
#include <cstdlib>
#include "raylib.h"

using namespace std;

//*************************************************/

watchFace::watchFace()  //constructor
{

    currstate=states::stopped;      //initialize the state machine

    //detect the window dimensions
    wx=GetScreenWidth();
    wy=GetScreenHeight();

    //load the font
    digital=LoadFontEx("./resources/digital-7.ttf",80,0,0);
    digitxy=MeasureTextEx(digital,"012345",100,0);


    elapsedTime=0.0;
}
//--------------------------------------------

watchFace::~watchFace() //destructor--unload resources
{
    
    UnloadFont(digital);


}
//--------------------------------------------
void watchFace::updateWatch()
{
    getInput();
    if(evntflag==true)  //update the event timer if an animation is playing
        {
            eventTimer+=GetFrameTime();
            if(eventTimer>0.8)
            {
                eventTimer=0;
                evntflag=false;
            }
        }

    //          ⁡⁣⁢⁣​‌‌‍𝕊𝕥𝕒𝕥𝕖 𝕄𝕒𝕔𝕙𝕚𝕟𝕖​⁡
    //----------------------------------
    switch (currstate)
    {
    case states::running:
            dt=GetFrameTime();
            elapsedTime+=dt;
        break;
    case states::reset:
            elapsedTime=0;
            currstate=states::stopped;
        break;
    
    default:
        break;
    }


    


    return;

}
//--------------------------------------------

void watchFace::drawWatch()
{
    DrawRing({wx/2,wy/2},wx/4,wx/3.8,0,360,100,GRAY);
    DrawRing({wx/2,wy/2},wx/3.7,wx/3.75,0,360,100,LIGHTGRAY);
    DrawCircle(wx/2,wy/2,wx/4.3,BLACK);

    DrawCircle(wx*.85,wx*.2,30,GREEN);
    DrawCircle(wx*.85,wx*.3,30,RED);

    if (evntflag)
        DrawCircle(wx*.85,wx*.2,30,Color{0,rand()%256,0,255});




    char buffer[32];
    snprintf(buffer,sizeof(buffer),"%.3f",elapsedTime);


    
    DrawTextEx(digital,buffer,{wx/1.8-digitxy.x/2,wy/2-digitxy.y/2},80,0,Color{255,0,0,255});




    return;
}


//--------------------------------------------



//--------------------------------------------
void watchFace::getInput()
{
    //​‌‌‍⁡⁣⁢⁣𝗦𝗲𝘁 𝘁𝗵𝗲 𝗦𝘁𝗮𝘁𝗲 𝗕𝗮𝘀𝗲𝗱 𝗼𝗻 𝘁𝗵𝗲 𝗯𝘂𝘁𝘁𝗼𝗻 𝗽𝗿𝗲𝘀𝘀⁡​


    if (CheckCollisionPointCircle(GetMousePosition(),{wx*.85,wx*.2},30)&&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        cout<<"Green Button\n";
        evntflag=true;
        if(currstate==states::running)  currstate=states::stopped;
            else
                currstate=states::running;
    }
    if (CheckCollisionPointCircle(GetMousePosition(),{wx*.85,wx*.3},30)&&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        cout<<"Red Button\n";
        currstate=states::reset;

    }


}