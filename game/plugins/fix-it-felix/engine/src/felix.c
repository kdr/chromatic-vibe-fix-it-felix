#pragma bank 255
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include <string.h>
#include "interrupts.h"
#include "felix.h"
#include "felix_assets.h"
#include "felix_audio.h"
#include "felix_voice.h"
#include "felix_scores.h"

#define TITLE 0
#define PLAY 1
#define CLEAR 2
#define GAMEOVER 3
#define PAUSE 4
#define SPLASH 5
#define CARD 6
#define SMASH 7
#define CLIMB 8
#define TOPPLE 9
#define CELEBRATE 10
#define DEFEAT 11
#define RALPH_WINS 12
#define READY 13
#define TAUNT 14
#define INITIALS 15
#define SCORES 16
#define CROWD_THROW 17
#define BRICKS 3
#define MAX_FLOORS 10
#define WINDOWS (MAX_FLOORS * 3)
#define VIEW_HEIGHT 128
/* Self-contained native arcade scene; no shared engine source is replaced. */
static uint8_t ff_state,ff_resume,ff_frame,ff_old,ff_keys,ff_pressed;
static uint8_t ff_wave,ff_lives,ff_windows[WINDOWS],ff_left,ff_muted,ff_sound;
static uint8_t ff_damage[WINDOWS],ff_floors,ff_shake;
static uint16_t ff_camera,ff_world_height,ff_camera_max,ff_y,ff_targety;
static uint8_t ff_col,ff_row,ff_x,ff_targetx,ff_move,ff_hammer,ff_invuln;
static uint8_t ff_has_hammer,ff_loose_row,ff_loose_col,ff_flight,ff_hint;
static int16_t ff_loose_x,ff_loose_y,ff_launch_x,ff_launch_y;
static uint8_t ff_bx[BRICKS],ff_active[BRICKS],ff_spawn,ff_warning,ff_warncol;
static uint16_t ff_by[BRICKS],ff_sparky;
static uint8_t ff_breaker[BRICKS],ff_break_row[BRICKS],ff_throw_count,ff_throw_row;
static uint8_t ff_flame[BRICKS],ff_brick_hits[BRICKS],ff_hit_lock[BRICKS],ff_bump[BRICKS],ff_return[BRICKS];
static uint8_t ff_fire_wait,ff_ralph_stun;
static uint8_t ff_ralphx,ff_ralphtarget,ff_rage,ff_spark,ff_sparkx,ff_timer,ff_banner;
static uint16_t ff_score,ff_best,ff_rng=0x92d3,ff_clears;
static uint16_t ff_tick;
static uint16_t ff_sky_frame;
static uint16_t ff_heart_timer;
static uint8_t ff_heart_row,ff_heart_col;
static uint8_t ff_seconds,ff_clock;
static uint8_t ff_taunted,ff_taunt_home,ff_taunt_x;
static uint8_t ff_entry_rank,ff_letter;
static char ff_initials[4];
static int16_t ff_fally;
static const char ff_chars[]=" ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?+-:/<>.@~^#&";
static const uint8_t ff_columns[3]={40,80,120};

static uint8_t ff_rand(void){ff_rng^=ff_rng<<7;ff_rng^=ff_rng>>9;ff_rng^=ff_rng<<8;return (uint8_t)ff_rng;}
static uint8_t ff_abs(int16_t x){return (uint8_t)(x<0?-x:x);}
static uint8_t ff_ingame(void){return ff_state==PLAY || ff_state==CLEAR || ff_state==PAUSE || (ff_state>=SMASH && ff_state<=TAUNT) || ff_state==CROWD_THROW;}
static void ff_tone(uint16_t f,uint8_t duration,uint8_t vol){
 if(ff_muted)return;
 NR52_REG=0x80;NR50_REG=0x55;NR51_REG=0xBB;NR10_REG=0;NR11_REG=0x80;NR12_REG=(vol<<4)|1;
 NR13_REG=(uint8_t)f;NR14_REG=0x80|(f>>8);ff_sound=duration;
}
static void ff_text(uint8_t x,uint8_t y,const char*s,uint8_t p){
 uint8_t t[20],a[20],n=0,j,hud;
 hud=(ff_ingame() && (y<2 || y==17));
 if(hud && p==0)p=4;
 if(hud && y==17)y=1;
 while(*s && n<20-x){for(j=0;ff_chars[j] && ff_chars[j]!=*s;j++);t[n]=ff_chars[j]?j:0;a[n]=p|(hud?0x80:0);n++;s++;}
 if(n){
  VBK_REG=1;if(hud)set_win_tiles(x,y,n,1,a);else set_bkg_tiles(x,y,n,1,a);
  VBK_REG=0;if(hud)set_win_tiles(x,y,n,1,t);else set_bkg_tiles(x,y,n,1,t);
 }
}
static void ff_number(uint8_t x,uint8_t y,uint16_t v,uint8_t digits,uint8_t p){
 char s[6];uint8_t i;s[digits]=0;for(i=digits;i;i--){s[i-1]='0'+v%10;v/=10;}ff_text(x,y,s,p);
}
static void ff_hide(void){uint8_t i;for(i=0;i<40;i++)move_sprite(i,0,0);}
static void ff_screen(uint8_t n){
 uint8_t blank[40];
 DISPLAY_OFF;ff_hide();if(n==4)ff_load_brand();else ff_load_screen(n);SCX_REG=SCY_REG=0;HIDE_WIN;
 if(n==1){
  memset(blank,0,sizeof(blank));VBK_REG=0;set_win_tiles(0,0,20,2,blank);
  memset(blank,0x80,sizeof(blank));VBK_REG=1;set_win_tiles(0,0,20,2,blank);VBK_REG=0;
  WX_REG=7;WY_REG=VIEW_HEIGHT;SHOW_WIN;
 }
 if(n==3)ff_black_card();
 if(n==4)ff_splash_fade(0);
 if(n==0)ff_title_style();
 DISPLAY_ON;
}
/* Native 8x16 hardware sprites assembled into 24x32 / 32x32 characters. */
static void ff_meta(uint8_t slot,uint8_t tile,uint8_t width,uint8_t x,int16_t y,uint8_t pal){
 uint8_t row,col;int16_t sy;
 for(row=0;row<2;row++)for(col=0;col<width;col++){
  sy=y+row*16;
  set_sprite_tile(slot,tile);set_sprite_prop(slot,pal);
  if(sy<=-16 || sy>=VIEW_HEIGHT)move_sprite(slot,0,0);
  else move_sprite(slot,x+col*8+8,sy+16);
  slot++;tile+=2;
 }
}
/* Compact residents use one hardware sprite per row, with distinct outfits. */
static void ff_person(uint8_t slot,uint8_t x,int16_t y,uint8_t woman,uint8_t cheer){
 uint8_t row,tile=woman?6+cheer*4:92+cheer*8;int16_t sy;
 for(row=0;row<2;row++){
  sy=y+row*16;set_sprite_tile(slot+row,tile+row*(woman?2:4));set_sprite_prop(slot+row,woman?(6|S_BANK):5);
  if(sy<=-16 || sy>=VIEW_HEIGHT)move_sprite(slot+row,0,0);else move_sprite(slot+row,x+8,sy+16);
 }
}
static void ff_residents(void){
 uint8_t pose=ff_people_pose();
 if(pose<2){ff_person(26,20,8-(int16_t)ff_camera,0,pose);ff_person(28,132,8-(int16_t)ff_camera,1,pose);}
}
static void ff_navigation(void){
 ff_text(0,1,"                    ",0);
}
static void ff_meter(uint8_t x,uint8_t y){
 char hearts[3];uint8_t i;
 for(i=0;i<2;i++)hearts[i]=i<ff_lives?'@':'~';hearts[2]=0;
 ff_text(x,y,hearts,3);
}
static void ff_hud(void){
 ff_text(0,0,"                    ",0);ff_number(0,0,ff_score,5,4);
 ff_text(7,0,"^",ff_has_hammer?4:3);ff_meter(9,0);
 ff_text(12,0,"&",ff_seconds<=10?3:0);ff_number(13,0,ff_seconds,3,ff_seconds<=10?3:4);
 ff_text(16,0,"#",0);ff_number(17,0,ff_left,2,4);
 ff_navigation();
}
static void ff_footer(const char*s){ff_text(0,17,"                    ",0);ff_text(0,17,s,0);}
static void ff_draw_hammer(uint8_t x,int16_t y,uint8_t phase){
 uint8_t tile=68,prop=2;int16_t sy=y+15;uint8_t sx=x+9;
 if(phase>9){sy=y+2;sx=x+7;}
 else if(phase>4){tile=126;sy=y+13;sx=x+10;}
 else if(phase){prop|=S_FLIPY;sy=y+19;}
 set_sprite_tile(14,tile);set_sprite_prop(14,prop);
 if(sy<=-16 || sy>=VIEW_HEIGHT)move_sprite(14,0,0);else move_sprite(14,sx+8,sy+16);
}
static void ff_cry(uint8_t x,int16_t y){
 uint8_t i,t;int16_t sy;
 ff_meta(0,112,3,x,y+((ff_tick>>3)&1),0);
 for(i=0;i<2;i++){
  t=(ff_tick+i*12)%24;sy=y+11+t;
  set_sprite_tile(6+i,124);set_sprite_prop(6+i,4);
  if(sy>=0 && sy<118)move_sprite(6+i,x+(i?23:10),sy+16);else move_sprite(6+i,0,0);
 }
}
static void ff_draw(void){
 uint8_t i,warning;int16_t sy;
 if(ff_state==INITIALS || ff_state==SCORES){ff_hide();return;}
 if(ff_state==CROWD_THROW){
  uint8_t approach=ff_tick<36?ff_tick:36;
  ff_hide();ff_scroll_map(0);SCX_REG=SCY_REG=0;
  ff_meta(0,0,3,68,ff_y,0);
  ff_meta(6,ff_tick>=60?76:36,4,ff_ralphx-16,ff_fally,1);
  ff_person(23,24+approach,8,0,ff_tick>=36);
  ff_person(27,128-approach,8,1,ff_tick>=36);return;
 }
 if(ff_state==GAMEOVER){ff_hide();ff_cry(68,64);return;}
 if(ff_state==DEFEAT){ff_hide();SCX_REG=0;ff_cry(ff_x-12,(int16_t)ff_y-ff_camera);return;}
 if(ff_state==SPLASH){
  ff_hide();return;
 }
 if(ff_state==RALPH_WINS){
  ff_hide();ff_scroll_map(ff_camera);SCY_REG=(uint8_t)ff_camera;SCX_REG=ff_shake?((ff_frame&1)?2:0):0;
  ff_meta(8,(ff_tick>=72 && (ff_tick%48)<32)?52:36,4,ff_ralphx-16,12-(int16_t)ff_camera-((ff_tick>=72 && (ff_tick&16))?3:0),1);
  ff_cry(ff_x-12,(int16_t)ff_y-ff_camera);ff_residents();return;
 }
 if(ff_state==TAUNT){
  ff_hide();SCX_REG=0;ff_meta(0,0,3,ff_x-12,(int16_t)ff_y-ff_camera,0);
  ff_meta(6,(ff_tick>=30 && ff_tick<80 && (ff_tick&8))?52:36,4,ff_ralphx-16,ff_fally-(int16_t)ff_camera,1);
  if(ff_has_hammer)ff_draw_hammer(ff_x,(int16_t)ff_y-ff_camera,0);ff_residents();return;
 }
 if(ff_state==TITLE){
  ff_hide();i=ff_tick&127;if(i>63)i=127-i;i=24+i/2;
  ff_meta(0,(ff_tick&32)?12:(ff_tick&8)?24:0,3,i,78-((ff_tick>>4)&1),0);
  ff_meta(6,(ff_tick&64)?52:36,4,104,78-((ff_tick>>5)&1),1);
  ff_draw_hammer(i+12,78,(ff_tick&32)?14-ff_tick%14:0);return;
 }
 if(ff_state==CARD){ff_hide();ff_meta(6,(ff_tick&32)?52:36,4,64,59+((ff_tick>>4)&1),1);return;}
 /* All movement and collisions use world coordinates. Only drawing scrolls. */
 if(ff_state!=SMASH){ff_camera=ff_y>53?ff_y-53:0;if(ff_camera>ff_camera_max)ff_camera=ff_camera_max;}
 ff_scroll_map(ff_camera);SCY_REG=(uint8_t)ff_camera;
 SCX_REG=ff_shake?((ff_frame&1)?2:0):0;
 if(ff_state==CELEBRATE){for(i=6;i<14;i++)move_sprite(i,0,0);}
 else if(ff_state==TOPPLE)ff_meta(6,(ff_tick&8)?76:36,4,ff_ralphx-16,ff_fally,1);
 else ff_meta(6,ff_rage?52:36,4,ff_ralphx-16,12-(int16_t)ff_camera+(ff_shake?2:0),1);
 if((ff_state==PLAY && ff_invuln && (ff_frame&4)) || (ff_state==SMASH && ff_tick<132)){for(i=0;i<6;i++)move_sprite(i,0,0);move_sprite(14,0,0);}
 else{
  ff_meta(0,(ff_hammer && ff_has_hammer)?12:ff_move && (ff_frame&4)?24:0,3,ff_x-12,(int16_t)ff_y-ff_camera,0);
  if(ff_has_hammer)ff_draw_hammer(ff_x,(int16_t)ff_y-ff_camera,ff_hammer);else move_sprite(14,0,0);
 }
 warning=255;
 for(i=0;i<BRICKS;i++){
  set_sprite_tile(15+i,ff_flame[i]?14+((ff_frame>>2)&1)*2:ff_breaker[i]?108:70);
  set_sprite_prop(15+i,ff_flame[i]?(7|S_BANK):ff_breaker[i]?4:ff_bump[i] && (ff_frame&2)?4:3);
  sy=(int16_t)ff_by[i]-ff_camera;
  if(ff_active[i] && sy>=-8 && sy<120)move_sprite(15+i,ff_bx[i]+4,sy+16);else move_sprite(15+i,0,0);
  if(ff_active[i] && !ff_return[i] && sy<-8)warning=ff_bx[i];
 }
 if(ff_spark){
  sy=(int16_t)ff_sparky-ff_camera;
  set_sprite_tile(18,72);set_sprite_prop(18,2);
  if(sy>=-8 && sy<115)move_sprite(18,ff_sparkx+2,sy+13);else move_sprite(18,0,0);
  set_sprite_tile(19,72);set_sprite_prop(19,4);
  if(sy>=-20 && sy<100)move_sprite(19,ff_sparkx+14,sy+28);else move_sprite(19,0,0);
 }else {move_sprite(18,0,0);move_sprite(19,0,0);}
 /* Keep offscreen throws readable from the lower floors. */
 if(ff_warning && ff_camera>16)warning=ff_columns[ff_warncol];
 set_sprite_tile(20,74);set_sprite_prop(20,3);
 if(warning!=255 && (ff_frame&8))move_sprite(20,warning+4,18);else move_sprite(20,0,0);
 for(i=21;i<40;i++)move_sprite(i,0,0);
 if(ff_camera<20 && !ff_ralph_stun && ff_state!=CELEBRATE && ff_state!=CLIMB && ff_state!=TOPPLE){
  int16_t cx=(ff_sky_frame/3)%184-16,cy=2-(int16_t)ff_camera;
  for(i=0;i<2;i++){set_sprite_tile(23+i,i*2);set_sprite_prop(23+i,4|S_BANK);move_sprite(23+i,cx+i*8+8,cy+16);}
 }
 ff_residents();
 if(ff_ralph_stun && ff_camera<16){
  for(i=0;i<2;i++){set_sprite_tile(34+i,18+i*2);set_sprite_prop(34+i,4|S_BANK);move_sprite(34+i,ff_ralphx+i*8,16-(int16_t)ff_camera);}
 }
 if(ff_heart_timer && (ff_state==PLAY || ff_state==SMASH || ff_state==READY) && (ff_heart_timer>180 || (ff_frame&8))){
  sy=53+ff_heart_row*32-(int16_t)ff_camera;
  set_sprite_tile(25,4);set_sprite_prop(25,1|S_BANK);
  if(sy>-16 && sy<VIEW_HEIGHT)move_sprite(25,ff_columns[ff_heart_col]+4,sy+16-((ff_frame>>4)&1));
 }
 if(!ff_has_hammer && ff_state!=CLEAR && ff_state<CLIMB){
  sy=ff_loose_y-ff_camera;
  set_sprite_tile(21,68);set_sprite_prop(21,2|((ff_flight && (ff_flight&4))?S_FLIPY:0));
  set_sprite_tile(22,110);set_sprite_prop(22,2);
  if(sy<0){sy=3;move_sprite(22,ff_loose_x+13,17);}
  else if(sy>109){sy=109;set_sprite_prop(22,2|S_FLIPY);move_sprite(22,ff_loose_x+13,125);}
  else if(!ff_flight){set_sprite_tile(22,72);move_sprite(22,ff_loose_x+13,sy+15+((ff_frame>>3)&1));}
  move_sprite(21,ff_loose_x+4,sy+16+(!ff_flight?((ff_frame>>4)&1):0));
 }
 if(ff_state==CELEBRATE){
  for(i=0;i<(ff_wave%3==0?4:8);i++){set_sprite_tile(21+i,72);set_sprite_prop(21+i,2+i%4);move_sprite(21+i,14+i*(ff_wave%3==0?38:19),16+((ff_tick+i*(ff_wave%3==0?26:13))%105));}
  if(ff_wave%3==0){
   uint8_t giver=ff_tick<60?40:ff_tick<100?40+(ff_tick-60)/4:ff_tick<170?50:ff_tick<210?50-(ff_tick-170)/4:40;
   /* The medal uses first OAM priority so the ribbon sits over Felix's shirt. */
   ff_meta(1,(ff_hammer && ff_has_hammer)?12:0,3,ff_x-12,ff_y,0);move_sprite(0,0,0);
   ff_person(30,giver+4,8,0,ff_tick>=140 && (ff_tick&16));
   ff_person(32,108,8-((ff_tick>>3)&1)*2,1,!(ff_tick&16));
   set_sprite_tile(0,112);set_sprite_prop(0,7);
   if(ff_tick>=50){
    uint8_t mx=ff_tick<100?giver+12:ff_tick<140?62+(ff_tick-100)*14/40:76;
    move_sprite(0,mx+8,ff_tick<140?41:ff_y+29);
   }
  }
 }
}
static void ff_title(void){ff_state=TITLE;ff_tick=0;ff_screen(0);}
static void ff_splash(void){
 ff_state=SPLASH;ff_tick=0;ff_screen(4);
}
static void ff_scoreboard(void){
 uint8_t i,blank[20];char name[4];uint16_t value;
 ff_state=SCORES;ff_tick=0;ff_screen(3);DISPLAY_OFF;memset(blank,0,20);
 for(i=0;i<32;i++){VBK_REG=1;set_bkg_tiles(0,i,20,1,blank);VBK_REG=0;set_bkg_tiles(0,i,20,1,blank);}
 ff_text(4,2,"HIGH SCORES",0);
 for(i=0;i<10;i++){
  ff_number(2,5+i*2,i+1,2,0);value=ff_scores_value(i);
  if(value){ff_scores_name(i,name);ff_text(6,5+i*2,name,0);ff_number(11,5+i*2,value,5,0);}
  else {ff_text(6,5+i*2,"---",0);ff_text(11,5+i*2,"-----",0);}
 }
 ff_text(7,27,"TOP 10",0);DISPLAY_ON;
}
static void ff_initials_draw(void){
 uint8_t i;char letter[2];letter[1]=0;
 for(i=0;i<3;i++){letter[0]=ff_initials[i];ff_text(7+i*2,9,letter,0);ff_text(7+i*2,10,i==ff_letter?"-":" ",0);}
}
static void ff_enter_initials(void){
 ff_state=INITIALS;ff_tick=0;ff_letter=0;memcpy(ff_initials,"AAA",4);
 ff_screen(3);ff_text(5,3,"HIGH SCORE",0);ff_number(7,5,ff_score,5,0);ff_initials_draw();ff_text(8,15,"A OK",0);
}
static void ff_name_input(void){
 if(ff_pressed&J_UP){if(++ff_initials[ff_letter]>'Z')ff_initials[ff_letter]='A';ff_initials_draw();}
 if(ff_pressed&J_DOWN){if(--ff_initials[ff_letter]<'A')ff_initials[ff_letter]='Z';ff_initials_draw();}
 if((ff_pressed&J_LEFT) && ff_letter){ff_letter--;ff_initials_draw();}
 if((ff_pressed&J_RIGHT) && ff_letter<2){ff_letter++;ff_initials_draw();}
 if(ff_pressed&J_START || ((ff_pressed&J_A) && ff_letter==2)){
  ff_scores_save(ff_entry_rank,ff_score,ff_initials);ff_entry_rank=255;ff_scoreboard();
 }else if(ff_pressed&J_A){ff_letter++;ff_initials_draw();}
}
static void ff_level_card(void){
 ff_state=CARD;ff_tick=0;ff_floors=5+(ff_wave-1)/3;if(ff_floors>MAX_FLOORS)ff_floors=MAX_FLOORS;
 ff_world_height=88+(uint16_t)ff_floors*32;ff_camera_max=ff_world_height-VIEW_HEIGHT;
 ff_screen(3);ff_text(4,3,"LEVEL",0);ff_number(10,3,(ff_wave-1)/3+1,1,0);ff_text(11,3,"-",0);ff_number(12,3,(ff_wave-1)%3+1,1,0);
 ff_meter(9,12);ff_text(2,14,"HOW MANY STORIES",0);ff_text(4,15,"CAN YOU SAVE?",0);
 ff_tone(1500,8,7);
}
static void ff_new_wave(void){
 uint8_t i,d,row;
 ff_state=SMASH;ff_screen(1);ff_ground_floor(ff_floors);ff_building_style((ff_wave-1)/3);ff_sky_style(ff_wave&1);ff_left=0;ff_col=1;ff_row=ff_floors-1;ff_x=ff_targetx=80;ff_y=ff_targety=45+(uint16_t)ff_row*32;
 ff_seconds=30+(ff_floors-5)*10;ff_clock=0;
 ff_heart_timer=ff_lives<2?720:0;ff_heart_row=ff_rand()&1;ff_heart_col=ff_rand()%3;
 ff_taunted=0;
 ff_move=ff_hammer=ff_warning=ff_rage=ff_spark=0;ff_invuln=60;ff_spawn=100;ff_ralphx=ff_ralphtarget=80;
 ff_flight=ff_hint=ff_throw_count=0;ff_loose_col=0;ff_loose_row=ff_floors-1;
 ff_has_hammer=0;
 if(ff_wave>1){
  ff_loose_col=ff_rand()%3;ff_loose_row=ff_rand()%ff_floors;
  if(ff_loose_col==1 && ff_loose_row==ff_floors-1)ff_loose_col=(ff_rand()&1)?0:2;
 }
 ff_fire_wait=2+ff_rand()%2;ff_ralph_stun=0;
 ff_loose_x=ff_columns[ff_loose_col];ff_loose_y=55+ff_loose_row*32;
 memset(ff_active,0,sizeof(ff_active));memset(ff_windows,0,sizeof(ff_windows));memset(ff_damage,0,sizeof(ff_damage));
 for(i=0;i<ff_floors*3;i++){
  d=(ff_rand()%4)==0?0:1+(ff_rand()%(ff_wave>1?2:1));
  ff_damage[i]=d;if(d)ff_left++;ff_window(i%3,i/3,0);
 }
 /* Every floor has a job, so a wave always involves climbing the building. */
 for(row=0;row<ff_floors;row++){
  i=row*3;if(!ff_damage[i] && !ff_damage[i+1] && !ff_damage[i+2]){
   i+=ff_rand()%3;ff_damage[i]=1;ff_left++;
  }
 }
 ff_camera=0;ff_tick=0;ff_shake=0;ff_hud();ff_roof_people(1);ff_banner=0;
}
static void ff_begin(void){ff_wave=1;ff_lives=2;ff_has_hammer=0;ff_score=0;ff_clears=0;ff_level_card();}
static void ff_gameover(void){
 ff_state=DEFEAT;ff_tick=0;ff_invuln=ff_hammer=ff_warning=0;
 memset(ff_active,0,sizeof(ff_active));ff_footer("");ff_tone(900,16,8);
}
static void ff_results(void){
 ff_state=GAMEOVER;ff_tick=0;
 ff_entry_rank=ff_scores_rank(ff_score);
 ff_screen(2);ff_number(7,16,ff_score,5,4);
}
static void ff_timeout(void){
 ff_state=RALPH_WINS;ff_tick=0;ff_shake=ff_hammer=ff_invuln=ff_warning=0;
 memset(ff_active,0,sizeof(ff_active));ff_roof_restore(0);ff_roof_restore(1);ff_roof_restore(2);
 ff_roof_people(0);ff_footer("TIME UP");ff_tone(600,20,8);
}
static void ff_countdown(void){
 if(++ff_clock<60)return;ff_clock=0;
 if(ff_seconds)ff_seconds--;
 ff_number(13,0,ff_seconds,3,ff_seconds<=10?3:4);ff_text(12,0,"&",ff_seconds<=10?3:0);
 if(!ff_seconds)ff_timeout();else if(ff_seconds<=10)ff_tone(1700,3,5);
}
static void ff_start_taunt(void){
 ff_state=TAUNT;ff_tick=0;ff_taunted=1;ff_taunt_home=ff_ralphx;
 ff_taunt_x=ff_x>100?ff_x-30:ff_x+30;ff_fally=12;
 ff_warning=ff_hammer=0;memset(ff_active,0,sizeof(ff_active));
 ff_roof_restore(0);ff_roof_restore(1);ff_roof_restore(2);ff_footer("");
}
static void ff_taunt(void){
 uint8_t t;ff_tick++;
 t=ff_tick<30?ff_tick:ff_tick<80?30:110-ff_tick;
 ff_ralphx=ff_taunt_home+((int16_t)ff_taunt_x-ff_taunt_home)*t/30;
 ff_fally=12+((int16_t)ff_y-16)*t/30-(int16_t)t*(30-t)/20;
 if(ff_tick==30)ff_footer("HA HA!");
 if(ff_tick==32 || ff_tick==44 || ff_tick==56)ff_tone((ff_tick&8)?900:1150,5,6);
 if(ff_tick>=110){ff_state=PLAY;ff_ralphx=ff_taunt_home;ff_invuln=45;ff_spawn=45;ff_navigation();}
}
static void ff_ralph_wins(void){
 uint8_t row,col;ff_tick++;if(ff_shake)ff_shake--;
 if(ff_camera)ff_camera=ff_camera>4?ff_camera-4:0;
 if(ff_ralphx<80)ff_ralphx++;else if(ff_ralphx>80)ff_ralphx--;
 if(ff_tick==72)ff_footer("RALPH WINS");
 if(ff_tick==96 || ff_tick==144 || ff_tick==192){
  ff_shake=10;ff_impact(0,ff_muted);ff_tone(420,10,7);
  col=(ff_tick-96)/48;
  for(row=0;row<ff_floors;row++)ff_window(col,row,2);
 }
 if(ff_tick>=240)ff_results();
}
static void ff_repair(void){
 uint8_t i=ff_row*3+ff_col;
 memset(ff_hit_lock,0,sizeof(ff_hit_lock));
 ff_hammer=14;ff_tone(1300,3,5);
 if(ff_windows[i]){
  ff_windows[i]--;ff_score+=25;ff_window(ff_col,ff_row,ff_windows[i]);
  ff_spark=12;ff_sparkx=ff_x-8;ff_sparky=ff_y+7;
  if(!ff_windows[i]){ff_left--;ff_score+=75;ff_tone(1850,7,8);}
  ff_hud();
  if(!ff_left){
   ff_state=CLEAR;ff_timer=35;ff_clears++;ff_score+=250;ff_invuln=ff_warning=ff_ralph_stun=0;ff_hud();
   ff_footer("+250");ff_tone(1900,20,9);memset(ff_active,0,sizeof(ff_active));
   ff_roof_restore(0);ff_roof_restore(1);ff_roof_restore(2);
  }
 }
}
static void ff_dropbrick(void){
 uint8_t i;
 for(i=0;i<BRICKS;i++)if(!ff_active[i]){
  ff_bx[i]=ff_columns[ff_warncol];ff_by[i]=35;ff_active[i]=1;
  ff_breaker[i]=(ff_throw_count%3)==2;ff_flame[i]=0;
  /* Occasional fire, spaced roughly 5–8 throws apart; white breakers stay white. */
  if(!ff_breaker[i]){if(ff_fire_wait)ff_fire_wait--;else{ff_flame[i]=1;ff_fire_wait=3+ff_rand()%2;}}
  ff_brick_hits[i]=ff_hit_lock[i]=ff_bump[i]=ff_return[i]=0;
  ff_break_row[i]=ff_throw_row;ff_throw_count++;break;
 }
 ff_rage=18;ff_tone(1000,3,5);
 ff_spawn=95-((ff_wave-1)%3)*22;
 if((ff_wave-1)/3<10)ff_spawn-=((ff_wave-1)/3)*4;else ff_spawn=35;
 if(ff_spawn<35)ff_spawn=35;
 ff_roof_restore(ff_warncol);
}
static void ff_lose_hammer(void){
 ff_has_hammer=0;ff_hammer=0;ff_flight=24;ff_hint=0;
 ff_launch_x=ff_loose_x=ff_x;ff_launch_y=ff_loose_y=ff_y+10;
 ff_loose_col=ff_x<60?0:ff_x<100?1:2;
 /* Anchor to the ledge below the actual pose, including hits mid-climb. */
 ff_loose_row=(ff_y-45+31)/32;
 if(ff_loose_row>=ff_floors)ff_loose_row=ff_floors-1;
 if(ff_loose_row<ff_floors-1 && (ff_rand()&1))ff_loose_row++;
 else if(!ff_loose_col)ff_loose_col=1;
 else if(ff_loose_col==2)ff_loose_col=1;
 else ff_loose_col=(ff_rand()&1)?0:2;
 ff_invuln=60;ff_impact(3,ff_muted);ff_tone(1000,12,7);ff_hud();
}
static void ff_update_hammer(void){
 uint8_t t;int16_t tx,ty;
 if(ff_has_hammer)return;
 if(ff_flight){
  ff_flight--;t=24-ff_flight;tx=ff_columns[ff_loose_col];ty=55+ff_loose_row*32;
  ff_loose_x=ff_launch_x+(tx-ff_launch_x)*t/24;
  ff_loose_y=ff_launch_y+(ty-ff_launch_y)*t/24;
 }else if(ff_col==ff_loose_col && ff_row==ff_loose_row && ff_abs((int16_t)ff_x-ff_loose_x)<8 && ff_abs((int16_t)ff_y+10-ff_loose_y)<7){
  ff_has_hammer=1;ff_hint=0;ff_hud();ff_tone(1850,10,8);
 }
}
static void ff_smash_window(uint8_t brick){
 uint8_t row=ff_break_row[brick],col=(ff_bx[brick]-40)/40,idx=row*3+col;
 if(ff_windows[idx]<2){
  if(!ff_windows[idx])ff_left++;
  ff_windows[idx]++;ff_window(col,row,ff_windows[idx]);ff_hud();
 }
 ff_spark=12;ff_sparkx=ff_bx[brick]-8;ff_sparky=52+row*32;
 ff_active[brick]=0;ff_impact(1,ff_muted);ff_tone(500,8,5);
}
static void ff_play(void){
 uint8_t i,speed,idx;
 if(ff_invuln)ff_invuln--;if(ff_hammer)ff_hammer--;if(ff_spark)ff_spark--;if(ff_rage)ff_rage--;
 if(ff_banner && !--ff_banner)ff_navigation();
 if(ff_move)ff_move--;
 if(ff_x!=ff_targetx){if(ff_abs((int16_t)ff_x-ff_targetx)<=6)ff_x=ff_targetx;else if(ff_x<ff_targetx)ff_x+=6;else ff_x-=6;}
 if(ff_y!=ff_targety){if(ff_abs((int16_t)ff_y-ff_targety)<=6)ff_y=ff_targety;else if(ff_y<ff_targety)ff_y+=6;else ff_y-=6;}
 if(!ff_move){
  idx=ff_col+ff_row*3;
  if((ff_keys&J_UP) && ff_row>0)ff_row--;
  else if((ff_keys&J_DOWN) && ff_row<ff_floors-1)ff_row++;
  else if((ff_keys&J_LEFT) && ff_col>0)ff_col--;
  else if((ff_keys&J_RIGHT) && ff_col<2)ff_col++;
  if(idx!=ff_col+ff_row*3){ff_move=12;ff_targetx=ff_columns[ff_col];ff_targety=45+ff_row*32;if(!ff_banner)ff_navigation();}
 }
 ff_update_hammer();
 if(ff_heart_timer){
  ff_heart_timer--;
  if(ff_col==ff_heart_col && ff_row==ff_heart_row && ff_abs((int16_t)ff_x-ff_columns[ff_heart_col])<8 && ff_abs((int16_t)ff_y-(45+ff_heart_row*32))<8){
   ff_heart_timer=0;if(ff_lives<2)ff_lives++;ff_invuln=60;ff_hud();ff_tone(1950,20,8);
  }
 }
 if((ff_pressed&J_A) && !ff_has_hammer){ff_tone(650,4,4);ff_hint=30;}
 if(ff_hint){ff_hint--;if((ff_hint&7)==0)ff_text(7,0,(ff_hint&8)?" ":"^",0);}
 if((ff_keys&J_A) && ff_has_hammer && !ff_hammer && ff_x==ff_targetx && ff_y==ff_targety){ff_repair();if(ff_state!=PLAY)return;}
 if(ff_ralph_stun){if(!--ff_ralph_stun)ff_footer("");}
 else {
 if(ff_ralphx<ff_ralphtarget)ff_ralphx++;else if(ff_ralphx>ff_ralphtarget)ff_ralphx--;
 if(ff_warning){ff_warning--;if(!ff_warning)ff_dropbrick();}
 else if(ff_spawn)ff_spawn--;
 else{
  ff_warncol=(ff_rand()&1)?ff_col:ff_rand()%3;ff_throw_row=ff_row;ff_ralphtarget=ff_columns[ff_warncol];ff_warning=40-((ff_wave-1)%3)*8;ff_rage=ff_warning;
  ff_roof_warning(ff_warncol);
 }
 }
 speed=(ff_wave%3==0 || ff_wave>=7)?2:1;
 for(i=0;i<BRICKS;i++)if(ff_active[i]){
  if(ff_return[i]){
   if(ff_by[i]<5){ff_active[i]=0;continue;}
   ff_by[i]-=4;
   if(ff_by[i]<=42 && ff_by[i]+12>=14 && ff_abs((int16_t)ff_bx[i]-ff_ralphx)<20){
    ff_active[i]=0;ff_ralph_stun=60;ff_rage=0;ff_warning=0;ff_roof_restore(ff_warncol);
    ff_footer("OW!");ff_impact(2,ff_muted);ff_tone(700,12,8);
   }
   continue;
  }
  if(ff_bump[i]){if(ff_bump[i]>18 && ff_by[i]>ff_y-6)ff_by[i]--;ff_bump[i]--;}
  else ff_by[i]+=speed+ff_flame[i];
  if(ff_by[i]>ff_world_height){ff_active[i]=0;continue;}
  if(!ff_breaker[i] && ff_has_hammer && ff_hammer>=5 && ff_hammer<=9 && !ff_hit_lock[i] && ff_abs((int16_t)ff_bx[i]-ff_x)<20 && ff_by[i]+16>=ff_y && ff_by[i]<=ff_y+30){
   ff_hit_lock[i]=1;ff_brick_hits[i]++;ff_tone(1650,5,7);
   if(ff_brick_hits[i]>=2){ff_return[i]=1;ff_bump[i]=0;ff_tone(1850,8,8);}else ff_bump[i]=24;
   continue;
  }
  if(ff_bump[i])continue;
  if(!ff_invuln && ff_abs((int16_t)ff_bx[i]-ff_x)<11 && ff_by[i]+6>=ff_y+5 && ff_by[i]<=ff_y+26){
   if(!ff_breaker[i])ff_active[i]=0;
   if(ff_has_hammer)ff_lose_hammer();
   else {ff_lives--;ff_invuln=100;ff_hud();ff_impact(2,ff_muted);ff_tone(550,16,8);if(!ff_lives){ff_gameover();return;}}
  }
  if(ff_active[i] && ff_breaker[i] && ff_by[i]>=60+ff_break_row[i]*32)ff_smash_window(i);
 }
}
static void ff_opening(void){
 uint8_t col,row,i;
 ff_tick++;if(ff_shake)ff_shake--;
 if(ff_tick<108){
  col=ff_tick/36;ff_ralphtarget=ff_columns[col];
  if(ff_ralphx<ff_ralphtarget)ff_ralphx+=2;else if(ff_ralphx>ff_ralphtarget)ff_ralphx-=2;
  ff_rage=(ff_tick%36)<24;
  if(ff_tick%36==24){
   for(row=0;row<ff_floors;row++){i=row*3+col;ff_windows[i]=ff_damage[i];ff_window(col,row,ff_windows[i]);}
   ff_shake=10;ff_impact(0,ff_muted);ff_tone(400,9,8);ff_roof_people((col&1)?0:1);
  }
 }else if(ff_tick==108){ff_rage=0;ff_footer("HELP!");}
 if(ff_tick>132 && ff_camera<ff_camera_max){ff_camera+=2;if(ff_camera>ff_camera_max)ff_camera=ff_camera_max;}
 if(ff_tick>156+ff_camera_max/2){ff_state=READY;ff_tick=0;ff_shake=0;ff_y=ff_world_height-32;ff_navigation();ff_roof_people(0);}
}
static void ff_rooftop(void){
 uint8_t roof=ff_wave%3==0?45:12;
 ff_tick++;
 if(ff_state==CLIMB){
  ff_move=8;
  if(ff_x<80){ff_x+=2;if(ff_x>80)ff_x=80;}else if(ff_x>80){ff_x-=2;if(ff_x<80)ff_x=80;}
  if(ff_y>roof){ff_y=ff_y>roof+3?ff_y-3:roof;ff_timer=0;}
  if(ff_ralphx<(roof==45?80:112))ff_ralphx++;else if(ff_ralphx>(roof==45?80:112))ff_ralphx--;
  if(ff_y==roof && ff_x==80){
   ff_move=0;ff_hammer=roof==45?0:12;
   if(++ff_timer==24){ff_state=roof==45?CROWD_THROW:TOPPLE;ff_tick=0;ff_fally=12;ff_tone(900,12,9);ff_footer("");if(roof==45){ff_ralphx=80;ff_roof_people(2);}}
  }
 }else if(ff_state==TOPPLE){
  ff_hammer=0;
  if(ff_ralphx<144)ff_ralphx++;
  ff_fally+=1+ff_tick/8;
  if(ff_fally>140){ff_state=CELEBRATE;ff_tick=0;ff_score+=500;ff_hud();if(ff_wave%3==0)ff_party_art();ff_footer(ff_wave%3==0?"PARTY!":"+500");ff_tone(1850,18,9);}
 }else if(ff_state==CELEBRATE){
  ff_y=12-((ff_tick>>3)&1)*2;ff_hammer=(ff_wave%3==0 && ff_tick<170)?0:(ff_tick&16)?12:0;
  if((ff_tick&15)==0)ff_roof_people((ff_tick>>4)&1);
  if(ff_tick==80)ff_footer(ff_wave%3==0?"SAVED!":"CLEAR");
  if(ff_tick>=(ff_wave%3==0?360:150)){if(ff_wave<99)ff_wave++;ff_level_card();}
 }
}
static void ff_crowd_throw(void){
 uint8_t flight;ff_tick++;
 if(ff_tick>=36 && ff_tick<60)ff_fally=12-(ff_tick-36)/2;
 if(ff_tick>=60){flight=ff_tick-60;ff_ralphx=80+flight*2;ff_fally=-4-(int16_t)flight*2+(uint16_t)flight*flight/16;}
 if(ff_tick==60)ff_tone(1100,12,8);
 if(ff_tick>=108 && ff_y>12)ff_y=ff_y>15?ff_y-3:12;
 if(ff_tick>=120){
  ff_state=CELEBRATE;ff_tick=0;ff_y=12;ff_score+=500;ff_hud();ff_party_art();ff_roof_people(1);ff_footer("PARTY!");ff_tone(1850,18,9);
 }
}
void felix_init(void) BANKED { }
void felix_update(void) BANKED {
 remove_LCD_ISRs();CRITICAL{remove_VBL(VBL_isr);IE_REG=VBL_IFLAG;}
 _shadow_OAM_base=(uint8_t)((uint16_t)&shadow_OAM>>8);
 DISPLAY_OFF;LCDC_REG=LCDCF_BG8800|LCDCF_BG9800|LCDCF_WIN9C00|LCDCF_OBJ16|LCDCF_OBJON|LCDCF_BGON;
 SCX_REG=SCY_REG=0;NR52_REG=0x80;NR50_REG=0x55;NR51_REG=0x11;
 ff_old=joypad();ff_best=0;ff_muted=0;ff_entry_rank=255;ff_scores_load();ff_audio_init();ff_splash();
 while(1){
  wait_vbl_done();ff_frame++;ff_sky_frame++;ff_rng+=DIV_REG+1;
  ff_keys=joypad();ff_pressed=ff_keys&~ff_old;ff_old=ff_keys;
  if(ff_sound && !--ff_sound)NR12_REG=0;
  if(ff_pressed&J_B){ff_muted^=1;NR12_REG=NR22_REG=NR42_REG=0;}
  switch(ff_state){
   case SPLASH:
    ff_tick++;
    if(ff_tick<=16 && (ff_tick&3)==0)ff_splash_fade(ff_tick>>2);
    else if(ff_tick>=134 && (ff_tick&3)==2)ff_splash_fade((150-ff_tick)>>2);
    if(ff_tick>=150 || ff_pressed&(J_START|J_A))ff_title();break;
   case TITLE:
    ff_tick++;if(ff_pressed)ff_tick=0;
    if(ff_pressed&(J_START|J_A))ff_begin();else if(ff_tick>=1800)ff_scoreboard();break;
   case CARD:ff_tick++;if(ff_tick>=110)ff_new_wave();break;
   case SMASH:ff_opening();break;
   case READY:
    ff_tick++;
    if(ff_tick==2 && !ff_muted)ff_voice_play();
    if(ff_tick>30 && ff_y>ff_targety)ff_y=ff_y>ff_targety+3?ff_y-3:ff_targety;
    if(ff_tick>=60 && ff_y==ff_targety){ff_state=PLAY;ff_clock=0;ff_tone(1650,8,6);}break;
   case PLAY:
    if(ff_pressed&J_START){ff_state=PAUSE;ff_resume=PLAY;ff_footer("PAUSE");NR12_REG=0;}
    else {
     ff_play();if(ff_state==PLAY)ff_countdown();
     if(ff_left<ff_floors*3)ff_taunted=0;
     if(ff_state==PLAY && ff_left==ff_floors*3 && !ff_taunted)ff_start_taunt();
    }break;
   case PAUSE:
    if(ff_pressed&J_SELECT)ff_begin();
    else if(ff_pressed&J_START){ff_state=ff_resume;ff_navigation();}break;
   case CLEAR:
    if(ff_spark)ff_spark--;if(ff_hammer)ff_hammer--;
    if(ff_timer)ff_timer--;else{ff_state=CLIMB;ff_tick=0;ff_timer=0;ff_footer("");}break;
   case CLIMB:case TOPPLE:case CELEBRATE:ff_rooftop();break;
   case DEFEAT:
    ff_tick++;if(ff_tick==16)ff_tone(700,16,7);if(ff_tick==32)ff_tone(500,24,6);
    if(ff_tick>=72)ff_results();break;
   case GAMEOVER:
    ff_tick++;
    if(ff_entry_rank!=255 && (ff_tick>=90 || ff_pressed&(J_START|J_A)))ff_enter_initials();
    else if(ff_pressed&J_START)ff_title();break;
   case INITIALS:ff_name_input();break;
   case SCORES:
    ff_tick++;SCY_REG=ff_tick<=120?0:ff_tick<408?(ff_tick-120)/3:96;
    if(ff_pressed&(J_START|J_A))ff_title();else if(ff_tick>=528)ff_splash();break;
   case RALPH_WINS:ff_ralph_wins();break;
   case TAUNT:ff_taunt();break;
   case CROWD_THROW:ff_crowd_throw();break;
  }
  ff_audio_tick((ff_state==TITLE || ff_state==SCORES || ff_state==INITIALS)?4:(ff_state==PLAY || ff_state==TAUNT)?1:(ff_state==CLEAR || ff_state==CLIMB || ff_state==TOPPLE || ff_state==CELEBRATE || ff_state==CROWD_THROW)?((ff_state==CELEBRATE && ff_wave%3==0)?3:2):0,ff_muted || ff_state==PAUSE);
  ff_draw();
 }
}
