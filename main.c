
#define F_CPU 16000000UL
#define BAUD 115200          


#include <avr/io.h>
#include <avr/sleep.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <avr/wdt.h>
#include<string.h>
#include <avr/eeprom.h>


#include "micro-ecc-master/uECC.h"
#include "uart.h"
#include "led.h"
#include "courbe.h"
#include "epprom.h"




#define COMMAND_LIST_CREDENTIALS 0
#define COMMAND_MAKE_CREDENTIAL 1
#define COMMAND_GET_ASSERTION 2
#define COMMAND_RESET 3

#define STATUS_OK 0
#define STATUS_ERR_COMMAND_UNKNOWN 1
#define STATUS_ERR_CRYPTO_FAILED 2
#define STATUS_ERR_BAD_PARAMETER 3 
#define STATUS_ERR_NOT_FOUND 4
#define STATUS_ERR_STORAGE_FULL 5
#define STATUS_ERR_APPROVAL 6

#define LEN_CLIENT_DATA_HASH 20
#define LEN_SIGNATURE 40
// #define LEN_APP 20
// #define LEN_CRE 16   Defini dans  eeprom.h
// #define LEN_CLE_PV 21


uint8_t receive_bytes(uint8_t *dst, uint8_t len);
void send_error(uint8_t error_code);
void MakeCredential(void);
void GetAssertion(void);
void ListCredentials(void);
void Reset(void);


static uint8_t g_buffer[LEN_CLIENT_DATA_HASH+LEN_APP];
static uint8_t g_app_id[LEN_APP];
static uint8_t g_cle_public[LEN_SIGNATURE];
static uint8_t g_cle_prive[LEN_CLE_PV];
static uint8_t g_credential_id[LEN_CRE];
static uint8_t g_clientDataHash[LEN_CLIENT_DATA_HASH];
static uint8_t g_signature[LEN_SIGNATURE];
static uint8_t g_resp_buf[1 + LEN_CRE + LEN_SIGNATURE];

volatile uint8_t uart_wakeup = 0;



ISR(USART_RX_vect)
{
    uart_wakeup = 1;
}

void dormir(void)
{
    sleep_enable();
    sei();
    sleep_cpu();
    sleep_disable();
}


uint8_t receive_bytes(uint8_t *dst, uint8_t len)
{
    for (uint8_t i = 0; i < len; i++) {
        int c = UART__getchar();   // Bloque tant qu'aucun octet disponible
        
        dst[i] = (uint8_t)c;

    }

    return len;
}


void send_error(uint8_t error_code)
{
    //PORTD |= (1 << PD6);
    UART__putchar(error_code);
}





void MakeCredential(void){

   
    //recvoir le message
    if (receive_bytes(g_app_id, sizeof(g_app_id)) != sizeof(g_app_id)) {
        send_error(STATUS_ERR_BAD_PARAMETER);
        return;
    }
 

    // Consentement
    if (led() == 0) {
        send_error(STATUS_ERR_APPROVAL);
        return;
    }

    // Genere les clé

    if (creation(g_cle_public, g_cle_prive) == 0) {
        send_error(STATUS_ERR_CRYPTO_FAILED);
        return;
    }
    
    // Genere le credencial id
    if (randomFused(g_credential_id, sizeof(g_credential_id)) != 1) {
        send_error(STATUS_ERR_CRYPTO_FAILED);
        return;
    }
    
    // Stockage en EEPROM
    uint16_t eeprom_addr = 0;
    uint8_t existing = 0;

    if (find_entry(g_app_id, &eeprom_addr)) {
        existing = 1;
    } else {
        if (!find_empty_entry(&eeprom_addr)) {
            
            send_error(STATUS_ERR_STORAGE_FULL);
            return;
        }
    }
    
    write_epprom(existing,eeprom_addr,g_app_id,g_credential_id,g_cle_prive);
    
      
    // Reponse
    g_resp_buf[0] = STATUS_OK;
    memcpy(g_resp_buf + 1, g_credential_id, sizeof(g_credential_id));
    memcpy(g_resp_buf + 17, g_cle_public, sizeof(g_cle_public));
    
    UART__send(g_resp_buf, sizeof(g_resp_buf));;
    
    
}


void GetAssertion(void){

    //recvoir le message
    if (receive_bytes(g_buffer, sizeof(g_buffer)) != sizeof(g_buffer)) {
        send_error(STATUS_ERR_BAD_PARAMETER);
        return;
    }
   
    memcpy(g_app_id, g_buffer, sizeof(g_app_id));
    memcpy(g_clientDataHash, g_buffer + sizeof(g_app_id), sizeof(g_clientDataHash));

    //trouver la cle pv et cre_id grace a app_id

    uint16_t eeprom_addr = 0;
    if(find_entry(g_app_id, &eeprom_addr) == 0) { 
        // pas trouvé
        send_error(STATUS_ERR_NOT_FOUND);
        return;
    }
    
    
    
    // lire le credential et la clé privée dans l'EEPROM
    read_eeprom(eeprom_addr, g_credential_id, g_cle_prive);


    //autorisation
    if(led()==0){
        send_error(STATUS_ERR_APPROVAL);
        return;
    }

    //signer
    if(signer(g_cle_prive,g_clientDataHash,g_signature)==0){
        send_error(STATUS_ERR_CRYPTO_FAILED);
        return;
    }
    

    g_resp_buf[0] = STATUS_OK;
    memcpy(g_resp_buf + 1, g_credential_id, 16);
    memcpy(g_resp_buf + 17, g_signature, 40);

    
    UART__send(g_resp_buf, sizeof(g_resp_buf));
   
    
}


void ListCredentials(void){

    uint8_t count=count_entry();
    clear_buffers();
    send_error(STATUS_OK);
    UART__putchar(count);
    send_entry();
    
    
}

void Reset(void){
    //Consentement
    if(led()==0){
        send_error(STATUS_ERR_APPROVAL);
        return;
    }
    for (uint16_t i = 0; i < 1024; i++) {
        eeprom_update_byte((uint8_t*)i, 0x00);
    }
    send_error(STATUS_OK);
    
}


int main(void){

    DDRD |= (1 << DDD6);
    PORTD &= ~(1 << PORTD6);

    // Configuration bouton
    DDRD &= ~(1 << DDD2);
    PORTD |= (1 << PORTD2); 

    // Activer Watchdog Timer avec interruption toutes les 250ms (exemple)
    cli(); 
    wdt_reset();
    // WDT interrupt mode, interval 250ms
    WDTCSR = (1 << WDCE) | (1 << WDE); 
    WDTCSR = (1 << WDP2) | (1 << WDP0) | (1 << WDIE);  

    sei();
    UART__init();
    init_courbe(); 
    

    set_sleep_mode(SLEEP_MODE_IDLE); // mode sommeil 
    
    PORTD |= (1 << PD6);
    while (1) {
        dormir();
        uint8_t command;
        if (receive_bytes(&command, 1) != 1) {
            continue; 
        }
        
        switch (command) {
            case COMMAND_LIST_CREDENTIALS:
                ListCredentials();
                clear_buffers();
                break;

            case COMMAND_MAKE_CREDENTIAL:
                MakeCredential();
                clear_buffers();
                break;

            case COMMAND_GET_ASSERTION:
                GetAssertion();
                clear_buffers();
                break;
            case COMMAND_RESET:
                Reset();
                clear_buffers();
                break;
            default:
                send_error(STATUS_ERR_COMMAND_UNKNOWN);
                clear_buffers();
                break;
        }


        
        
        
    }

   

   
        

    return 0;

}




