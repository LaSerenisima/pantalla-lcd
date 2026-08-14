#ifndef LCD_H
#define LCD_H

#include "stm32f103xb.h"
#include "stdbool.h"

typedef struct{

    //d7s
    GPIO_TypeDef* lcd_puerto;
    int lcd_pines[10];

}lcd_t;

void sis_init (lcd_t*);
void disp_init (lcd_t*);
int supr   (lcd_t*);
int r   (lcd_t*);
int l   (lcd_t*);
int point   (lcd_t*);
int print   (lcd_t*);
int custom   (lcd_t*);


#endif