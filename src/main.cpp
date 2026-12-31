#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

struct Planet { const char* name; float orbit, radius, speed; Color color; const char* type; const char* fact; };
static const Planet planets[] = {
 {"Mercury",4.0f,.19f,1.60f,{177,165,151,255},"TERRESTRIAL","A year lasts just 88 Earth days."},
 {"Venus",6.2f,.34f,1.15f,{236,177,104,255},"TERRESTRIAL","The hottest planet: 465 °C."},
 {"Earth",8.8f,.37f,.85f,{70,151,238,255},"TERRESTRIAL","Our pale blue dot. Home."},
 {"Mars",11.5f,.28f,.68f,{219,102,70,255},"TERRESTRIAL","Olympus Mons is a giant volcano."},
 {"Jupiter",16.0f,.95f,.38f,{218,174,132,255},"GAS GIANT","Its Great Red Spot is a storm."},
 {"Saturn",21.2f,.78f,.27f,{224,202,143,255},"GAS GIANT","Its rings span 282,000 km."},
 {"Uranus",26.0f,.54f,.19f,{124,211,219,255},"ICE GIANT","It rotates almost on its side."},
 {"Neptune",30.4f,.52f,.14f,{74,119,235,255},"ICE GIANT","Winds can exceed 2,000 km/h."}
};
static Vector3 pos(int i, float t) { float a=t*planets[i].speed+(float)i*.83f; return {cosf(a)*planets[i].orbit,0,sinf(a)*planets[i].orbit}; }
static void ring(float r, Color c) { DrawCircle3D({0,0,0},r,{1,0,0},90,c); }
int main() {
 SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_MSAA_4X_HINT|FLAG_VSYNC_HINT);
 InitWindow(1440,900,"ORRERY — A living solar system"); SetTargetFPS(60);
 Camera3D cam{}; cam.position={0,24,39}; cam.target={0,0,0}; cam.up={0,1,0}; cam.fovy=45; cam.projection=CAMERA_PERSPECTIVE;
 const int W=1440,H=900; (void)W;(void)H;
 std::vector<Vector3> stars; SetRandomSeed(27491); for(int i=0;i<1100;i++) stars.push_back({(float)GetRandomValue(-85,85),(float)GetRandomValue(-34,52),(float)GetRandomValue(-85,85)});
 float elapsed=0, zoom=39, desired=39, yaw=0, pitch=.48f, speed=1, pulse=0; int selected=2; bool paused=false, labels=true, orbits=true, trails=true;
 while(!WindowShouldClose()) {
  float dt=GetFrameTime(); elapsed+=paused?0:dt*speed; pulse+=dt;
  if(IsKeyPressed(KEY_SPACE)) paused=!paused; if(IsKeyPressed(KEY_O)) orbits=!orbits; if(IsKeyPressed(KEY_L)) labels=!labels; if(IsKeyPressed(KEY_T)) trails=!trails;
  if(IsKeyPressed(KEY_ONE)) speed=.25f; if(IsKeyPressed(KEY_TWO)) speed=1; if(IsKeyPressed(KEY_THREE)) speed=4;
  float wheel=GetMouseWheelMove(); if(wheel!=0) desired=Clamp(desired*powf(.83f,wheel),5,75);
  if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)||IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) { Vector2 d=GetMouseDelta(); yaw-=d.x*.005f; pitch=Clamp(pitch+d.y*.004f,.12f,1.3f); }
  if(IsKeyDown(KEY_W)||IsKeyDown(KEY_UP)) desired*=.985f; if(IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN)) desired*=1.015f;
  if(IsKeyPressed(KEY_TAB)) selected=(selected+1)%8;
  zoom=Lerp(zoom,desired,1-expf(-dt*5));
  Vector3 focus=selected<0?Vector3Zero():pos(selected,elapsed); Vector3 offset={sinf(yaw)*zoom,sinf(pitch)*zoom,cosf(yaw)*cosf(pitch)*zoom};
  cam.target=focus; cam.position=Vector3Add(focus,offset);
  BeginDrawing(); ClearBackground({4,7,17,255});
  BeginMode3D(cam);
  for(auto s:stars) { float f=(sinf(pulse*1.1f+s.x)*.5f+.5f); DrawSphere(s,.035f+f*.025f,{94,132,181,(unsigned char)(95+f*145)}); }
  DrawSphere({0,0,0},1.42f,{255,176,47,255}); DrawSphereWires({0,0,0},1.46f,24,24,{255,111,30,80});
  for(int i=0;i<8;i++) {
    if(orbits) ring(planets[i].orbit,{61,82,117,105});
    Vector3 p=pos(i,elapsed); float rad=planets[i].radius;
    if(trails) for(int k=1;k<38;k++) { float a=elapsed*planets[i].speed-(float)k*.018f+(float)i*.83f; float b=a+.018f; Color tc=planets[i].color; tc.a=(unsigned char)(105*(38-k)/38); DrawLine3D({cosf(a)*planets[i].orbit,.025f,sinf(a)*planets[i].orbit},{cosf(b)*planets[i].orbit,.025f,sinf(b)*planets[i].orbit},tc); }
    DrawSphere(p,rad,planets[i].color); DrawSphereWires(p,rad*1.012f,18,18,{255,255,255,24});
    // Atmospheric halo
    DrawSphereWires(p,rad*1.10f,16,16,{planets[i].color.r,planets[i].color.g,planets[i].color.b,45});
    if(i==5) { DrawCircle3D(p,rad*1.65f,{1,0,0},72,{199,174,126,185}); DrawCircle3D(p,rad*1.40f,{1,0,0},72,{102,84,66,210}); }
    if(i==2) { Vector3 moon=Vector3Add(p,{cosf(elapsed*2)*.75f,.08f,sinf(elapsed*2)*.75f}); DrawSphere(moon,.095f,{191,199,210,255}); }
    if(i==selected) DrawSphereWires(p,rad*1.24f,20,20,{111,204,255,200});
  }
  EndMode3D();
  int sw=GetScreenWidth(), sh=GetScreenHeight();
  if(labels) for(int i=0;i<8;i++) { Vector3 p=pos(i,elapsed); p.y=planets[i].radius+.25f; Vector2 q=GetWorldToScreen(p,cam); if(q.x>5&&q.x<sw-70&&q.y>118&&q.y<sh-215) { DrawCircle((int)q.x,(int)q.y+5,2,planets[i].color); DrawText(planets[i].name,(int)q.x+7,(int)q.y,10,{169,190,218,220}); } }
  DrawRectangleGradientV(0,0,sw,116,{5,9,20,238},{5,9,20,0});
  DrawText("O R R E R Y",30,25,24,{228,239,255,255}); DrawText("A LIVING SOLAR SYSTEM",32,57,10,{103,139,184,255});
  DrawText("SOL  /  LOCAL GROUP",sw-220,29,10,{105,137,176,255}); DrawText(TextFormat("SIMULATION  %05.1f d",elapsed*16.4f),sw-220,48,13,{193,211,233,255});
  DrawText("PLANETS",32,119,10,{102,132,169,255});
  for(int i=0;i<8;i++) { int x=32+i*116; bool active=i==selected; DrawRectangleRounded({(float)x,139,103,34},.25f,6,active?Color{42,92,139,230}:Color{17,26,43,205}); DrawCircle(x+13,156,3,planets[i].color); DrawText(planets[i].name,x+23,150,11,active?RAYWHITE:Color{159,178,205,255}); }
  // Left information card
  DrawRectangleRounded({26,(float)sh-205,310,174},.08f,8,{9,16,30,222}); DrawRectangle(26,sh-205,2,174,{81,191,255,255});
  if(selected>=0) { const auto& p=planets[selected]; DrawText(p.name,46,sh-182,24,RAYWHITE); DrawText(p.type,47,sh-150,10,{107,174,220,255}); DrawText(p.fact,47,sh-119,12,{180,196,217,255}); DrawText(TextFormat("ORBIT   %.1f AU",p.orbit/10),47,sh-88,10,{127,150,180,255}); DrawText(TextFormat("VELOCITY   %.2f x",speed),47,sh-69,10,{127,150,180,255}); }
  DrawRectangleRounded({(float)sw-296,(float)sh-205,270,174},.08f,8,{9,16,30,222}); DrawText("FLIGHT CONTROLS",sw-276,sh-182,10,{110,144,184,255});
  DrawText("SCROLL   zoom in / out",sw-276,sh-157,11,{177,195,219,255}); DrawText("DRAG      orbit camera",sw-276,sh-136,11,{177,195,219,255}); DrawText("TAB        next planet",sw-276,sh-115,11,{177,195,219,255}); DrawText("SPACE    pause   ·   1 2 3 speed",sw-276,sh-94,10,{177,195,219,255});
  DrawText(TextFormat("%s  ·  ORBITS %s  ·  LABELS %s",paused?"PAUSED":"LIVE",orbits?"ON":"OFF",labels?"ON":"OFF"),sw-276,sh-67,9,{91,137,173,255});
  if(labels) { DrawText("O  orbits     L  labels     T  trails",sw/2-110,sh-27,10,{94,120,152,255}); }
  DrawCircle(sw-31,sh-29,3,{85,237,174,255}); DrawText("REAL-TIME",sw-116,sh-34,9,{119,154,181,255});
  EndDrawing();
 }
 CloseWindow(); return 0;
}
