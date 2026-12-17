/* THE LAST SHOGUN - N64 first playable vertical slice
 * Side-on 2.5D action-RPG blockout using libdragon's 2D graphics API.
 * All gameplay is native C and runs on hardware/emulator once built as a ROM.
 */
#include <libdragon.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "game_state.h"

#define SW 320
#define SH 240
#define WORLD_W 1120
#define FLOOR_Y 190
#define MAX_ENEMIES 4
#define C(r,g,b) graphics_make_color((r),(g),(b),255)

typedef enum { MODE_PLAY, MODE_DIALOGUE, MODE_CHOICE, MODE_PAUSE, MODE_DEAD, MODE_END } Mode;
typedef struct { int x,y,vy; int facing; bool grounded; int invuln, attack_frames, attack_cd, block_flash; } Player;
typedef struct { int x,y,hp,max_hp,dir,think,attack_cd,hit_flash; bool alive,boss; } Enemy;
typedef struct { int x,y; const char *name; } Landmark;
static Player p;
static Enemy enemies[MAX_ENEMIES];
static GameState gs;
static Mode mode;
static int camera_x, frame_no, selected_choice, dialogue_page, end_timer;
static bool talked_to_villager, boss_defeated;
static const Landmark marks[] = {{70,0,"BATTLEFIELD"},{390,0,"BAMBOO PASS"},{760,0,"ASHEN VILLAGE"},{980,0,"THE WARDEN"}};

static void box(surface_t *s,int x,int y,int w,int h,uint32_t c){ if(w>0&&h>0) graphics_draw_box(s,x,y,w,h,c); }
static int clampi(int v,int lo,int hi){return v<lo?lo:(v>hi?hi:v);}
static int abs_i(int v){return v<0?-v:v;}
static void reset_game(void){
    p=(Player){52,FLOOR_Y-28,0,1,true,0,0,0,0};
    enemies[0]=(Enemy){245,FLOOR_Y-27,35,35,-1,0,25,0,true,false};
    enemies[1]=(Enemy){505,FLOOR_Y-27,42,42,-1,0,35,0,true,false};
    enemies[2]=(Enemy){850,FLOOR_Y-30,55,55,-1,0,42,0,true,false};
    enemies[3]=(Enemy){1030,FLOOR_Y-42,110,110,-1,0,50,0,true,true};
    game_state_init(&gs); gs.village_quest=QUEST_ACTIVE;
    camera_x=0; mode=MODE_PLAY; selected_choice=0; dialogue_page=0;
    talked_to_villager=false; boss_defeated=false; frame_no=0; end_timer=0;
}
static void damage_player(int amount){ if(p.invuln==0){ bool dead=game_state_damage(&gs,amount); p.invuln=48; if(dead) mode=MODE_DEAD; } }
static void hurt_enemy(Enemy *e,int amount){ if(!e->alive||e->hit_flash) return; e->hp-=amount; e->hit_flash=9; if(e->hp<=0){e->hp=0;e->alive=false;game_state_gain_xp(&gs,e->boss?250:75);gs.honor+=e->boss?2:1;if(e->boss)boss_defeated=true;} }
static void update_play(joypad_buttons_t b,joypad_buttons_t pr){
    if(pr.start){mode=MODE_PAUSE;return;}
    if(b.d_left){p.x-=2;p.facing=-1;} if(b.d_right){p.x+=2;p.facing=1;}
    p.x=clampi(p.x,8,WORLD_W-22);
    if(pr.a&&p.grounded){p.vy=-9;p.grounded=false;}
    if(!p.grounded){p.y+=p.vy;p.vy+=1;if(p.y>=FLOOR_Y-28){p.y=FLOOR_Y-28;p.vy=0;p.grounded=true;}}
    if(p.invuln>0) --p.invuln;
    if(p.attack_cd>0) --p.attack_cd;
    if(p.attack_frames>0) --p.attack_frames;
    if(pr.b&&p.attack_cd==0&&gs.stamina>=12){p.attack_frames=8;p.attack_cd=22;gs.stamina-=12;
        for(int i=0;i<MAX_ENEMIES;i++){Enemy *e=&enemies[i];int d=e->x-p.x;if(e->alive&&abs_i(d)<46&&((d>=0&&p.facing>0)||(d<0&&p.facing<0)))hurt_enemy(e,e->boss?18:35);}
    }
    if(b.z&&gs.stamina>0){
        gs.stamina--; p.block_flash=2;
    } else {
        if(gs.stamina<gs.max_stamina) gs.stamina++;
        if(p.block_flash>0) --p.block_flash;
    }
    for(int i=0;i<MAX_ENEMIES;i++){
        Enemy *e=&enemies[i];if(!e->alive)continue;if(e->hit_flash>0)--e->hit_flash;if(e->attack_cd>0)--e->attack_cd;
        int d=p.x-e->x; if(abs_i(d)<175){e->dir=d<0?-1:1;if(abs_i(d)>32)e->x+=e->dir*(e->boss?1:1);else if(e->attack_cd==0){e->attack_cd=e->boss?54:42;if(!(b.z&&gs.stamina>0))damage_player(e->boss?17:9);else gs.stamina=clampi(gs.stamina-8,0,gs.max_stamina);}}
    }
    /* The survivor at the village can be questioned once. */
    if(pr.a&&p.x>700&&p.x<810&&!talked_to_villager){mode=MODE_DIALOGUE;dialogue_page=0;}
    if(boss_defeated&&p.x>1060){mode=MODE_END;}
    camera_x=clampi(p.x-SW/2,0,WORLD_W-SW);
}
static void draw_background(surface_t *s){
    graphics_fill_screen(s,C(15,22,39));
    /* layered silhouettes create depth and parallax */
    box(s,0,70,SW,80,C(26,43,62));
    for(int i=0;i<8;i++){int x=(i*83-camera_x/4%664+664)%664-30;box(s,x,93,55,75,C(32,57,65));box(s,x+10,78,35,18,C(42,68,73));}
    box(s,0,145,SW,45,C(27,47,42));
    for(int i=0;i<14;i++){int x=(i*61-camera_x/2%854+854)%854-20;box(s,x,118+(i%3)*8,4,70,C(37,76,55));box(s,x-8,130+(i%3)*8,20,5,C(37,76,55));}
    box(s,0,FLOOR_Y,SW,SH-FLOOR_Y,C(62,58,48));
    for(int i=0;i<18;i++){int x=(i*29-camera_x%29);box(s,x,FLOOR_Y+8+(i%3)*5,12,2,C(84,76,57));}
    /* ruined torii and village silhouettes */
    int tx=70-camera_x; if(tx>-50&&tx<SW){box(s,tx,113,8,77,C(120,55,43));box(s,tx-18,111,44,7,C(154,67,48));box(s,tx-12,103,32,6,C(154,67,48));}
    int vx=780-camera_x;if(vx>-90&&vx<SW){box(s,vx,144,52,46,C(78,62,54));box(s,vx-8,136,68,8,C(143,69,48));box(s,vx+13,158,12,32,C(31,30,32));}
    int moonx=260;box(s,moonx,34,15,15,C(204,194,159));
}
static void draw_actor(surface_t *s,int x,int y,int facing,bool enemy,bool boss,bool flash){
    uint32_t body=flash?C(250,230,180):(enemy?C(151,65,56):C(205,211,210));
    int h=boss?40:28,w=boss?20:14;
    box(s,x,y,w,h,body);box(s,x+2,y-7,w-4,8,enemy?C(52,38,34):C(37,37,44));
    box(s,x+(facing>0?w-1:-5),y+9,7,3,C(220,218,194));
    if(!enemy){box(s,x-3,y+14, w+6,4,C(119,42,38));}
    else{box(s,x+(facing>0?w:-8),y+12,12,3,C(190,185,166));}
}
static void draw_hud(surface_t *s){
    char t[96];box(s,5,5,190,37,C(8,12,20));graphics_draw_text(s,10,8,"THE LAST SHOGUN");
    snprintf(t,sizeof(t),"HP %d/%d  LV %d  XP %d",gs.health,gs.max_health,gs.level,gs.experience);graphics_draw_text(s,10,21,t);
    box(s,205,7,108,7,C(48,35,35));box(s,205,7,108*gs.stamina/gs.max_stamina,7,C(180,147,76));
    snprintf(t,sizeof(t),"HONOR %d  REP %d",gs.honor,gs.village_reputation);graphics_draw_text(s,205,20,t);
    int zone=p.x<350?0:(p.x<700?1:(p.x<960?2:3));graphics_draw_text(s,8,45,marks[zone].name);
    /* progress indicator */ box(s,8,57,304,3,C(42,48,54));box(s,8,57,304*p.x/WORLD_W,3,C(176,135,74));
}
static void draw_overlay(surface_t *s,const char *title,const char *a,const char *b,const char *c){
    box(s,24,68,272,110,C(9,13,21));box(s,24,68,272,2,C(177,132,68));graphics_draw_text(s,38,80,title);graphics_draw_text(s,38,103,a);graphics_draw_text(s,38,120,b);graphics_draw_text(s,38,137,c);
}
static void render(surface_t *s){
    draw_background(s);
    for(int i=0;i<MAX_ENEMIES;i++){Enemy *e=&enemies[i];if(e->alive){int x=e->x-camera_x;draw_actor(s,x,e->y,e->dir,true,e->boss,e->hit_flash>0);if(e->boss&&x>-40&&x<SW){box(s,x-5,e->y-15,32,4,C(55,35,35));box(s,x-5,e->y-15,32*e->hp/e->max_hp,4,C(185,65,54));}}}
    /* Village survivor / quest giver */
    if(!talked_to_villager){int nx=735-camera_x;if(nx>-24&&nx<SW){box(s,nx, FLOOR_Y-24,13,24,C(169,143,111));box(s,nx+2,FLOOR_Y-31,9,8,C(190,160,126));box(s,nx-3,FLOOR_Y-25,19,5,C(75,88,78));if(abs_i(p.x-735)<90)graphics_draw_text(s,nx-18,FLOOR_Y-47,"A: TALK");}}
    if(p.invuln==0||frame_no%6<3)draw_actor(s,p.x-camera_x,p.y,p.facing,false,false,false);
    if(p.attack_frames>0){int ax=p.x-camera_x+(p.facing>0?13:-30);box(s,ax,p.y+8,18,3,C(221,218,192));}
    draw_hud(s);
    graphics_draw_text(s,8,211,"D-PAD MOVE  A JUMP/TALK  B SLASH  Z GUARD  START PAUSE");
    if(mode==MODE_DIALOGUE)draw_overlay(s,"A SURVIVOR'S PLEA","The warlord's men took our stores.","A wounded captive knows the pass.","A: hear the request   B: walk away");
    if(mode==MODE_CHOICE){draw_overlay(s,"THE CAPTIVE'S FATE",selected_choice==0?"> SPARE":"  SPARE",selected_choice==1?"> EXECUTE":"  EXECUTE",selected_choice==2?"> EXILE":"  EXILE");graphics_draw_text(s,38,158,"LEFT/RIGHT SELECT   A CONFIRM");}
    if(mode==MODE_PAUSE)draw_overlay(s,"PAUSED","START: resume","Z: restart the chapter","Your choices shape the ending.");
    if(mode==MODE_DEAD)draw_overlay(s,"YOU HAVE FALLEN","The road remembers the fallen.","A: rise again from the battlefield","START: restart chapter");
    if(mode==MODE_END)draw_overlay(s,game_state_epilogue(&gs),"The Warden falls. The pass is silent.","Your choices have become your legacy.","START: play again");
}
int main(void){
    display_init(RESOLUTION_320x240,DEPTH_16_BPP,2,GAMMA_NONE,FILTERS_RESAMPLE);
    joypad_init();reset_game();
    while(1){joypad_poll();joypad_buttons_t b=joypad_get_buttons(JOYPAD_PORT_1);joypad_buttons_t pr=joypad_get_buttons_pressed(JOYPAD_PORT_1);frame_no++;
        switch(mode){
        case MODE_PLAY:update_play(b,pr);break;
        case MODE_DIALOGUE:if(pr.b){mode=MODE_PLAY;}else if(pr.a){mode=MODE_CHOICE;selected_choice=0;}break;
        case MODE_CHOICE:if(pr.d_left)selected_choice=(selected_choice+2)%3;if(pr.d_right)selected_choice=(selected_choice+1)%3;if(pr.a){game_state_resolve_captive(&gs,(CaptiveChoice)(selected_choice+1));talked_to_villager=true;mode=MODE_PLAY;}if(pr.b){mode=MODE_PLAY;}break;
        case MODE_PAUSE:if(pr.start)mode=MODE_PLAY;else if(pr.z)reset_game();break;
        case MODE_DEAD:if(pr.a||pr.start)reset_game();break;
        case MODE_END:if(pr.start)reset_game();break;
        }
        surface_t *disp=display_get();render(disp);display_show(disp);
    }
    return 0;
}
