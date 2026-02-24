#ifndef EPPROM_H
#define EPPROM_H



#include <avr/io.h>
#include <avr/sleep.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include<string.h>

#define LEN_APP 20
#define LEN_CRE 16
#define LEN_CLE_PV 21

#define ENTRY_SIZE ( LEN_APP + LEN_CRE + LEN_CLE_PV )
#define MAX_ENTRIES 17  // taille epprom / taille de nos donnees a stocke = 1024 / 57 = 17 



int find_entry(uint8_t* app_id, uint16_t* addr_found);

int find_empty_entry(uint16_t* addr_found) ;
void write_epprom(uint8_t new_entry,uint16_t eeprom_addr,uint8_t *app_id,uint8_t *credential_id,uint8_t *cle_prive);
void read_eeprom(uint16_t addr, uint8_t *cre_id, uint8_t *cle_pv);
uint8_t count_entry(void);
void send_entry(void);

#endif