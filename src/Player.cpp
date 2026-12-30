#include "Player.h"
#include "World.h"
#include "rlgl.h"
#include <cmath>
#include <algorithm>
static void Limb(Vector3 a,Vector3 b,float r,Color c){DrawCylinderEx(a,b,r,r*.85f,7,c);DrawSphere(a,r,c);DrawSphere(b,r*.85f,c);}
void UpdatePlayer(Game&g,float dt){
 Vector2 in={0,0};if(IsKeyDown(KEY_W))in.y+=1;if(IsKeyDown(KEY_S))in.y-=1;if(IsKeyDown(KEY_D))in.x+=1;if(IsKeyDown(KEY_A))in.x-=1;
 float l=sqrtf(in.x*in.x+in.y*in.y);bool moving=l>.01f;
 if(moving){in.x/=l;in.y/=l;float sp=IsKeyDown(KEY_LEFT_SHIFT)?8.0f:4.8f;
 float fx=-sinf(g.cameraYaw),fz=-cosf(g.cameraYaw),rx=cosf(g.cameraYaw),rz=-sinf(g.cameraYaw);
 float mx=(rx*in.x+fx*in.y)*sp,mz=(rz*in.x+fz*in.y)*sp;
 float nx=std::clamp(g.player.position.x+mx*dt,-245.0f,245.0f),nz=std::clamp(g.player.position.z+mz*dt,-245.0f,245.0f);
 g.player.position.x=nx;g.player.position.z=nz;g.player.yaw=atan2f(mx,mz);g.player.walkTime+=dt*(sp>6?12:8);
 g.player.stepTimer-=dt;if(g.player.stepTimer<=0&&g.audio.ready){PlaySound(g.audio.footsteps);g.player.stepTimer=sp>6?.28f:.42f;}}
 float ground=TerrainHeight(g.player.position.x,g.player.position.z);
 if(IsKeyPressed(KEY_SPACE)&&g.player.grounded){g.player.velocity.y=6.2f;g.player.grounded=false;PlayAction(g);}
 if(!g.player.grounded){g.player.velocity.y-=16*dt;g.player.position.y+=g.player.velocity.y*dt;if(g.player.position.y<=ground){g.player.position.y=ground;g.player.velocity.y=0;g.player.grounded=true;}}
 else g.player.position.y=ground;
}
void DrawPlayer(const Game&g){
 const auto&p=g.player;float sw=sinf(p.walkTime)*.48f;
 rlPushMatrix();rlTranslatef(p.position.x,p.position.y,p.position.z);rlRotatef(p.yaw*RAD2DEG,0,1,0);
 Vector3 hL={-.14f,.80f,0},hR={.14f,.80f,0},kL={-.15f,.43f,sw*.12f},kR={.15f,.43f,-sw*.12f},fL={-.15f,.12f,sw*.22f},fR={.15f,.12f,-sw*.22f};
 Limb(hL,kL,.105f,{50,65,105,255});Limb(kL,fL,.085f,{45,55,85,255});
 Limb(hR,kR,.105f,{50,65,105,255});Limb(kR,fR,.085f,{45,55,85,255});
 DrawCube({fL.x,.07f,fL.z+.07f},.22f,.12f,.34f,DARKBROWN);DrawCube({fR.x,.07f,fR.z+.07f},.22f,.12f,.34f,DARKBROWN);
 DrawCylinderEx({0,.75f,0},{0,1.42f,0},.25f,.34f,8,{35,115,190,255});
 Limb({-.31f,1.31f,0},{-.43f,.94f,-sw*.12f},.095f,{35,115,190,255});
 Limb({-.43f,.94f,-sw*.12f},{-.43f,.68f,-sw*.18f},.075f,{225,180,140,255});
 Limb({.31f,1.31f,0},{.43f,.94f,sw*.12f},.095f,{35,115,190,255});
 Limb({.43f,.94f,sw*.12f},{.43f,.68f,sw*.18f},.075f,{225,180,140,255});
 DrawSphere({0,1.72f,0},.235f,{226,181,143,255});DrawSphere({0,1.84f,-.015f},.225f,{65,42,28,255});
 DrawSphere({-.225f,1.70f,0},.05f,{226,181,143,255});DrawSphere({.225f,1.70f,0},.05f,{226,181,143,255});
 DrawSphere({-.085f,1.74f,.205f},.025f,BLACK);DrawSphere({.085f,1.74f,.205f},.025f,BLACK);
 DrawSphere({0,1.68f,.225f},.03f,{196,135,105,255});DrawLine3D({-.05f,1.61f,.218f},{.05f,1.61f,.218f},MAROON);
 rlPopMatrix();
}
