
#ifndef LCD_H
#define LCD_H

#include "stm32f103xb.h"
#include "stdbool.h"

typedef struct{

     GPIO_TypeDef* cmd_puerto;
    int cmd_pines[7];
unsigned int regis; 
unsigned int write;
GPIO_TypeDef* crtl_puerto; 

}lcd_t;

void lcd_init (lcd_t*); //inicia pines
int lcd_send (lcd_t*);
int lcd_supr   (lcd_t*); //borra todo
int lcd_left   (lcd_t*); //desplaza pantalla
int lcd_rigth (lcd_t*); //desplaza cursor
int lcd_point   (lcd_t*,  int col, int fil); //configura el puntero, titila, con o sin
int lcd_print   (lcd_t*, char *txt); //manda texto
int lcd_custom   (lcd_t*); //caracter custom


#endif
