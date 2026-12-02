#ifndef FELIX_ASSETS_H
#define FELIX_ASSETS_H
#include <gb/gb.h>
void ff_load_screen(uint8_t n) BANKED;
void ff_splash_fade(uint8_t level) BANKED;
void ff_load_brand(void) BANKED;
void ff_ground_floor(uint8_t floors) BANKED;
void ff_sky_style(uint8_t day) BANKED;
void ff_party_art(void) BANKED;
void ff_title_style(void) BANKED;
void ff_scroll_map(uint16_t camera) BANKED;
void ff_building_style(uint8_t building) BANKED;
void ff_roof_warning(uint8_t col) BANKED;
void ff_window(uint8_t col,uint8_t row,uint8_t damage) BANKED;
void ff_roof_restore(uint8_t col) BANKED;
void ff_black_card(void) BANKED;
void ff_roof_people(uint8_t cheer) BANKED;
uint8_t ff_people_pose(void) BANKED;
#endif
