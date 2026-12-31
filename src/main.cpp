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
static void saturnRings(Vector3 center,float radius) {
 const float tilt=26.7f*DEG2RAD; const int segments=96;
 for(int band=0;band<76;band++) {
  if(band>=28&&band<=34) continue;
  float r=radius*(1.34f+band*.0054f); Color c=(band%9<4)?Color{222,203,159,205}:Color{132,114,83,170};
  Vector3 prev={center.x+r,center.y,center.z};
  for(int s=1;s<=segments;s++) { float a=2*PI*s/segments; Vector3 next={center.x+r*cosf(a),center.y+r*sinf(a)*sinf(tilt),center.z+r*sinf(a)*cosf(tilt)}; DrawLine3D(prev,next,c); prev=next; }
 }
}
static float hash3(int x,int y,int z) { unsigned n=(unsigned)(x*73856093u ^ y*19349663u ^ z*83492791u); n=(n<<13)^n; return 1.0f-((n*(n*n*15731u+789221u)+1376312589u)&0x7fffffff)/1073741824.0f; }
static float smoothNoise(Vector3 p) {
 int x=(int)floorf(p.x),y=(int)floorf(p.y),z=(int)floorf(p.z); float u=p.x-x,v=p.y-y,w=p.z-z;
 u=u*u*(3-2*u); v=v*v*(3-2*v); w=w*w*(3-2*w);
 float a=Lerp(hash3(x,y,z),hash3(x+1,y,z),u),b=Lerp(hash3(x,y+1,z),hash3(x+1,y+1,z),u);
 float c=Lerp(hash3(x,y,z+1),hash3(x+1,y,z+1),u),d=Lerp(hash3(x,y+1,z+1),hash3(x+1,y+1,z+1),u);
 return Lerp(Lerp(a,b,v),Lerp(c,d,v),w)*.5f+.5f;
}
static float fbm(Vector3 p) { float sum=0,amp=.5f,norm=0; for(int i=0;i<5;i++){sum+=smoothNoise(p)*amp;norm+=amp;p=Vector3Scale(p,2.03f);amp*=.5f;} return sum/norm; }
static float smoothStep(float edge0,float edge1,float x) { float t=Clamp((x-edge0)/(edge1-edge0),0,1); return t*t*(3-2*t); }
static Color blend(Color a,Color b,float t) { t=Clamp(t,0,1); return {(unsigned char)(a.r+(b.r-a.r)*t),(unsigned char)(a.g+(b.g-a.g)*t),(unsigned char)(a.b+(b.b-a.b)*t),255}; }
static Image planetMap(int kind,int width=1536,int height=768) {
 Image im=GenImageColor(width,height,BLACK); Color* px=(Color*)im.data;
 for(int y=0;y<height;y++) for(int x=0;x<width;x++) {
  float lon=((float)x/width-.5f)*2*PI, lat=(.5f-(float)y/height)*PI, c=cosf(lat);
  Vector3 p={c*cosf(lon),sinf(lat),c*sinf(lon)}; float n=fbm(Vector3Scale(p,4.2f)), fine=fbm(Vector3Scale(p,19)), broad=fbm(Vector3Scale(p,2.1f));
  float h=.15f+.72f*n; Color col={0,0,0,255};
  if(kind==8) { float cells=fbm(Vector3Scale(p,28)); col=blend({168,42,12,255},{255,220,82,255},.25f+.75f*cells); col=blend(col,{255,246,180,255},fine*.35f); h=.45f+.35f*cells; }
  else if(kind==9) { float crater=fbm(Vector3Scale(p,42)); col=blend({70,75,82,255},{205,207,200,255},.28f+.72f*n); if(crater>.67f) col=blend(col,{83,86,90,255},.42f); h=.2f+.62f*n; }
  else if(kind==0) { float crater=fbm(Vector3Scale(p,34)); col=blend({67,62,59,255},{174,161,145,255},.35f+.65f*n); if(crater>.69f) col=blend(col,{87,79,71,255},.3f); h=.25f+.55f*n; }
  else if(kind==1) { float bands=fbm({p.x*5,p.y*11,p.z*5}); col=blend({166,111,59,255},{241,211,148,255},.25f+.75f*bands); col=blend(col,{255,226,176,255},fine*.27f); h=.38f+.25f*n; }
  else if(kind==2) {
   float land=broad+.12f*(n-.5f); Color deep={6,25,81,255},sea={20,104,181,255},sand={195,173,112,255},forest={31,113,72,255},high={154,149,130,255};
   float elev=Clamp((land-.485f)*6.5f,0,1); if(land<.485f) col=blend(deep,sea,Clamp(land*1.8f,0,1)); else { col=blend(sand,forest,elev); if(elev>.82f) col=blend(col,high,(elev-.82f)*4.0f); }
   float ice=smoothStep(.82f,.98f,fabsf(p.y)); col=blend(col,{224,238,247,255},ice*.95f);
   float cloud=fbm(Vector3Scale(p,31)); if(cloud>.67f) col=blend(col,{221,230,236,255},Clamp((cloud-.67f)*2.5f,0,.68f)); h=(land<.485f?.12f:.52f+.48f*elev)+ice*.12f;
  }
  else if(kind==3) { col=blend({88,37,27,255},{219,116,69,255},.28f+.72f*n); col=blend(col,{245,194,146,255},fine*.22f); float ice=smoothStep(.84f,.97f,fabsf(p.y)); col=blend(col,{232,222,205,255},ice); h=.27f+.6f*n; }
  else if(kind==4||kind==5) {
   float warp=fbm({p.x*4,p.y*7,p.z*4})-.5f; float stripe=.5f+.5f*sinf((p.y*27+warp*.16f)*PI);
   if(kind==4) { col=blend({112,65,48,255},{232,201,158,255},stripe); col=blend(col,{255,229,191,255},fine*.15f); float storm=expf(-((p.x-.27f)*(p.x-.27f)*25+(p.y+.11f)*(p.y+.11f)*110+(p.z-.43f)*(p.z-.43f)*20)); col=blend(col,{178,70,43,255},storm*.92f); h=.42f+.18f*stripe; }
   else { col=blend({124,99,67,255},{237,218,168,255},stripe); col=blend(col,{255,241,204,255},fine*.12f); h=.45f+.12f*stripe; }
  }
  else { float wave=fbm({p.x*3,p.y*10,p.z*3}); col=blend(kind==6?Color{36,112,151,255}:Color{17,47,145,255},kind==6?Color{153,229,224,255}:Color{92,166,255,255},.25f+.75f*wave); col=blend(col,{197,228,237,255},fine*.12f); h=.46f+.2f*wave; }
  px[y*width+x]={col.r,col.g,col.b,(unsigned char)(Clamp(h,0,1)*255)};
 }
 return im;
}
static const char* planetVs=R"GLSL(#version 330
in vec3 vertexPosition; in vec2 vertexTexCoord; in vec3 vertexNormal;
uniform mat4 mvp; uniform mat4 matModel;
out vec2 uv; out vec3 worldPos; out vec3 worldNormal;
void main(){ vec4 w=matModel*vec4(vertexPosition,1.0); worldPos=w.xyz; worldNormal=normalize(mat3(matModel)*vertexNormal); uv=vertexTexCoord; gl_Position=mvp*vec4(vertexPosition,1.0); }
)GLSL";
static const char* planetFs=R"GLSL(#version 330
in vec2 uv; in vec3 worldPos; in vec3 worldNormal;
uniform sampler2D texture0; uniform vec3 lightPos; uniform vec3 viewPos; uniform float emission; uniform float tick;
out vec4 finalColor;
void main(){ vec4 tex=texture(texture0,uv); vec3 N=normalize(worldNormal); float h=tex.a;
 vec3 T=normalize(dFdx(worldPos)*dFdy(uv.y)-dFdy(worldPos)*dFdx(uv.y)); vec3 B=normalize(cross(N,T)); N=normalize(N-(dFdx(h)*T+dFdy(h)*B)*.42);
 vec3 L=normalize(lightPos-worldPos); vec3 V=normalize(viewPos-worldPos); float diff=max(dot(N,L),0.0); float ocean=step(tex.b,0.42); float spec=pow(max(dot(N,normalize(L+V)),0.0),mix(10.0,72.0,ocean))*mix(.08,.58,ocean)*diff;
 vec3 color=tex.rgb*(.24+diff*.96)+vec3(spec); if(emission>0.0) color=tex.rgb*(.72+emission*(.58+.12*sin(tick*2.0+uv.y*8.0)));
 finalColor=vec4(color,1.0); }
)GLSL";
int main() {
 SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_MSAA_4X_HINT|FLAG_VSYNC_HINT);
 InitWindow(1440,900,"ORRERY — A living solar system"); SetTargetFPS(60);
 Camera3D cam{}; cam.position={0,24,39}; cam.target={0,0,0}; cam.up={0,1,0}; cam.fovy=45; cam.projection=CAMERA_PERSPECTIVE;
 const int W=1440,H=900; (void)W;(void)H;
 std::vector<Vector3> stars; SetRandomSeed(27491); for(int i=0;i<1800;i++) stars.push_back({(float)GetRandomValue(-85,85),(float)GetRandomValue(-34,52),(float)GetRandomValue(-85,85)});
 Shader surface=LoadShaderFromMemory(planetVs,planetFs); int lightLoc=GetShaderLocation(surface,"lightPos"),viewLoc=GetShaderLocation(surface,"viewPos"),emitLoc=GetShaderLocation(surface,"emission"),tickLoc=GetShaderLocation(surface,"tick");
 Model bodies[10]{};
 const char* modelFiles[8]={"Mercury.glb","Venus.glb","Earth.glb","Mars.glb","Jupiter.glb","Saturn.glb","Uranus.glb","Neptune.glb"};
 for(int i=0;i<8;i++) {
  std::string path=std::string(GetApplicationDirectory())+"assets/models/"+modelFiles[i];
  bodies[i]=LoadModel(path.c_str());
  if(bodies[i].meshCount==0) TraceLog(LOG_WARNING,"NASA model failed to load: %s",path.c_str());
  for(int m=0;m<bodies[i].materialCount;m++) bodies[i].materials[m].shader=surface;
 }
 // The Sun and Moon use procedural maps; planetary surfaces use NASA's detailed GLB assets.
 for(int i=8;i<10;i++) { Image image=planetMap(i); Texture2D texture=LoadTextureFromImage(image); UnloadImage(image); SetTextureFilter(texture,TEXTURE_FILTER_TRILINEAR); GenTextureMipmaps(&texture); bodies[i]=LoadModelFromMesh(GenMeshSphere(1.0f,96,144)); bodies[i].materials[0].maps[MATERIAL_MAP_DIFFUSE].texture=texture; bodies[i].materials[0].shader=surface; }
 Vector3 light={0,0,0}; float zero=0,one=1; SetShaderValue(surface,lightLoc,&light,SHADER_UNIFORM_VEC3); SetShaderValue(surface,emitLoc,&zero,SHADER_UNIFORM_FLOAT); SetShaderValue(surface,tickLoc,&zero,SHADER_UNIFORM_FLOAT); SetShaderValue(surface,viewLoc,&cam.position,SHADER_UNIFORM_VEC3);
 float elapsed=0, zoom=52, desired=52, yaw=0, pitch=.20f, speed=1, pulse=0; int selected=-1; bool paused=false, labels=true, orbits=true, trails=true;
 while(!WindowShouldClose()) {
  float dt=GetFrameTime(); elapsed+=paused?0:dt*speed; pulse+=dt;
  if(IsKeyPressed(KEY_SPACE)) paused=!paused; if(IsKeyPressed(KEY_O)) orbits=!orbits; if(IsKeyPressed(KEY_L)) labels=!labels; if(IsKeyPressed(KEY_T)) trails=!trails;
  if(IsKeyPressed(KEY_ONE)) speed=.25f; if(IsKeyPressed(KEY_TWO)) speed=1; if(IsKeyPressed(KEY_THREE)) speed=4;
  float wheel=GetMouseWheelMove(); if(wheel!=0) desired=Clamp(desired*powf(.83f,wheel),5,75);
  if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)||IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) { Vector2 d=GetMouseDelta(); yaw-=d.x*.005f; pitch=Clamp(pitch+d.y*.004f,.12f,1.3f); }
  if(IsKeyDown(KEY_W)||IsKeyDown(KEY_UP)) desired*=.985f; if(IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN)) desired*=1.015f;
  if(IsKeyPressed(KEY_TAB)) { selected=(selected+1)%8; desired=fminf(desired,11.0f); }
  if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&GetMouseY()>=139&&GetMouseY()<173) { int choice=(GetMouseX()-32)/116; if(choice>=0&&choice<8&&GetMouseX()>=32+choice*116) { selected=choice; desired=fminf(desired,11.0f); } }
  zoom=Lerp(zoom,desired,1-expf(-dt*5));
  Vector3 focus=selected<0?Vector3Zero():pos(selected,elapsed); Vector3 offset={sinf(yaw)*zoom,sinf(pitch)*zoom,cosf(yaw)*cosf(pitch)*zoom};
  cam.target=focus; cam.position=Vector3Add(focus,offset);
  SetShaderValue(surface,viewLoc,&cam.position,SHADER_UNIFORM_VEC3); SetShaderValue(surface,tickLoc,&elapsed,SHADER_UNIFORM_FLOAT);
  BeginDrawing(); ClearBackground({4,7,17,255});
  BeginMode3D(cam);
  for(auto s:stars) { float f=(sinf(pulse*1.1f+s.x)*.5f+.5f); DrawSphere(s,.035f+f*.025f,{94,132,181,(unsigned char)(95+f*145)}); }
  SetShaderValue(surface,emitLoc,&one,SHADER_UNIFORM_FLOAT); DrawModelEx(bodies[8],{0,0,0}, {0,1,0},elapsed*6,{1.45f,1.45f,1.45f},WHITE); SetShaderValue(surface,emitLoc,&zero,SHADER_UNIFORM_FLOAT);
  DrawCircle3D({0,0,0},1.58f,{1,0,0},90,{255,148,48,100}); DrawCircle3D({0,0,0},1.76f,{1,0,0},90,{255,87,28,60});
  for(int i=0;i<8;i++) {
    if(orbits) ring(planets[i].orbit,{61,82,117,105});
    Vector3 p=pos(i,elapsed); float rad=planets[i].radius;
    if(trails) for(int k=1;k<38;k++) { float a=elapsed*planets[i].speed-(float)k*.018f+(float)i*.83f; float b=a+.018f; Color tc=planets[i].color; tc.a=(unsigned char)(105*(38-k)/38); DrawLine3D({cosf(a)*planets[i].orbit,.025f,sinf(a)*planets[i].orbit},{cosf(b)*planets[i].orbit,.025f,sinf(b)*planets[i].orbit},tc); }
    float modelScale=rad/500.0f;
    DrawModelEx(bodies[i],p,{0,1,0},elapsed*(.25f+i*.21f),{modelScale,modelScale,modelScale},WHITE);
    if(i==5) { Vector3 titan=Vector3Add(p,{cosf(elapsed*.7f)*1.72f,.22f,sinf(elapsed*.7f)*1.72f}); DrawModelEx(bodies[9],titan,{0,1,0},elapsed*.5f,{.15f,.15f,.15f},WHITE); }
    if(i==2) { Vector3 moon=Vector3Add(p,{cosf(elapsed*2)*.75f,.08f,sinf(elapsed*2)*.75f}); DrawModelEx(bodies[9],moon,{0,1,0},elapsed*1.8f,{.095f,.095f,.095f},WHITE); }
    if(i==selected) { DrawCircle3D(p,rad*1.23f,{1,0,0},90,{111,204,255,205}); DrawCircle3D(p,rad*1.26f,{1,0,0},90,{111,204,255,75}); }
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
  if(selected>=0) { const auto& p=planets[selected]; DrawText("TARGET  /  PLANET PROFILE",46,sh-184,9,{91,137,173,255}); DrawText(p.name,46,sh-161,24,RAYWHITE); DrawText(p.type,47,sh-132,10,{107,174,220,255}); DrawText(p.fact,47,sh-105,12,{180,196,217,255}); DrawLine(47,sh-82,310,sh-82,{39,60,84,255}); DrawText(TextFormat("ORBIT  %.2f AU",p.orbit/10),47,sh-66,10,{127,150,180,255}); DrawText(TextFormat("SIM RATE  %.2f x",speed),177,sh-66,10,{127,150,180,255}); }
  else { DrawText("SYSTEM  /  OVERVIEW",46,sh-184,9,{91,137,173,255}); DrawText("Solar system",46,sh-159,24,RAYWHITE); DrawText("8 planets  ·  1 star  ·  1 moon",47,sh-130,11,{180,196,217,255}); DrawText("Select a planet to enter follow view.",47,sh-104,10,{127,150,180,255}); DrawLine(47,sh-82,310,sh-82,{39,60,84,255}); DrawText("ORBIT SCALE  /  VISUALIZED",47,sh-66,10,{127,150,180,255}); }
  DrawRectangleRounded({(float)sw-296,(float)sh-205,270,174},.08f,8,{9,16,30,222}); DrawText("FLIGHT CONTROLS",sw-276,sh-182,10,{110,144,184,255});
  DrawText("SCROLL   zoom in / out",sw-276,sh-157,11,{177,195,219,255}); DrawText("DRAG      orbit camera",sw-276,sh-136,11,{177,195,219,255}); DrawText("TAB        next planet",sw-276,sh-115,11,{177,195,219,255}); DrawText("SPACE    pause   ·   1 2 3 speed",sw-276,sh-94,10,{177,195,219,255});
  DrawText(TextFormat("%s  ·  ORBITS %s  ·  LABELS %s",paused?"PAUSED":"LIVE",orbits?"ON":"OFF",labels?"ON":"OFF"),sw-276,sh-67,9,{91,137,173,255});
  // Compact mission clock: gives the scene a clear time reference without covering the planets.
  float tx=sw*.5f-270, ty=sh-83; DrawRectangleRounded({tx,ty,540,54},.12f,8,{8,15,28,235}); DrawRectangleRoundedLines({tx,ty,540,54},.12f,8,{36,58,84,255});
  DrawText("SYSTEM CLOCK",tx+15,ty+9,9,{91,137,173,255}); DrawText(TextFormat("DAY  %06.1f   ·   %s   ·   %.2f×",elapsed*16.4f,paused?"PAUSED":"RUNNING",speed),tx+142,ty+8,10,{190,211,235,255});
  DrawRectangleRounded({tx+15,ty+34,510,3},.5f,4,{32,48,69,255});
  for(int i=0;i<8;i++) { float x=tx+15+510*(float)i/7.0f; DrawCircle((int)x,(int)ty+35,2.5f,planets[i].color); }
  DrawCircle((int)(tx+15+510*fmodf(elapsed*.025f,1.0f)),(int)ty+35,4,{225,241,255,255});
  if(labels) { DrawText("O  ORBITS     L  LABELS     T  TRAILS",sw/2-119,sh-19,9,{94,120,152,255}); }
  DrawCircle(sw-31,sh-29,3,{85,237,174,255}); DrawText("REAL-TIME",sw-116,sh-34,9,{119,154,181,255});
  EndDrawing();
 }
 CloseWindow(); for(auto& body:bodies) UnloadModel(body); UnloadShader(surface); return 0;
}
