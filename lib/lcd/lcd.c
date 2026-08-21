#include "lcd.h"
#include "stm32f103xb.h"


void lcd_init(lcd_t* screen){
    
   if(screen->cmd_puerto == GPIOA) RCC->APB2ENR|=RCC_APB2ENR_IOPAEN;
    else if (screen->cmd_puerto == GPIOB) RCC->APB2ENR|=RCC_APB2ENR_IOPBEN;
    else if (screen->cmd_puerto == GPIOC) RCC->APB2ENR|=RCC_APB2ENR_IOPCEN;
    else if (screen->cmd_puerto == GPIOD) RCC->APB2ENR|=RCC_APB2ENR_IOPDEN;
    else if (screen->cmd_puerto == GPIOE) RCC->APB2ENR|=RCC_APB2ENR_IOPEEN;

    RCC->APB2ENR|=RCC_APB2ENR_IOPCEN|RCC_APB2ENR_AFIOEN;

    for(int i=0;i<8;i++){ 
        if(screen->cmd_pines[i]<8){
            screen->cmd_puerto -> CRL &=~ (0xF<<screen->cmd_pines[i]*4);
            screen->cmd_puerto -> CRL |=  (0x1<<screen->cmd_pines[i]*4);
        }else{
            screen->cmd_puerto -> CRH &=~ (0xF<<(screen->cmd_pines[i]%8)*4);
            screen->cmd_puerto -> CRH |=  (0x1<<(screen->cmd_pines[i]%8)*4);
        }
}
    if(screen->crtl_puerto == GPIOA) RCC->APB2ENR|=RCC_APB2ENR_IOPAEN;
    if(screen->crtl_puerto == GPIOB) RCC->APB2ENR|=RCC_APB2ENR_IOPBEN;  
    if(screen->crtl_puerto == GPIOC) RCC->APB2ENR|=RCC_APB2ENR_IOPCEN;  

    if(screen->regis<8){
        screen->crtl_puerto -> CRL &=~ (0xF<<(screen->regis*4));
        screen->crtl_puerto -> CRL |= (0x1<<(screen->regis*4));     
    }
    //R/W
    if(screen->write<8){
        screen->crtl_puerto -> CRH &=~ (0xF<<(screen->write*4));     
        screen->crtl_puerto -> CRH |= (0x1<<(screen->write*4));  
    }
}

int lcd_send (lcd_t* screen, uint8_t data, int rs){
    RCC->APB2ENR|=RCC_APB2ENR_IOPCEN;
    GPIOC-> BSRR|=(1<<13);
    screen->crtl_puerto -> BSRR|=(1<<(screen->write)+16);
    if(rs==0) screen->crtl_puerto -> BSRR|=(1<<(screen->regis)+16);
    else      screen->crtl_puerto -> BSRR|=(1<<screen->regis);
    for(int i=0;i<8;i++){
        if(data&1<<i) screen->cmd_puerto -> BSRR|=(1<<screen->cmd_pines[i]);
        else screen->cmd_puerto -> BSRR|=(1<<(screen->cmd_pines[i])+16);
    GPIOC-> BSRR|=(1<<13+16);
}}

int lcd_supr   (lcd_t* screen){
     GPIOC-> BSRR|=(1<<13);
    uint8_t code=0x01;
    lcd_send(screen,code,0);
    GPIOC-> BSRR|=(1<<13+16);
}

int lcd_rigth   (lcd_t* screen){
     GPIOC-> BSRR|=(1<<13);
    uint8_t code=0x1C;
    GPIOC-> BSRR|=(1<<13+16);
}

int lcd_left   (lcd_t* screen){
     GPIOC-> BSRR|=(1<<13);
    uint8_t code=0x18;
    GPIOC-> BSRR|=(1<<13+16);
}

int lcd_point   (lcd_t* screen, int col, int fil){
     GPIOC-> BSRR|=(1<<13);
    uint8_t code = col+sh[fil];
    lcd_send(screen,code,0);
    GPIOC-> BSRR|=(1<<13+16);
}

int lcd_print   (lcd_t* screen,char *txt){
     GPIOC-> BSRR|=(1<<13);
      while(*txt){
        lcd_send(screen, *txt, 1);
        txt++;
    }
    GPIOC-> BSRR|=(1<<13+16);
}

int lcd_custom   (lcd_t* screen){
     GPIOC-> BSRR|=(1<<13);
    //no se puede hacer el caracter custom
     GPIOC-> BSRR|=(1<<13+16);
}

uint8_t sh[2]={0x00,0x40}; //salto lineas