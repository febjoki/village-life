#include "NPC.h"
#include "World.h"
#include "rlgl.h"
#include <cmath>
#include <cstdlib>
static void NLimb(Vector3 a,Vector3 b,float r,Color c){DrawCylinderEx(a,b,r,r*.85f,7,c);DrawSphere(a,r,c);DrawSphere(b,r*.85f,c);}
void InitNPC(Game&g){
 const char*names[]={"Pak Budi","Bu Sari","Andi","Maya","Rudi","Lina","Doni","Wati","Joko","Nina","Bayu","Tari","Agus","Rina","Hendra"};
 Color shirts[]={{200,130,55,255},{190,80,100,255},{65,120,190,255},{180,110,180,255},{70,150,115,255},{210,150,70,255},{90,100,180,255},{190,95,70,255},{65,145,155,255},{175,120,80,255},{90,130,70,255},{190,80,130,255},{110,110,170,255},{210,120,90,255},{80,135,120,255}};
 for(int i=0;i<15;i++){
  float a=(float)i*2.39996f,r=24.0f+(i%4)*7.0f;
  Villager n;n.name=names[i];n.home={cosf(a)*r,0,sinf(a)*r};
  n.work={cosf(a+.8f)*(r+12),0,sinf(a+.8f)*(r+12)};
  n.position=n.home;n.target=n.home;n.shirt=shirts[i];n.speed=0.8f+(i%4)*.12f;
  int roll=rand()%100;
  if(roll<28){n.requestType=0;n.requestAmount=0;}
  else{n.requestType=1+rand()%3;n.requestAmount=1+rand()%4;}
  n.requestDone=false;g.villagers.push_back(n);
 }
}
void UpdateNPC(Game&g,float dt){
 float hour=g.dayMinutes/60.0f;
 for(auto&n:g.villagers){
  n.target=(hour>=7&&hour<18)?n.work:n.home;
  float dx=n.target.x-n.position.x,dz=n.target.z-n.position.z,d=sqrtf(dx*dx+dz*dz);
  if(d>.15f){float step=fminf(n.speed*dt,d);n.position.x+=dx/d*step;n.position.z+=dz/d*step;n.yaw=atan2f(dx,dz);n.walkTime+=dt*6;}
  n.position.y=TerrainHeight(n.position.x,n.position.z);
 }
}
void DrawNPC(const Game&g){
 for(const auto&n:g.villagers){
  float sw=sinf(n.walkTime)*.30f;
  rlPushMatrix();rlTranslatef(n.position.x,n.position.y,n.position.z);rlRotatef(n.yaw*RAD2DEG,0,1,0);
  NLimb({-.13f,.75f,0},{-.14f,.39f,sw*.1f},.095f,{75,65,52,255});
  NLimb({-.14f,.39f,sw*.1f},{-.14f,.10f,sw*.18f},.075f,{70,58,48,255});
  NLimb({.13f,.75f,0},{.14f,.39f,-sw*.1f},.095f,{75,65,52,255});
  NLimb({.14f,.39f,-sw*.1f},{.14f,.10f,-sw*.18f},.075f,{70,58,48,255});
  DrawCube({-.14f,.07f,.06f},.2f,.12f,.28f,DARKBROWN);DrawCube({.14f,.07f,.06f},.2f,.12f,.28f,DARKBROWN);
  DrawCylinderEx({0,.72f,0},{0,1.39f,0},.24f,.32f,8,n.shirt);
  NLimb({-.29f,1.29f,0},{-.39f,.92f,-sw*.1f},.085f,n.shirt);
  NLimb({-.39f,.92f,-sw*.1f},{-.39f,.67f,-sw*.14f},.07f,{225,177,138,255});
  NLimb({.29f,1.29f,0},{.39f,.92f,sw*.1f},.085f,n.shirt);
  NLimb({.39f,.92f,sw*.1f},{.39f,.67f,sw*.14f},.07f,{225,177,138,255});
  DrawSphere({0,1.68f,0},.22f,{225,180,143,255});
  DrawSphere({0,1.80f,-.015f},.215f,{75,48,30,255});
  DrawSphere({-.075f,1.69f,.195f},.02f,BLACK);DrawSphere({.075f,1.69f,.195f},.02f,BLACK);
  rlPopMatrix();
 }
}
