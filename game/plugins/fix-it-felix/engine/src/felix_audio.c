#pragma bank 255
#include <gb/gb.h>
#include "felix_audio.h"
static const uint16_t ff_tension[]={1825,1750,1602,1750,1860,1750,1798,1750,1825,1750,1673,1750,1849,1750,1798,1750,1837,1767,1627,1767,1871,1767,1812,1767,1837,1767,1694,1767,1860,1767,1812,1767,1825,1750,1673,1750,1860,1825,1899,1860,1849,1798,1673,1798,1881,1849,1923,1881,1812,1732,1650,1732,1849,1812,1890,1849,1837,1798,1750,1694,1812,1849,1750,0};
static const uint16_t ff_victory[]={1825,0,1825,1860,1899,0,1881,1860,1849,1881,1899,1936,0,1936,0,0};
static const uint16_t ff_party[]={1825,1871,1899,1936,1930,1899,1871,1825,1849,1881,1915,1949,1936,1915,1881,1849,1871,1899,1936,1959,1949,1936,1930,1899,1881,1915,1949,1964,1959,1949,1936,0};
static const uint16_t ff_title_lead[]={1871,65535,1899,0,1915,65535,1899,65535,1871,65535,65535,1849,1825,65535,65535,65535,1849,65535,0,1899,1930,65535,1915,65535,1899,65535,65535,1849,1812,65535,65535,65535,1825,65535,1871,0,1915,65535,1936,65535,1930,65535,1915,1899,1871,65535,65535,65535,1881,65535,65535,1871,1825,65535,1783,65535,1825,65535,1871,65535,1881,65535,65535,65535,1899,65535,0,1871,1936,65535,65535,1930,1915,65535,1899,65535,1871,65535,65535,65535,1849,65535,1899,65535,1930,65535,1949,65535,1936,65535,65535,1930,1899,65535,65535,65535,1915,65535,65535,1899,1871,65535,1825,65535,1871,65535,1899,65535,1915,65535,1930,65535,1936,65535,1915,65535,1881,65535,65535,1871,1849,65535,1812,65535,1849,65535,0,65535};
static const uint16_t ff_title_bass[]={1602,65535,65535,65535,1825,65535,1750,65535,1602,65535,65535,65535,1825,65535,1750,65535,1452,65535,65535,65535,1750,65535,1650,65535,1452,65535,65535,65535,1750,65535,1650,65535,1517,65535,65535,65535,1783,65535,1694,65535,1517,65535,65535,65535,1783,65535,1694,65535,1379,65535,65535,65535,1714,65535,1602,65535,1379,65535,65535,65535,1714,65535,1602,65535,1602,65535,65535,65535,1825,65535,1750,65535,1602,65535,65535,65535,1825,65535,1750,65535,1452,65535,65535,65535,1750,65535,1650,65535,1452,65535,65535,65535,1750,65535,1650,65535,1517,65535,65535,65535,1783,65535,1694,65535,1517,65535,65535,65535,1783,65535,1694,65535,1379,65535,65535,65535,1714,65535,1602,65535,1452,65535,65535,65535,1750,65535,1650,65535};
static const uint16_t ff_tension_bass[]={1602,0,1825,0,1602,0,1750,0,1602,0,1825,0,1750,0,1825,0,1627,0,1837,0,1627,0,1767,0,1627,0,1837,0,1767,0,1837,0,1602,0,1825,0,1602,0,1750,0,1602,0,1825,0,1750,0,1825,0,1452,0,1750,0,1452,0,1650,0,1452,0,1750,0,1650,0,1750,0};
static uint8_t ff_song,ff_note,ff_beat,ff_noise_ticks,ff_noise_sfx;
static const uint8_t ff_bass_wave[16]={0x01,0x23,0x45,0x67,0x89,0xAB,0xCD,0xEF,0xFE,0xDC,0xBA,0x98,0x76,0x54,0x32,0x10};
static const uint8_t ff_tension_wave[16]={0x00,0x22,0x44,0x66,0x88,0xAA,0xCC,0xEE,0xFF,0xDD,0xBB,0x99,0x77,0x55,0x33,0x11};
void ff_audio_init(void) BANKED {
 ff_song=ff_note=ff_beat=ff_noise_ticks=ff_noise_sfx=0;
 NR52_REG=0x80;NR50_REG=0x55;NR51_REG=0xBB;NR22_REG=NR30_REG=NR42_REG=0;
}
void ff_impact(uint8_t kind,uint8_t muted) BANKED {
 static const uint8_t pitch[4]={0x65,0x34,0x52,0x23};
 static const uint8_t envelope[4]={0xC3,0xA2,0xB2,0x82};
 static const uint8_t duration[4]={24,12,12,9};
 if(muted)return;kind&=3;
 NR41_REG=0;NR42_REG=envelope[kind];NR43_REG=pitch[kind];NR44_REG=0x80;ff_noise_ticks=duration[kind];ff_noise_sfx=1;
}
static void ff_tension_tick(void){
 uint16_t f;uint8_t step;
 if(ff_beat){ff_beat--;return;}
 if(ff_note>=64)ff_note=0;
 step=ff_note&15;ff_beat=5;
 f=ff_tension[ff_note];
 if(!f)NR22_REG=0;
 else{NR21_REG=(step&8)?0:0x40;NR22_REG=0x42;NR23_REG=(uint8_t)f;NR24_REG=0x80|(f>>8);}
 f=ff_tension_bass[ff_note];
 if(!f)NR30_REG=0;
 else{NR30_REG=0x80;NR31_REG=0;NR32_REG=0x40;NR33_REG=(uint8_t)f;NR34_REG=0x80|(f>>8);}
 /* A stomp, glass break, or hit owns the noise channel until it finishes. */
 if(!ff_noise_sfx && !(step&1)){
  NR41_REG=0;
  if(step==0 || step==8){NR42_REG=0x43;NR43_REG=0x65;ff_noise_ticks=3;}
  else if(step==4 || step==12){NR42_REG=0x33;NR43_REG=0x35;ff_noise_ticks=3;}
  else{NR42_REG=0x21;NR43_REG=0x15;ff_noise_ticks=2;}
  NR44_REG=0x80;
 }
 ff_note++;
}
static void ff_title_tick(void){
 uint16_t f;uint8_t step;
 if(ff_beat){ff_beat--;return;}
 if(ff_note>=128)ff_note=0;
 step=ff_note&15;ff_beat=6;
 f=ff_title_lead[ff_note];
 if(!f)NR22_REG=0;
 else if(f!=65535){NR21_REG=0x40;NR22_REG=0x63;NR23_REG=(uint8_t)f;NR24_REG=0x80|(f>>8);}
 f=ff_title_bass[ff_note];
 if(f!=65535){NR30_REG=0x80;NR31_REG=0;NR32_REG=0x40;NR33_REG=(uint8_t)f;NR34_REG=0x80|(f>>8);}
 if(!ff_noise_sfx && !(step&1)){
  NR41_REG=0;
  if(step==0 || step==8){NR42_REG=0x63;NR43_REG=0x65;ff_noise_ticks=4;}
  else if(step==4 || step==12){NR42_REG=0x43;NR43_REG=0x35;ff_noise_ticks=3;}
  else{NR42_REG=0x22;NR43_REG=0x15;ff_noise_ticks=2;}
  NR44_REG=0x80;
 }
 ff_note++;
}
void ff_audio_tick(uint8_t mode,uint8_t muted) BANKED {
 uint16_t f;uint8_t count,tempo,i;
 if(ff_noise_ticks && !--ff_noise_ticks){NR42_REG=0;ff_noise_sfx=0;}
 if(mode!=ff_song){
  if(ff_song==1 || ff_song==4){NR30_REG=0;if(!ff_noise_sfx){NR42_REG=0;ff_noise_ticks=0;}}
  ff_song=mode;ff_note=ff_beat=0;NR22_REG=0;
  if(mode==1 || mode==4){NR30_REG=0;for(i=0;i<16;i++)AUD3WAVE[i]=mode==1?ff_tension_wave[i]:ff_bass_wave[i];}
 }
 if(muted){NR12_REG=NR22_REG=NR30_REG=NR42_REG=0;ff_noise_sfx=ff_noise_ticks=0;return;}
 NR51_REG=(mode==1 || mode==4)?0xFF:0xBB;
 if(mode==1){ff_tension_tick();return;}
 if(mode==4){ff_title_tick();return;}
 if(!mode)return;
 if(ff_beat){ff_beat--;return;}
 count=mode==2?16:32;tempo=mode==2?7:10;
 if(ff_note>=count){NR22_REG=0;return;}
 f=mode==2?ff_victory[ff_note]:ff_party[ff_note];ff_note++;
 ff_beat=tempo-1;
 if(!f){NR22_REG=0;return;}
 NR21_REG=0x80;NR22_REG=0x52;
 NR23_REG=(uint8_t)f;NR24_REG=0x80|(f>>8);
}
