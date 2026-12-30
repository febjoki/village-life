#include "Game.h"
#include "World.h"
#include "Player.h"
#include "NPC.h"
#include "Systems.h"
#include <cmath>
#include <cstdio>
void SetMessage(Game&g,const std::string&m){g.message=m;g.messageTimer=3;}
void PlayPickup(Game&g){if(g.audio.ready)PlaySound(g.audio.pickup);}
void PlayAction(Game&g){if(g.audio.ready)PlaySound(g.audio.action);}
void InitGame(Game&g){
 InitWorld(g);InitNPC(g);
 g.player.position={0,TerrainHeight(0,8),8};
 g.camera.up={0,1,0};g.camera.fovy=58;g.camera.projection=CAMERA_PERSPECTIVE;
 InitAudioDevice();
 g.audio.music=LoadMusicStream("assets/audio/village_theme.wav");
 g.audio.ambience=LoadSound("assets/audio/village_ambience.wav");
 g.audio.footsteps=LoadSound("assets/audio/footsteps.wav");
 g.audio.pickup=LoadSound("assets/audio/pickup.wav");
 g.audio.action=LoadSound("assets/audio/action.wav");
 g.audio.ready=(g.audio.music.stream.buffer!=nullptr);
 if(g.audio.ready){g.audio.music.looping=true;PlayMusicStream(g.audio.music);SetMusicVolume(g.audio.music,.28f);SetSoundVolume(g.audio.ambience,.20f);SetSoundVolume(g.audio.footsteps,.38f);SetSoundVolume(g.audio.pickup,.5f);SetSoundVolume(g.audio.action,.4f);PlaySound(g.audio.ambience);}
}
void UpdateGame(Game&g,float dt){
 if(g.audio.ready)UpdateMusicStream(g.audio.music);

 // ESC opens/closes pause menu. All menu controls are keyboard-only.
 if(IsKeyPressed(KEY_ESCAPE)){
   if(g.showDialogue)g.showDialogue=false;
   else if(g.menuOpen)g.menuOpen=false;
   else {
     g.menuOpen=true;
     g.menuSelection=0;
     g.showInventory=false;
     g.showJournal=false;
   }
 }

 if(g.menuOpen){
   const int menuCount=5;
   if(IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_W)){
     g.menuSelection=(g.menuSelection+menuCount-1)%menuCount;
   }
   if(IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_S)){
     g.menuSelection=(g.menuSelection+1)%menuCount;
   }
   if(IsKeyPressed(KEY_ENTER)||IsKeyPressed(KEY_KP_ENTER)){
     switch(g.menuSelection){
       case 0:
         g.player.position={0,TerrainHeight(0,8),8};
         g.player.velocity={0,0,0};
         g.inventory=Inventory{};
         g.day=1;
         g.dayMinutes=8*60.0f;
         g.fishCaught=0;
         g.showDialogue=false;
         g.showInventory=false;
         g.showJournal=false;
         for(auto&f:g.farms)f.growth=0;
         for(auto&n:g.villagers){
           n.position=n.home;
           n.requestDone=false;
         }
         SetMessage(g,"Memulai permainan baru.");
         break;
       case 1:
         SaveGame(g);
         SetMessage(g,"Game tersimpan.");
         break;
       case 2:
         LoadGame(g);
         break;
       case 3:
         g.showInventory=true;
         break;
       case 4:
         g.quitRequested=true;
         break;
     }
     g.menuOpen=false;
   }
 }else{
   if(IsKeyPressed(KEY_I))g.showInventory=!g.showInventory;
   if(IsKeyPressed(KEY_J))g.showJournal=!g.showJournal;
   if(IsKeyPressed(KEY_H))g.showHelp=!g.showHelp;
   if(IsKeyPressed(KEY_P)){SaveGame(g);SetMessage(g,"Game tersimpan.");}
   if(IsKeyPressed(KEY_L))LoadGame(g);

   if(g.showDialogue){
     if(IsKeyPressed(KEY_E)||IsKeyPressed(KEY_ENTER))g.showDialogue=false;
   }else if(!g.showInventory&&!g.showJournal){
     UpdatePlayer(g,dt);
     UpdateNPC(g,dt);
     UpdateWorld(g,dt);
     UpdateSystems(g,dt);
   }
 }

 // Camera follows player automatically; no mouse input is used.
 g.elapsed+=dt;
 if(g.messageTimer>0)g.messageTimer-=dt;

 Vector3 target={g.player.position.x,g.player.position.y+1.2f,g.player.position.z};
 float cp=cosf(g.cameraPitch);
 Vector3 off={
   sinf(g.cameraYaw)*cp*g.cameraDistance,
   sinf(g.cameraPitch)*g.cameraDistance,
   cosf(g.cameraYaw)*cp*g.cameraDistance
 };
 g.camera.target=target;
 g.camera.position={target.x+off.x,target.y+off.y,target.z+off.z};
}
static void DrawClouds(float t){
 // Multiple soft-edged low-poly cloud banks drift slowly across the sky.
 for(int i=0;i<11;i++){
   float x=fmodf((float)i*38.0f+t*1.5f+120.0f,260.0f)-130.0f;
   float z=-105.0f-(i%3)*25.0f;float y=38.0f+(i%4)*3.5f;
   Color c={247,250,255,235};
   DrawSphere({x,y,z},7.0f,c);DrawSphere({x+6,y+1.5f,z},8.5f,c);
   DrawSphere({x+13,y,z+1},6.2f,c);DrawSphere({x+4,y-2,z+3},5.2f,c);
 }
}
void DrawGame(Game&g){
 float light=(sinf((g.dayMinutes/1440)*2*PI-PI/2)+1)*.5f;
 Color sky=ColorLerp(Color{20,29,58,255},Color{120,190,238,255},light);
 ClearBackground(sky);
 // Large distant atmospheric sun and layered clouds in world space.
 BeginMode3D(g.camera);
 DrawSphere({-75,65,-125},10.0f,Color{255,230,160,255});
 DrawClouds(g.elapsed);
 DrawWorld(g);DrawPlayer(g);DrawNPC(g);
 EndMode3D();
 for(size_t i=0;i<g.villagers.size();++i){
   const auto&n=g.villagers[i];
   Vector2 p=GetWorldToScreen({n.position.x,n.position.y+2.15f,n.position.z},g.camera);
   if(p.x>0&&p.x<GetScreenWidth()&&p.y>0&&p.y<GetScreenHeight())
     DrawText(n.name.c_str(),(int)p.x-MeasureText(n.name.c_str(),12)/2,(int)p.y,12,WHITE);
 }
 // Floating request markers over villagers who need help.
 for(const auto& n:g.villagers){
   if(n.requestType!=0 && !n.requestDone){
     Vector2 q=GetWorldToScreen({n.position.x,n.position.y+2.55f,n.position.z},g.camera);
     if(q.x>0&&q.x<GetScreenWidth()&&q.y>0&&q.y<GetScreenHeight()){
       DrawCircle((int)q.x,(int)q.y,9,GOLD);
       DrawText("!",(int)q.x-3,(int)q.y-7,14,DARKBROWN);
     }
   }
 }
 DrawHUD(g);
 if(g.showInventory){
  DrawRectangle(350,140,580,430,Fade(BLACK,.92f));DrawRectangleLines(350,140,580,430,GOLD);
  DrawText("INVENTORY",380,165,28,GOLD);
  DrawText(TextFormat("Wood: %d",g.inventory.wood),390,225,22,RAYWHITE);
  DrawText(TextFormat("Stone: %d",g.inventory.stone),390,260,22,RAYWHITE);
  DrawText(TextFormat("Food: %d",g.inventory.food),390,295,22,RAYWHITE);
  DrawText(TextFormat("Seeds: %d",g.inventory.seeds),390,330,22,RAYWHITE);
  DrawText(TextFormat("Money: %d coins",g.inventory.money),390,365,22,RAYWHITE);
  DrawText("I / ESC untuk menutup",380,520,16,LIGHTGRAY);
 }
 if(g.showJournal){
  DrawRectangle(300,140,760,450,Fade(BLACK,.92f));DrawRectangleLines(300,140,760,450,SKYBLUE);
  DrawText("VILLAGE JOURNAL",330,165,28,SKYBLUE);
  DrawText(TextFormat("Hari: %d | Penduduk: %d",g.day,(int)g.villagers.size()),330,220,20,RAYWHITE);
  DrawText("Dekati penduduk dan tekan E untuk melihat permintaan.",330,260,18,RAYWHITE);
  DrawText("Sebagian warga tidak membutuhkan bantuan saat ini.",330,295,18,LIGHTGRAY);
  DrawText("Permintaan dapat berupa kayu, batu, atau makanan.",330,330,18,LIGHTGRAY);
 }
 if(g.showDialogue){
  int y=GetScreenHeight()-190;DrawRectangle(130,y,GetScreenWidth()-260,150,Fade(BLACK,.94f));
  DrawRectangleLines(130,y,GetScreenWidth()-260,150,GOLD);
  DrawText("WARGA DESA",155,y+15,18,GOLD);
  DrawText(g.dialogueText.c_str(),155,y+50,18,RAYWHITE);
  DrawText("E / ENTER: tutup dialog     ESC: tutup",155,y+112,14,LIGHTGRAY);
 }
 if(g.showHelp){
  DrawRectangle(12,12,375,180,Fade(BLACK,.64f));
  DrawText("VILLAGE LIFE v1.3",25,22,21,GOLD);
  DrawText("WASD bergerak | Shift lari | Space lompat",25,55,14,RAYWHITE);
  DrawText("E bicara/ambil | F kebun | G memancing",25,80,14,RAYWHITE);
  DrawText("I inventory | J jurnal | P simpan | L muat",25,105,14,RAYWHITE);
  DrawText("15 penduduk dengan permintaan berbeda",25,130,14,RAYWHITE);
  DrawText("H bantuan | Kamera mengikuti pemain",25,155,14,RAYWHITE);
 }
 if(g.menuOpen){
   int cx=GetScreenWidth()/2;
   int top=GetScreenHeight()/2-190;
   DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Fade(BLACK,.62f));
   DrawRectangle(cx-190,top,380,390,Color{35,49,62,245});
   DrawRectangleLines(cx-190,top,380,390,GOLD);
   DrawText("VILLAGE LIFE",cx-125,top+22,27,GOLD);
   DrawText("PAUSE MENU",cx-70,top+57,17,RAYWHITE);

   const char* labels[]={"NEW GAME","SAVE GAME","LOAD GAME","INVENTORY","QUIT"};
   for(int i=0;i<5;i++){
     Rectangle r={(float)(cx-145),(float)(top+100+i*52),290,40};
     bool selected=(g.menuSelection==i);
     DrawRectangleRec(r,selected?Color{119,145,155,255}:Color{62,82,94,255});
     DrawRectangleLinesEx(r,selected?2.0f:1.0f,selected?GOLD:GRAY);
     if(selected)DrawText(">",(int)r.x+8,(int)r.y+10,18,GOLD);
     DrawText(labels[i],(int)r.x+28,(int)r.y+10,18,RAYWHITE);
   }
   DrawText("UP/DOWN atau W/S: pilih",cx-145,top+355,13,LIGHTGRAY);
   DrawText("ENTER: konfirmasi | ESC: kembali",cx-145,top+372,13,LIGHTGRAY);
 }
 if(g.messageTimer>0&&!g.message.empty()){
  int w=MeasureText(g.message.c_str(),20);DrawRectangle(GetScreenWidth()/2-w/2-18,24,w+36,42,Fade(BLACK,.8f));
  DrawText(g.message.c_str(),GetScreenWidth()/2-w/2,35,20,YELLOW);
 }
}
void SaveGame(const Game&g){
 FILE*f=fopen("villagelife_save.dat","wb");if(!f)return;
 fwrite(&g.player.position,sizeof(Vector3),1,f);fwrite(&g.inventory,sizeof(Inventory),1,f);
 fwrite(&g.dayMinutes,sizeof(float),1,f);fwrite(&g.day,sizeof(int),1,f);fclose(f);
}
void LoadGame(Game&g){
 FILE*f=fopen("villagelife_save.dat","rb");if(!f){SetMessage(g,"Save tidak ditemukan.");return;}
 fread(&g.player.position,sizeof(Vector3),1,f);fread(&g.inventory,sizeof(Inventory),1,f);
 fread(&g.dayMinutes,sizeof(float),1,f);fread(&g.day,sizeof(int),1,f);fclose(f);SetMessage(g,"Game berhasil dimuat.");
}
