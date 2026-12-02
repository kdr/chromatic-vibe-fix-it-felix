from pathlib import Path
import math
r=Path(__file__).resolve().parents[1]/'plugins/fix-it-felix/engine'
(r/'include/felix_audio.h').write_text('''#ifndef FELIX_AUDIO_H
#define FELIX_AUDIO_H
#include <gb/gb.h>
void ff_audio_init(void) BANKED;
void ff_audio_tick(uint8_t mode,uint8_t muted) BANKED;
void ff_impact(uint8_t kind,uint8_t muted) BANKED;
#endif
''')
def note(m):return 0 if m==0 else round(2048-131072/(440*2**((m-69)/12)))
songs={
 'tension':[
  74,69,62,69,77,69,72,69,74,69,65,69,76,69,72,69,
  75,70,63,70,78,70,73,70,75,70,66,70,77,70,73,70,
  74,69,65,69,77,74,81,77,76,72,65,72,79,76,84,79,
  73,68,64,68,76,73,80,76,75,72,69,66,73,76,69,0],
 'victory':[74,0,74,77,81,0,79,77,76,79,81,86,0,86,0,0],
 'party':[74,78,81,86,85,81,78,74,76,79,83,88,86,83,79,76,78,81,86,90,88,86,85,81,79,83,88,91,90,88,86,0]
}
# Original eight-bar synth-pop hook: syncopated pulse lead, octave bass and
# a dance backbeat. Seven native frames per sixteenth gives roughly 128 BPM.
# Each event is (MIDI pitch, duration in sixteenths); 0 is a rest.
title_bars=[
 [(78,2),(81,1),(0,1),(83,2),(81,2),(78,3),(76,1),(74,4)],
 [(76,2),(0,1),(81,1),(85,2),(83,2),(81,3),(76,1),(73,4)],
 [(74,2),(78,1),(0,1),(83,2),(86,2),(85,2),(83,1),(81,1),(78,4)],
 [(79,3),(78,1),(74,2),(71,2),(74,2),(78,2),(79,4)],
 [(81,2),(0,1),(78,1),(86,3),(85,1),(83,2),(81,2),(78,4)],
 [(76,2),(81,2),(85,2),(88,2),(86,3),(85,1),(81,4)],
 [(83,3),(81,1),(78,2),(74,2),(78,2),(81,2),(83,2),(85,2)],
 [(86,2),(83,2),(79,3),(78,1),(76,2),(73,2),(76,2),(0,2)],
]
title_lead=[];title_bass=[]
for bar_index,(bar,root) in enumerate(zip(title_bars,[50,45,47,43,50,45,47,43])):
 assert sum(length for _,length in bar)==16
 for pitch,length in bar:title_lead.extend([note(pitch)]+[65535]*(length-1))
 bass=[65535]*16
 for tick,pitch in [(0,root),(4,root+12),(6,root+7),(8,root),(12,root+12),(14,root+7)]:
  if bar_index==7 and tick>=8:pitch+=2
  bass[tick]=round(2048-65536/(440*2**((pitch-69)/12)))
 title_bass.extend(bass)
assert len(title_lead)==len(title_bass)==128
# Minor-key gameplay arpeggios run at six frames per sixteenth (~149 BPM).
# Alternating octave/fifth bass pulses leave space for repairs and impacts.
tension_bass=[]
for root in [50,51,50,45]:
 for interval in [0,12,0,7,0,12,7,12]:
  pitch=root+interval
  tension_bass.extend([round(2048-65536/(440*2**((pitch-69)/12))),0])
assert len(songs['tension'])==len(tension_bass)==64
s='#pragma bank 255\n#include <gb/gb.h>\n#include "felix_audio.h"\n'
for name,notes in songs.items():s+=f'static const uint16_t ff_{name}[]={{'+','.join(str(note(m)) for m in notes)+'};\n'
for name,values in [('title_lead',title_lead),('title_bass',title_bass),('tension_bass',tension_bass)]:
 s+=f'static const uint16_t ff_{name}[]={{'+','.join(str(v) for v in values)+'};\n'
s+='''static uint8_t ff_song,ff_note,ff_beat,ff_noise_ticks,ff_noise_sfx;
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
'''
(r/'src/felix_audio.c').write_text(s)
