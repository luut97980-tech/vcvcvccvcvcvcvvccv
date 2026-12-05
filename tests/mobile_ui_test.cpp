#define VT_MENU_HAS_SPEED 1
#include "mobile_menu.hpp"
#include "imgui_internal.h"
#include <cassert>
#include <map>
#include <string>
#include <cstdio>
#include <limits>
static std::map<ImGuiID,ImRect>rects;static std::map<ImGuiID,std::string>names;static std::map<std::string,ImRect>items;
void ImGuiTestEngineHook_ItemAdd(ImGuiContext*,ImGuiID id,const ImRect&r,const ImGuiLastItemData*){rects[id]=r;if(names.contains(id))items[names[id]]=r;}
void ImGuiTestEngineHook_ItemInfo(ImGuiContext*,ImGuiID id,const char*l,ImGuiItemStatusFlags){names[id]=l;if(rects.contains(id))items[l]=rects[id];}
void ImGuiTestEngineHook_Log(ImGuiContext*,const char*,...){}
const char*ImGuiTestEngine_FindItemDebugLabel(ImGuiContext*,ImGuiID){return "PTG";}
int main(){using namespace vt::ios;
 Model m;Actions a;int toggles=0,last=-1,saves=0,copies=0,clears=0,pastes=0,activations=0;
 a.toggle=[&](int id){++toggles;last=id;m.enabled[id]=!m.enabled[id];};a.save=[&]{++saves;};a.diagnostic=[&]{++copies;};a.clearKey=[&]{++clears;};a.pasteKey=[&]{++pastes;};a.activateKey=[&](const std::string&){++activations;};
 auto*ctx=ImGui::CreateContext();ctx->TestEngineHookItems=true;auto&io=ImGui::GetIO();io.IniFilename=nullptr;io.LogFilename=nullptr;io.DisplaySize={430,950};io.DeltaTime=1.f/60;
 unsigned char*p;int w,h;io.Fonts->GetTexDataAsRGBA32(&p,&w,&h);io.Fonts->SetTexID(1);style();
 auto frame=[&]{items.clear();rects.clear();ImGui::NewFrame();draw(m,a);ImGui::Render();assert(!items.contains("Spam nhảy")&&!items.contains("##interval")&&!items.contains("Tắt hết"));};
 auto top=[&]{m.scrollDelta=10000;frame();frame();};
 auto shown=[&](const char*l){if(!items.contains(l))return false;auto r=items.at(l);return r.Min.y>=m.contentMin.y&&r.Max.y<=m.contentMax.y;};
 auto bring=[&](const char*l){top();for(int n=0;n<40&&!shown(l);++n){m.scrollDelta=-35;frame();frame();}if(!shown(l)){printf("Cannot reach %s\n",l);fflush(stdout);}assert(shown(l));};
 auto click=[&](const char*l){if(!items.contains(l)){printf("Missing click: %s\n",l);fflush(stdout);}assert(items.contains(l));auto pos=items.at(l).GetCenter();io.AddMousePosEvent(pos.x,pos.y);io.AddMouseButtonEvent(0,false);frame();io.AddMouseButtonEvent(0,true);frame();io.AddMouseButtonEvent(0,false);frame();frame();};
 frame();frame();assert(!m.visible&&!items.contains("G")&&!items.contains("ESP")&&!acceptsPoint(m,{30,30}));
 m.visible=true;frame();frame();bring("Kích hoạt Key");click("Kích hoạt Key");assert(activations==1);bring("Dán từ bộ nhớ");click("Dán từ bộ nhớ");assert(pastes==1);
 bring("ESP");click("ESP");assert(toggles==0);
 m.license.valid=true;m.connected=m.controlsAllowed=true;m.available.fill(true);m.license.statusText="Key hợp lệ";top();
 for(auto pair:{std::pair{"ESP",vt::Esp},std::pair{"Line",vt::Line},std::pair{"Tự sẵn sàng",vt::AutoReady},std::pair{"Tự động búa",vt::AutoHammer}}){bring(pair.first);click(pair.first);assert(last==pair.second);}
 assert(toggles==4);m.suppressActions=true;bring("ESP");click("ESP");assert(toggles==4);m.suppressActions=false;
 m.enabled[vt::SpamJump]=true;m.available[vt::SpamJump]=true;m.jumpPressed=true;frame();assert(!m.enabled[vt::SpamJump]&&!m.available[vt::SpamJump]&&!m.jumpPressed);
 bring("0 ms##HammerZero");m.hammerDelayMs=250;click("0 ms##HammerZero");assert(m.hammerDelayMs==0);
 bring("Đổi Key bản quyền");click("Đổi Key bản quyền");assert(clears==1);
 bring("Ẩn bản chia sẻ");click("Ẩn bản chia sẻ");assert(!m.antiCapture);click("Ẩn bản chia sẻ");assert(m.antiCapture);
 assert(!items.contains("Sao chép chẩn đoán")&&copies==0);
 int before=saves;click("Lưu");assert(saves==before+1);click("Chi tiết");assert(m.showDetails);click("Chi tiết");assert(!m.showDetails);
 // A drag that returns to its origin must not save or toggle anything.
 auto drag=[&](const char*l){auto p=items.at(l).GetCenter();io.AddMousePosEvent(p.x,p.y);frame();io.AddMouseButtonEvent(0,true);frame();io.AddMousePosEvent(p.x+30,p.y+25);frame();io.AddMousePosEvent(p.x,p.y);frame();io.AddMouseButtonEvent(0,false);frame();frame();};
 before=saves;drag("Lưu");assert(saves==before);bring("ESP");int count=toggles;drag("ESP");assert(toggles==count);
 auto enabledBeforeCollapse=m.enabled;count=toggles;
 click("G");frame();frame();assert(!m.visible&&items.contains("G##CollapsedMenu")&&!items.contains("G")&&!items.contains("ESP"));
 assert(m.enabled==enabledBeforeCollapse&&toggles==count);
 auto collapsedCenter=items.at("G##CollapsedMenu").GetCenter();assert(acceptsPoint(m,collapsedCenter));assert(!acceptsPoint(m,{200,200}));
 // Dragging the collapsed control must not open the menu or toggle a feature.
 drag("G##CollapsedMenu");assert(!m.visible&&m.enabled==enabledBeforeCollapse&&toggles==count);
 click("G##CollapsedMenu");frame();frame();assert(m.visible&&items.contains("G")&&m.enabled==enabledBeforeCollapse);
 for(int n=0;n<3;++n){click("G");frame();frame();click("G##CollapsedMenu");frame();frame();assert(m.visible&&m.enabled==enabledBeforeCollapse);}
 // Keep the launcher on screen after rotation, safe-area changes, or stale saved positions.
 click("G");m.floatingButtonPos={9999,9999};io.DisplaySize={896,414};m.insetMin={44,0};m.insetMax={44,21};frame();frame();
 assert(m.windowMin.x>=44&&m.windowMax.x<=852&&m.windowMin.y>=0&&m.windowMax.y<=393);
 click("G##CollapsedMenu");m.insetMin=m.insetMax={};
 for(ImVec2 size:{ImVec2(320,568),ImVec2(375,724),ImVec2(808,375),ImVec2(896,414),ImVec2(1024,768)}){
  io.DisplaySize=size;for(float scale:{.85f,1.f,1.25f}){m.scale=scale;top();assert(items.contains("Lưu")&&items.contains("G"));assert(items["Lưu"].Max.y<=size.y&&m.windowMax.x<=size.x&&m.windowMax.y<=size.y);bring("Tự động búa");count=toggles;click("Tự động búa");assert(toggles==count+1);}
 }
 io.DisplaySize={896,414};m.insetMin={44,0};m.insetMax={44,21};top();assert(m.windowMin.x>=44&&m.windowMax.x<=852&&m.windowMax.y<=393);
 m.hammerDelayMs=std::numeric_limits<double>::quiet_NaN();sanitize(m);assert(m.hammerDelayMs==0);
#if VT_MENU_HAS_SPEED
 io.DisplaySize={1024,1320};m.insetMin=m.insetMax={};m.scale=1;m.menuWindowPos={10,50};m.speedButtonPos={850,100};top();
 bring("+##LobbySpeed");click("+##LobbySpeed");assert(m.lobbySpeedTenths==11&&m.gameSpeedTenths==10);
 bring("+##GameSpeed");click("+##GameSpeed");assert(m.gameSpeedTenths==11);
 for(int i=0;i<30;++i)click("+##GameSpeed");assert(m.gameSpeedTenths==20);
 for(int i=0;i<30;++i)click("-##GameSpeed");assert(m.gameSpeedTenths==10);
 assert(acceptsPoint(m,{860,110}));click("Speed OFF 1.1x##SpeedFloatingToggle");assert(last==vt::Speed);
 m.visible=false;frame();assert(m.speedButtonMax.x==0&&!acceptsPoint(m,{860,110}));
#endif
 ImGui::DestroyContext();
}
