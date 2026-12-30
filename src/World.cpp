#include "World.h"
#include <cmath>
#include <algorithm>

float TerrainHeight(float x,float z){
 float h=1.8f*sinf(x*.025f)*cosf(z*.021f)+1.15f*sinf((x+z)*.038f)+.55f*cosf(z*.07f);
 // Valley around village center and shallow river basin on east.
 float village=expf(-(x*x+z*z)/5200.0f);
 h-=village*1.5f;
 float river=expf(-((x-95)*(x-95))/500.0f);
 h-=river*2.0f;
 return h;
}
void InitWorld(Game&g){
 for(int i=0;i<170;i++){
  float a=i*2.39996f,r=65.0f+(i%9)*10.0f;
  Vector3 t={cosf(a)*r,0,sinf(a)*r};
  if(fabsf(t.x)<28&&fabsf(t.z)<28)continue;
  g.trees.push_back(t);
 }
 for(int i=0;i<65;i++){
  float a=i*1.91f,r=55+(i%7)*13;
  g.rocks.push_back({cosf(a)*r,0,sinf(a)*r});
 }
 g.farms={{{5,0,5},0},{{7,0,5},0},{{5,0,7},0},{{7,0,7},0}};
 g.houses={{-7,0,-8},{-18,0,5},{16,0,-12},{-28,0,-18},{25,0,15}};
}
void UpdateWorld(Game&g,float dt){
 g.dayMinutes+=dt*5.0f;
 if(g.dayMinutes>=1440){g.dayMinutes-=1440;++g.day;
  for(auto&f:g.farms){if(f.growth==1)f.growth=2;else if(f.growth==2)f.growth=3;}
  // Refresh requests once per day, retaining some villagers with no requests.
  for(auto&n:g.villagers)if(n.requestDone){int q=rand()%100;if(q<25)n.requestType=0;else n.requestType=1+rand()%3;n.requestAmount=1+rand()%4;n.requestDone=false;}
 }
}
static Color GroundColor(float x,float z){
 float v=sinf(x*.31f+z*.17f)*.5f+sinf(z*.43f)*.25f;
 int green=(int)(119+v*18);
 return {(unsigned char)(77+v*9),(unsigned char)green,(unsigned char)(65+v*7),255};
}
static void Terrain(){
 const float step=8.0f;const int half=32;
 for(int ix=-half;ix<half;ix++)for(int iz=-half;iz<half;iz++){
  float x=ix*step,z=iz*step;
  Vector3 a={x,TerrainHeight(x,z),z},b={x+step,TerrainHeight(x+step,z),z};
  Vector3 c={x+step,TerrainHeight(x+step,z+step),z+step},d={x,TerrainHeight(x,z+step),z+step};
  Color col=GroundColor(x,z);
  // Dirt path ribbon through village.
  if(fabsf(x)<5.5f|| (fabsf(z+8)<4.0f&&x>-24&&x<30))col={170,137,91,255};
  DrawTriangle3D(a,c,b,col);DrawTriangle3D(a,d,c,col);
 }
}
static void Tree(Vector3 t){
 float y=TerrainHeight(t.x,t.z);
 DrawCylinder({t.x,y+.85f,t.z},.28f,.34f,1.7f,7,{103,67,39,255});
 DrawSphere({t.x,y+2.05f,t.z},1.35f,{43,108,52,255});
 DrawSphere({t.x+.55f,y+2.0f,t.z+.2f},.88f,{57,126,60,255});
 DrawSphere({t.x-.48f,y+2.25f,t.z-.12f},.82f,{51,117,55,255});
}
static void House(Vector3 p){
 float y=TerrainHeight(p.x,p.z);
 DrawCube({p.x,y+1.3f,p.z},5,2.6f,4.6f,{205,164,113,255});
 DrawCube({p.x,y+3.0f,p.z},5.6f,.8f,5.1f,{126,65,47,255});
 DrawCube({p.x,y+.8f,p.z+2.36f},.9f,1.6f,.1f,DARKBROWN);
 DrawCube({p.x-1.55f,y+1.7f,p.z+2.36f},.7f,.7f,.1f,SKYBLUE);
 DrawCube({p.x+1.55f,y+1.7f,p.z+2.36f},.7f,.7f,.1f,SKYBLUE);
}
void DrawWorld(const Game&g){
 // Fallback ground beneath the heightfield; terrain triangles are wound upward.
 DrawPlane({0,-4.5f,0},{520,520},{82,128,69,255});
 Terrain();
 // Lake/river band with banks.
 for(int i=-28;i<28;i++){
  float z=i*8.0f,x=95.0f;
  float y=TerrainHeight(x,z)-.25f;
  DrawCube({x,y,z},13,.16f,8.3f,{55,133,190,255});
  DrawCube({x-8,y+.02f,z},2,.18f,8.3f,{145,128,83,255});
 }
 for(auto h:g.houses)House(h);
 for(auto t:g.trees)Tree(t);
 for(auto r:g.rocks){
  float y=TerrainHeight(r.x,r.z);
  DrawSphere({r.x,y+.38f,r.z},.48f,GRAY);
  DrawSphere({r.x+.24f,y+.3f,r.z+.12f},.27f,LIGHTGRAY);
 }
 for(auto f:g.farms){
  float y=TerrainHeight(f.position.x,f.position.z);
  DrawCube({f.position.x,y+.08f,f.position.z},1.7f,.16f,1.7f,{105,72,43,255});
  if(f.growth){float h=f.growth==1?.3f:(f.growth==2?.55f:.85f);DrawCylinder({f.position.x,y+.18f,f.position.z},.08f,.04f,h,5,GREEN);if(f.growth==3)DrawSphere({f.position.x,y+1.0f,f.position.z},.16f,GOLD);}
 }
 // Market stall near village square.
 float my=TerrainHeight(10,-5);
 DrawCube({10,my+.85f,-5},3,.16f,2,{120,74,42,255});
 DrawCube({10,my+1.75f,-5},3.2f,.14f,2.2f,RED);
 DrawCylinder({8.7f,my+.85f,-5.7f},.06f,.06f,1.8f,6,DARKBROWN);
 DrawCylinder({11.3f,my+.85f,-5.7f},.06f,.06f,1.8f,6,DARKBROWN);
 // Fence around homestead.
 for(int i=0;i<9;i++){float x=3+i*1.0f;float y=TerrainHeight(x,10);DrawCube({x,y+.45f,10},.12f,.9f,.12f,{125,82,49,255});}
 float fenceY=TerrainHeight(7,10);
 DrawCube({7,fenceY+.72f,10},8.2f,.1f,.12f,{145,98,58,255});
}
