"""Pack the authored voice WAV as native 4-bit wave-channel blocks."""
from pathlib import Path
import wave

root=Path(__file__).resolve().parents[1]
engine=root/'plugins/fix-it-felix/engine'
with wave.open(str(root/'art/felix/audio/i-can-fix-it.wav'),'rb') as wav:
    assert (wav.getnchannels(),wav.getsampwidth(),wav.getframerate())==(1,1,8192)
    pcm=wav.readframes(wav.getnframes())
# Speech gets a dedicated gain boost before quantization; the music is unchanged.
pcm=bytes(max(0,min(255,round(128+(value-128)*1.8))) for value in pcm)
pcm+=bytes([128])*((-len(pcm))%32)
packed=[(pcm[i]&0xF0)|(pcm[i+1]>>4) for i in range(0,len(pcm),2)]
source='''#pragma bank 255
#include <gb/gb.h>
#include <gb/cgb.h>
#include "felix_voice.h"
/* 8192 Hz, 4-bit PCM; wave RAM is refreshed in 32-sample blocks.
 * Timer cadence follows the GBDK wav_sample example. Only VBlank
 * interrupts are enabled in this scene; playback polls the timer flag.
 * Called during the pre-round pose, before the repair clock starts. */
static const uint8_t voice[]={
'''+',\n'.join(','.join(str(x) for x in packed[i:i+24]) for i in range(0,len(packed),24))+'''
};
void ff_voice_play(void) BANKED {
 uint16_t offset;uint8_t i,old_tac=TAC_REG,old_tma=TMA_REG,old_volume=NR50_REG;
 NR12_REG=NR22_REG=NR42_REG=0;NR50_REG=0x77;NR51_REG=0xFF;
 TAC_REG=0;TMA_REG=(KEY1_REG&0x80)?0x80:0xC0;TIMA_REG=TMA_REG;
 IF_REG&=~TIM_IFLAG;TAC_REG=7;
 for(offset=0;offset<sizeof(voice);offset+=16){
  NR30_REG=0;
  for(i=0;i<16;i++)AUD3WAVE[i]=voice[offset+i];
  NR30_REG=0x80;NR31_REG=0xFE;NR32_REG=0x20;NR33_REG=0;NR34_REG=0xC7;
  while(!(IF_REG&TIM_IFLAG));
  IF_REG&=~TIM_IFLAG;
 }
 NR30_REG=0;NR50_REG=old_volume;NR51_REG=0xBB;TAC_REG=0;TMA_REG=old_tma;TIMA_REG=old_tma;TAC_REG=old_tac;
 IF_REG&=~TIM_IFLAG;
}
'''
(engine/'src/felix_voice.c').write_text(source)
(engine/'include/felix_voice.h').write_text('#ifndef FELIX_VOICE_H\n#define FELIX_VOICE_H\n#include <gb/gb.h>\nvoid ff_voice_play(void) BANKED;\n#endif\n')
print({'voice_bytes':len(packed),'seconds':len(pcm)/8192})
