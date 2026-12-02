#ifndef FELIX_AUDIO_H
#define FELIX_AUDIO_H
#include <gb/gb.h>
void ff_audio_init(void) BANKED;
void ff_audio_tick(uint8_t mode,uint8_t muted) BANKED;
void ff_impact(uint8_t kind,uint8_t muted) BANKED;
#endif
