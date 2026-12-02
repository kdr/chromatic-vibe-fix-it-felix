#ifndef FELIX_SCORES_H
#define FELIX_SCORES_H
#include <gb/gb.h>
void ff_scores_load(void) BANKED;
uint8_t ff_scores_rank(uint16_t score) BANKED;
void ff_scores_save(uint8_t rank,uint16_t score,const char *name) BANKED;
uint16_t ff_scores_value(uint8_t rank) BANKED;
void ff_scores_name(uint8_t rank,char *name) BANKED;
#endif
