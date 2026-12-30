
#include "Systems.h"
#include "World.h"
#include <cmath>
#include <string>

static float Dist(Vector3 a,Vector3 b){
    float x=a.x-b.x,z=a.z-b.z;
    return sqrtf(x*x+z*z);
}
static const char* ItemName(int t){
    return t==1?"kayu":(t==2?"batu":"makanan");
}
void Interact(Game&g){
    int nearest=-1;
    float best=4.0f;
    for(size_t i=0;i<g.villagers.size();i++){
        float d=Dist(g.player.position,g.villagers[i].position);
        if(d<best){best=d;nearest=(int)i;}
    }
    if(nearest>=0){
        Villager&n=g.villagers[(size_t)nearest];
        g.showDialogue=true;
        if(n.requestType==0){
            g.dialogueText=n.name+": Hai! Aku tidak membutuhkan bantuan sekarang. Semoga harimu menyenangkan.";
        }else if(n.requestDone){
            g.dialogueText=n.name+": Terima kasih banyak atas bantuanmu!";
        }else{
            int have=n.requestType==1?g.inventory.wood:(n.requestType==2?g.inventory.stone:g.inventory.food);
            if(have>=n.requestAmount){
                if(n.requestType==1)g.inventory.wood-=n.requestAmount;
                else if(n.requestType==2)g.inventory.stone-=n.requestAmount;
                else g.inventory.food-=n.requestAmount;
                int reward=n.requestAmount*7+5;
                g.inventory.money+=reward;
                n.requestDone=true;
                g.dialogueText=n.name+": Terima kasih! Ini "+std::to_string(reward)+" koin sebagai hadiah.";
                PlayAction(g);
            }else{
                g.dialogueText=n.name+": Bisa bantu aku? Aku membutuhkan "+
                    std::to_string(n.requestAmount)+" "+ItemName(n.requestType)+
                    ". Kamu punya "+std::to_string(have)+".";
            }
        }
        return;
    }

    // Gather resources by interacting nearby.
    for(auto&t:g.trees){
        if(t.x<300&&Dist(g.player.position,t)<2.6f){
            ++g.inventory.wood;t.x+=500;
            SetMessage(g,"Mengumpulkan 1 kayu.");PlayPickup(g);return;
        }
    }
    for(auto&r:g.rocks){
        if(r.x<300&&Dist(g.player.position,r)<2.2f){
            ++g.inventory.stone;r.x+=500;
            SetMessage(g,"Mengumpulkan 1 batu.");PlayPickup(g);return;
        }
    }

    // Fishing spot: stand near the river bank on the east side.
    if(g.player.position.x>84.0f&&g.player.position.x<108.0f&&
       fabsf(g.player.position.z)<220.0f){
        if(g.inventory.food<99){
            ++g.inventory.food;
            ++g.fishCaught;
            SetMessage(g,"Kamu mendapat ikan! +1 makanan.");
            PlayPickup(g);
        }else SetMessage(g,"Tas makanan penuh.");
        return;
    }
    SetMessage(g,"Tidak ada orang atau barang di dekatmu.");
}

void UpdateSystems(Game&g,float dt){
    if(g.fishingCooldown>0)g.fishingCooldown-=dt;

    if(IsKeyPressed(KEY_E)){
        if(g.showDialogue)g.showDialogue=false;
        else Interact(g);
    }

    // Farming: plant, then harvest after a few in-game days.
    if(IsKeyPressed(KEY_F)){
        bool found=false;
        for(auto&f:g.farms){
            if(Dist(g.player.position,f.position)<2.5f){
                found=true;
                if(f.growth==0&&g.inventory.seeds>0){
                    --g.inventory.seeds;f.growth=1;
                    SetMessage(g,"Benih ditanam. Tanaman tumbuh setiap hari.");
                }else if(f.growth==3){
                    f.growth=0;++g.inventory.food;
                    SetMessage(g,"Panen berhasil! +1 makanan.");
                    PlayPickup(g);
                }else if(f.growth==0){
                    SetMessage(g,"Kamu kehabisan benih. Beli di pasar.");
                }else{
                    SetMessage(g,"Tanaman masih tumbuh. Kembali nanti.");
                }
                PlayAction(g);break;
            }
        }
        if(!found)SetMessage(g,"Dekati petak kebun untuk menanam atau panen.");
    }

    // Fishing: press F near water (takes priority over farming only if no farm nearby).
    if(IsKeyPressed(KEY_G)){
        if(g.player.position.x>82.0f&&g.player.position.x<110.0f&&
           fabsf(g.player.position.z)<225.0f){
            if(g.fishingCooldown<=0){
                g.fishingCooldown=2.0f;
                ++g.inventory.food;++g.fishCaught;
                SetMessage(g,"Memancing berhasil: +1 ikan.");
                PlayPickup(g);
            }else SetMessage(g,"Tunggu sebentar sebelum memancing lagi.");
        }else SetMessage(g,"Pergi ke tepi sungai untuk memancing.");
    }
}
void DrawHUD(const Game&g){
    int h=(int)(g.dayMinutes/60),m=(int)g.dayMinutes%60;
    DrawRectangle(GetScreenWidth()-205,12,190,68,Fade(BLACK,.58f));
    DrawText(TextFormat("Day %d",g.day),GetScreenWidth()-190,22,18,RAYWHITE);
    DrawText(TextFormat("%02d:%02d",h,m),GetScreenWidth()-190,48,20,GOLD);
    DrawRectangle(12,GetScreenHeight()-48,390,36,Fade(BLACK,.58f));
    DrawText(TextFormat("Wood %d | Stone %d | Food %d | $%d",
        g.inventory.wood,g.inventory.stone,g.inventory.food,g.inventory.money),
        22,GetScreenHeight()-39,16,RAYWHITE);

    // Inventory icon/button at top-right, below the clock.
    int ix=GetScreenWidth()-70,iy=96;
    DrawRectangle(ix-25,iy-10,55,48,Fade(BLACK,.65f));
    DrawRectangleLines(ix-25,iy-10,55,48,GOLD);
    DrawRectangle(ix-13,iy+2,31,25,{190,145,75,255});
    DrawRectangleLines(ix-13,iy+2,31,25,{255,220,150,255});
    DrawLine(ix-7,iy+2,ix-4,iy-4,GOLD);
    DrawLine(ix+12,iy+2,ix+9,iy-4,GOLD);
    DrawText("I",ix-4,iy+8,15,WHITE);
}
