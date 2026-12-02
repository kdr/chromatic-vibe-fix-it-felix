#pragma bank 255
#include <gb/gb.h>
#include <stdint.h>
#include "felix_scores.h"

/* Dedicated battery-backed SRAM slot: bank 3, final 256 bytes.
 * Version, initials, ordering and checksum are validated before use.
 * Commit the signature last so an interrupted write is rejected. */
#define SAVE_BYTES 56
static uint16_t scores[10];
static char names[10][3];
static uint16_t checksum(const uint8_t *data){
 uint16_t sum=0x4D46;uint8_t i;
 for(i=4;i<54;i++)sum=(sum<<1)^(sum>>15)^data[i];
 return sum;
}
void ff_scores_load(void) BANKED {
 volatile uint8_t *ram=(volatile uint8_t *)0xBF00;
 uint8_t data[SAVE_BYTES],i,j,valid=1;uint16_t value,previous=65535;
 for(i=0;i<10;i++){scores[i]=0;for(j=0;j<3;j++)names[i][j]='A';}
 ENABLE_RAM;SWITCH_RAM(3);for(i=0;i<SAVE_BYTES;i++)data[i]=ram[i];SWITCH_RAM(0);DISABLE_RAM;
 if(data[0]!='F'||data[1]!='M'||data[2]!='L'||data[3]!=1)return;
 if(checksum(data)!=(uint16_t)(data[54]|((uint16_t)data[55]<<8)))return;
 for(i=0;i<10;i++){
  value=data[4+i*5]|((uint16_t)data[5+i*5]<<8);
  if(value>previous)valid=0;previous=value;
  for(j=0;j<3;j++)if(data[6+i*5+j]<'A'||data[6+i*5+j]>'Z')valid=0;
 }
 if(!valid)return;
 for(i=0;i<10;i++){scores[i]=data[4+i*5]|((uint16_t)data[5+i*5]<<8);for(j=0;j<3;j++)names[i][j]=data[6+i*5+j];}
}
uint8_t ff_scores_rank(uint16_t score) BANKED {
 uint8_t i;if(!score)return 255;
 for(i=0;i<10;i++)if(score>=scores[i])return i;
 return 255;
}
void ff_scores_save(uint8_t rank,uint16_t score,const char *name) BANKED {
 volatile uint8_t *ram=(volatile uint8_t *)0xBF00;
 uint8_t data[SAVE_BYTES],i,j;uint16_t sum;
 if(rank>=10)return;
 for(i=9;i>rank;i--){scores[i]=scores[i-1];for(j=0;j<3;j++)names[i][j]=names[i-1][j];}
 scores[rank]=score;for(j=0;j<3;j++)names[rank][j]=name[j];
 data[0]='F';data[1]='M';data[2]='L';data[3]=1;
 for(i=0;i<10;i++){data[4+i*5]=(uint8_t)scores[i];data[5+i*5]=scores[i]>>8;for(j=0;j<3;j++)data[6+i*5+j]=names[i][j];}
 sum=checksum(data);data[54]=(uint8_t)sum;data[55]=sum>>8;
 ENABLE_RAM;SWITCH_RAM(3);ram[0]=0;
 for(i=4;i<SAVE_BYTES;i++)ram[i]=data[i];
 ram[1]=data[1];ram[2]=data[2];ram[3]=data[3];ram[0]=data[0];
 SWITCH_RAM(0);DISABLE_RAM;
}
uint16_t ff_scores_value(uint8_t rank) BANKED {return rank<10?scores[rank]:0;}
void ff_scores_name(uint8_t rank,char *name) BANKED {
 uint8_t i;for(i=0;i<3;i++)name[i]=rank<10?names[rank][i]:'A';name[3]=0;
}
