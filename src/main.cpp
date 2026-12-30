#include "Game.h"
int main(){
 SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_MSAA_4X_HINT);
 InitWindow(1366,768,"Village Life v1.0 - Expanded World");
 SetExitKey(KEY_NULL);SetTargetFPS(60);
 Game g;InitGame(g);
 while(!WindowShouldClose() && !g.quitRequested){float dt=GetFrameTime();UpdateGame(g,dt);BeginDrawing();DrawGame(g);EndDrawing();}
 if(g.audio.ready){StopMusicStream(g.audio.music);UnloadMusicStream(g.audio.music);UnloadSound(g.audio.ambience);UnloadSound(g.audio.footsteps);UnloadSound(g.audio.pickup);UnloadSound(g.audio.action);CloseAudioDevice();}
 CloseWindow();return 0;
}
