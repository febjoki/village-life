#pragma once
#include "raylib.h"
#include <string>
#include <vector>

struct Player {
    Vector3 position{0,0,8};
    Vector3 velocity{0,0,0};
    float yaw=0, walkTime=0, stepTimer=0;
    bool grounded=true;
};
struct Villager {
    std::string name;
    Vector3 position{0,0,0}, home{0,0,0}, work{0,0,0}, target{0,0,0};
    Color shirt{200,120,70,255};
    float yaw=0, speed=1.0f, walkTime=0;
    int requestType=0; // 0 none, 1 wood, 2 stone, 3 food
    int requestAmount=0;
    bool requestDone=false;
};
struct Inventory { int wood=0,stone=0,food=0,seeds=3,money=35; };
struct FarmPlot { Vector3 position; int growth=0; };
struct AudioAssets { Music music{}; Sound ambience{},footsteps{},pickup{},action{}; bool ready=false; };

struct Game {
    Player player;
    std::vector<Villager> villagers;
    Inventory inventory;
    std::vector<FarmPlot> farms;
    std::vector<Vector3> trees,rocks,houses;
    Camera3D camera{};
    AudioAssets audio;
    float dayMinutes=8*60.0f,elapsed=0,cameraYaw=0,cameraPitch=.34f,cameraDistance=12.0f;
    int day=1, selectedNPC=-1, menuSelection=0;
    bool showInventory=false,showJournal=false,showDialogue=false,showHelp=true;
    bool menuOpen=false, quitRequested=false;
    bool fishingMode=false;
    float fishingCooldown=0.0f;
    int fishCaught=0;
    std::string dialogueText="Selamat datang di desa!";
    std::string message;
    float messageTimer=0;
};
void InitGame(Game&g);
void UpdateGame(Game&g,float dt);
void DrawGame(Game&g);
void SaveGame(const Game&g);
void LoadGame(Game&g);
void SetMessage(Game&g,const std::string&msg);
void PlayPickup(Game&g);
void PlayAction(Game&g);
