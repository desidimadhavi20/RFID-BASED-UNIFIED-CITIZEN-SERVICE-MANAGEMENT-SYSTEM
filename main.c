#include <lpc214x.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "gpio.h"
#include "lcd.h"
#include "uart.h"
#include "rfid.h"
#include "eeprom.h"
#include "rtc.h"
#include "keypad.h"

#define SW_ADMIN (IOPIN0 & (1 << 14))
#define SW_USER  (IOPIN0 & (1 << 15))

typedef struct {
    char uid[9];
    char name[20];
    char pan[11];
    char address[20];
    uint16_t balance;
    uint8_t voted;
    uint16_t dl_expiry;
    uint8_t active;
} Citizen;

Citizen current;
int current_slot = -1;

/* Function Prototypes */
void PAN_Module(void);
void ATM_Module(void);
void Voting_Module(void);
void DL_Module(void);
int Get_Password(void);
uint16_t Get_Amount(char* msg);

char Get_Valid_Key(const char* allowed) {
    char k;
    while(1) {
        k = 0; while(!k) k = Keypad_GetKey();
        if(strchr(allowed, k)) {
            while(Keypad_GetKey() != 0); /* Wait release */
            return k;
        }
        Buzzer_Beep(100);
    }
}

void Admin_Mode(void) {
    char n_uid[9];
    int i;
    Citizen nU;
    LCD_Clear(); LCD_Print("ADMIN: Register");
    LCD_SetCursor(1,0); LCD_Print("Scan Card...");
    if (RFID_Read_Extracted(n_uid)) {
        for(i=0; i<4; i++) {
            EEPROM_ReadBuffer(i*32, (uint8_t*)&nU, sizeof(Citizen));
            if(nU.active == 1 && strcmp(nU.uid, n_uid) == 0) {
                LCD_Clear(); LCD_Print("Already Exists!");
                delay_ms(2000); return;
            }
        }
        for(i=0; i<4; i++) {
            EEPROM_ReadBuffer(i*32, (uint8_t*)&nU, sizeof(Citizen));
            if(nU.active != 1) {
                strcpy(nU.uid, n_uid);
                strcpy(nU.name, "BHAVESH");
                strcpy(nU.pan, "ABCDE1234F");
                strcpy(nU.address, "HYDERABAD");
                nU.balance = 5000;
                nU.voted = 0;
                nU.dl_expiry = 2027;
                nU.active = 1;
                EEPROM_WriteBuffer(i*32, (uint8_t*)&nU, sizeof(Citizen));
                LCD_Clear(); LCD_Print("Saved Slot:"); LCD_Data(i+'1');
                Buzzer_Beep(200); delay_ms(2000); return;
            }
        }
    }
}

void User_Mode(void) {
    char s_uid[9];
    int i;
    char choice;

    LCD_Clear(); LCD_Print("USER: Scan Card");
    if(RFID_Read_Extracted(s_uid)) {
        for(i=0;i<4;i++) {
            EEPROM_ReadBuffer(i*32,(uint8_t*)&current,sizeof(Citizen));
            if(current.active==1 && strcmp(current.uid,s_uid)==0) {
                current_slot=i;
                LED_Green_On();
                Buzzer_Beep(200);
                if(Get_Password()) {
                    while(1) {
                        LCD_Clear();
                        LCD_Print("1 PAN 2 ATM");
                        LCD_SetCursor(1,0);
                        LCD_Print("3 VOTE 4 DL");
                        choice=Get_Valid_Key("12345");
                        if(choice=='1') PAN_Module();
                        else if(choice=='2') ATM_Module();
                        else if(choice=='3') Voting_Module();
                        else if(choice=='4') DL_Module();
                        else if(choice=='5') break;
                    }
                }
                LED_Green_Off();
                return;
            }
        }
        LED_Red_On(); Buzzer_Beep(1000);
        LCD_Clear(); LCD_Print("Unknown Card");
        delay_ms(2000); LED_Red_Off();
    }
}

void PAN_Module(void);
void ATM_Module(void);
void Voting_Module(void);
void DL_Module(void);
int Get_Password(void);
uint16_t Get_Amount(char* msg);

char Get_Valid_Key(const char* allowed) {
    char k;
    while(1) {
        k = 0; while(!k) k = Keypad_GetKey();
        if(strchr(allowed, k)) {
            while(Keypad_GetKey() != 0); /* Wait release */
            return k;
        }
        Buzzer_Beep(100);
    }
}

void Admin_Mode(void) {
    char n_uid[9];
    int i;
    Citizen nU;
    LCD_Clear(); LCD_Print("ADMIN: Register");
    LCD_SetCursor(1,0); LCD_Print("Scan Card...");
    if (RFID_Read_Extracted(n_uid)) {
        for(i=0; i<4; i++) {
            EEPROM_ReadBuffer(i*32, (uint8_t*)&nU, sizeof(Citizen));
            if(nU.active == 1 && strcmp(nU.uid, n_uid) == 0) {
                LCD_Clear(); LCD_Print("Already Exists!");
                delay_ms(2000); return;
            }
        }
        for(i=0; i<4; i++) {
            EEPROM_ReadBuffer(i*32, (uint8_t*)&nU, sizeof(Citizen));
            if(nU.active != 1) {
                strcpy(nU.uid, n_uid);
                strcpy(nU.name, "BHAVESH");
                strcpy(nU.pan, "ABCDE1234F");
                strcpy(nU.address, "HYDERABAD");
                nU.balance = 5000;
                nU.voted = 0;
                nU.dl_expiry = 2027;
                nU.active = 1;
                EEPROM_WriteBuffer(i*32, (uint8_t*)&nU, sizeof(Citizen));
                LCD_Clear(); LCD_Print("Saved Slot:"); LCD_Data(i+'1');
                Buzzer_Beep(200); delay_ms(2000); return;
            }
        }
    }
}

void User_Mode(void) {
    char s_uid[9];
    int i;
    LCD_Clear(); LCD_Print("USER: Scan Card");
    if (RFID_Read_Extracted(s_uid)) {
        for(i=0; i<4; i++) {
            EEPROM_ReadBuffer(i*32, (uint8_t*)&current, sizeof(Citizen));
            if(current.active == 1 && strcmp(current.uid, s_uid) == 0) {
                current_slot = i;
                LED_Green_On(); Buzzer_Beep(200);
                if(Get_Password()) {
                    if(current.service_type == 0) PAN_Module();
                    else if(current.service_type == 1) ATM_Module();
                    else if(current.service_type == 2) Voting_Module();
                    else if(current.service_type == 3) DL_Module();
                }
                LED_Green_Off(); return;
            }
        }
        LED_Red_On(); Buzzer_Beep(1000);
        LCD_Clear(); LCD_Print("Unknown Card");
        delay_ms(2000); LED_Red_Off();
    }
}

void PAN_Module(void) {
    LCD_Clear(); LCD_Print("PAN:"); LCD_Print(current.pan);
    LCD_SetCursor(1,0); LCD_Print("1:NEXT  4:EXIT");
    if(Get_Valid_Key("14") == '4') return;
    LCD_Clear(); LCD_Print("Name:"); LCD_Print(current.name);
    LCD_SetCursor(1,0); LCD_Print("1:NEXT  4:EXIT");
    if(Get_Valid_Key("14") == '4') return;
    LCD_Clear(); LCD_Print("DOB: 25/06/1995");
    LCD_SetCursor(1,0); LCD_Print("4:EXIT TO HOME");
    while(Get_Valid_Key("4") != '4');
}

void ATM_Module(void) {
    while(1) {
        char op; uint16_t amt; char s[16];
        LCD_Clear(); LCD_Print("1:Bal 2:Wth 3:Dp");
        LCD_SetCursor(1,0); LCD_Print("4:EXIT TO HOME");
        op = Get_Valid_Key("1234");
        if(op == '4') return;
        if(op == '1') {
            sprintf(s, "Balance: %u", current.balance);
            LCD_Clear(); LCD_Print(s); LCD_SetCursor(1,0); LCD_Print("4:BACK TO MENU");
            while(Get_Valid_Key("4") != '4');
        } else if(op == '2') {
            amt = Get_Amount("Withdraw Amt:");
            if(amt > 0 && current.balance >= (amt + 500)) {
                current.balance -= amt;
                EEPROM_WriteBuffer(current_slot*32, (uint8_t*)&current, sizeof(Citizen));
                LCD_Clear(); LCD_Print("Success!"); delay_ms(2000);
            } else { LCD_Clear(); LCD_Print("Low Balance!"); delay_ms(2000); }
        } else if(op == '3') {
            amt = Get_Amount("Deposit Amt:");
            if(amt > 0) {
                current.balance += amt;
                EEPROM_WriteBuffer(current_slot*32, (uint8_t*)&current, sizeof(Citizen));
                LCD_Clear(); LCD_Print("Success!"); delay_ms(2000);
            }
        }
    }
}

void Voting_Module(void) {
    char v, conf;
    if(current.voted) { LCD_Clear(); LCD_Print("Already Voted!"); delay_ms(2000); return; }
    while(1) {
        LCD_Clear(); LCD_Print("1:BJP 2:INC 3:AAP");
        LCD_SetCursor(1,0); LCD_Print("4:CJP 5:EXIT");
        v = Get_Valid_Key("12345");
        if(v == '5') return;
        LCD_Clear();
        if(v=='1') LCD_Print("Confirm BJP?"); else if(v=='2') LCD_Print("Confirm INC?");
        else if(v=='3') LCD_Print("Confirm AAP?"); else if(v=='4') LCD_Print("Confirm CJP?");
        LCD_SetCursor(1,0); LCD_Print("1:YES 2:RE-SELECT");
        conf = Get_Valid_Key("12");
        if(conf == '1') {
            current.voted = 1;
            EEPROM_WriteBuffer(current_slot*32, (uint8_t*)&current, sizeof(Citizen));
            LCD_Clear(); LCD_Print("Vote Recorded!");
            Buzzer_Beep(200); delay_ms(2000); return;
        }
    }
}

void DL_Module(void) {
    uint16_t yr; RTC_Time now; RTC_GetTime(&now);
    yr = current.dl_expiry;
    LCD_Clear();
    if(yr >= now.year) {
        LCD_Print("VALID"); LCD_SetCursor(1,0); LCD_Print("SAFE DRIVE");
    } else {
        LCD_Print("NOT VALID"); LCD_SetCursor(1,0); LCD_Print("REVALID/RENEW");
        Buzzer_Beep(1000);
    }
    delay_ms(4000);
}

int Get_Password(void) {
    char p[5]; int i; 
    LCD_Clear(); LCD_Print("Enter PIN:"); LCD_SetCursor(1,0);
    for(i=0; i<4; i++) {
        p[i] = Get_Valid_Key("0123456789"); LCD_Data('*');
    }
    p[4] = '\0';
    if(strcmp(p, "1234") == 0) return 1;
    LED_Red_On(); Buzzer_On();
    LCD_Clear(); LCD_Print("Wrong Password!");
    delay_ms(2000); LED_Red_Off(); Buzzer_Off();
    return 0;
}

uint16_t Get_Amount(char* msg) {
    uint16_t v = 0; char k;
    LCD_Clear(); LCD_Print(msg); LCD_SetCursor(1,0);
    while(1) {
        k = Get_Valid_Key("0123456789#*");
        if(k >= '0' && k <= '9') { v = (v * 10) + (k - '0'); LCD_Data(k); }
        else if(k == '#') return v;
        else if(k == '*') return 0;
    }
}

void System_Init(void) {
    RTC_Time t; t.sec = 0; t.min = 30; t.hour = 10; t.dom = 24; t.month = 6; t.year = 2026;
    GPIO_Init(); UART0_Init(9600); LCD_Init(); EEPROM_Init(); RTC_Init(); Keypad_Init();
    RTC_SetTime(&t); PINSEL0 &= ~0xC0000000; IODIR0 &= ~((1<<14) | (1<<15));
    LCD_Clear(); LCD_Print("Citizen Portal"); delay_ms(2000);
}

int main(void) {
    System_Init();
    while(1) {
        if (!SW_ADMIN) Admin_Mode();
        else if (!SW_USER) User_Mode();
        else { LCD_SetCursor(0,0); LCD_Print("SELECT MODE     "); LCD_SetCursor(1,0); LCD_Print("SW1:ADM SW2:USR "); }
    }
}
