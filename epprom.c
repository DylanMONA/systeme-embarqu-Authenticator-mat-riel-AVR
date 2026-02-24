#include <avr/io.h>
#include <avr/sleep.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include<string.h>
#include <avr/eeprom.h>
#include"epprom.h"
#include"uart.h"


// Cherche si app_id  est dans la epprom 
int find_entry(uint8_t* app_id, uint16_t* addr_found) {
   

    for(int i = 0; i < MAX_ENTRIES; i++) {
        uint16_t addr = i * ENTRY_SIZE;

        // Test du 1er octet
        if (eeprom_read_byte((uint8_t*)addr) != app_id[0])
            continue;

        //Test complete
        uint8_t flag = 1;
        for (uint8_t j = 1; j < LEN_APP; j++) {
            if (eeprom_read_byte((uint8_t*)(addr + j)) != app_id[j]) {
                flag = 0;
                break;
            }
        }

        if (flag) {
            *addr_found = addr;
            return 1;
        }
    }
    return 0;  // pas trouvé
}

// Compte le nombre d'entrée plein
uint8_t count_entry(void) {
    uint8_t count = 0;

    for (int i = 0; i < MAX_ENTRIES; i++) {
        uint16_t addr = i * ENTRY_SIZE;
        uint8_t flag = 1;
        //Verifie si app_id remplie 
        for (int j = 0; j < LEN_APP; j++) {
            if (eeprom_read_byte((uint8_t*)(addr + j)) != 0x00) {
                flag = 0;
                break;   
            }
        }

        if (!flag)
            count++;
    }
    return count; 
}

// Envoie les credential et l'app_id qui sont stocker
void send_entry(void){
    uint8_t cre_id [LEN_CRE];
    uint8_t app_id [LEN_APP];
    for (int i = 0; i < MAX_ENTRIES; i++) {
        uint16_t addr = i * ENTRY_SIZE;
        uint8_t flag = 1;

        for (int j = 0; j < LEN_APP; j++) {
            if (eeprom_read_byte((uint8_t*)(addr + j)) != 0x00) {
                flag = 0;
                break;   
            }
        }

        if (!flag){
            for (uint8_t k = 0; k < LEN_APP; k++) {
                app_id[k] = eeprom_read_byte((uint8_t*)(addr  + k));
            }
            for(uint8_t k =0;k<LEN_CRE;k++){
                cre_id [k]=eeprom_read_byte((uint8_t*)(addr + LEN_APP + k));
            }
            UART__send(cre_id,LEN_CRE);
            UART__send(app_id,LEN_APP);

        }
            
    }
}

// Trouver une entree vide
int find_empty_entry(uint16_t* addr_found) {
    
    // Parcours EEPROM 
    for(int i = 0; i < MAX_ENTRIES; i++) {
        uint16_t addr = i * ENTRY_SIZE;
       
        // Vérifie si vide
        int empty = 1;
        for(int j = 0; j < LEN_APP+LEN_CLE_PV+LEN_CRE; j++) {
            if(eeprom_read_byte((uint8_t*)(addr + j)) != 0x00) {  // EEPROM non initialisée = 0x00
                empty = 0;
                break;
            }
        }
        if(empty) {
            *addr_found = addr;
            return 1;// Trouvé une entré vide
        }
    }
    return 0;// Rater
}


// new_entry =1 on a trouver app_id dans la eeprom
void write_epprom(uint8_t new_entry,uint16_t eeprom_addr,uint8_t *app_id,uint8_t *credential_id,uint8_t *cle_prive){
     // Stocker app_id (20 octets)
    if(new_entry==0){
        for(uint8_t i = 0; i < LEN_APP; i++){
            eeprom_write_byte((uint8_t*)(eeprom_addr + i), app_id[i]);
        }
    }
    

     // Stocker credential_id (16 octets)
     for(uint8_t i = 0; i < LEN_CRE; i++){
         eeprom_write_byte((uint8_t*)(eeprom_addr + LEN_APP+ i), credential_id[i]);
     }
 
     // Stocker clé privée (21 octets)
     for(uint8_t i = 0; i < LEN_CLE_PV; i++){
         eeprom_write_byte((uint8_t*)(eeprom_addr + LEN_APP+LEN_CRE + i), cle_prive[i]);
     }
}


void read_eeprom(uint16_t addr, uint8_t *cre_id, uint8_t *cle_pv)
{
    // Lire credential_id (16 octets)
    for (uint8_t i = 0; i < LEN_CRE; i++) {
        cre_id[i] = eeprom_read_byte((uint8_t*)(addr + LEN_APP + i));
    }

    // Lire la clé privée (21 octets)
    for (uint8_t i = 0; i < LEN_CLE_PV; i++) {
        cle_pv[i] = eeprom_read_byte((uint8_t*)(addr + LEN_CRE+LEN_APP + i));
    }
}