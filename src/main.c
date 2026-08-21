/*notas
return ok activa pin 13-gpioc que es el led interno
return ok es el verificador de activacion de comandos
*/

#include "lcd.h"

#define a 13

lcd_t view;

int main(void){
    view.crtl_puerto=GPIOB;
    view.cmd_puerto=GPIOE;
    view.cmd_pines[0]=0;
    view.cmd_pines[1]=1;
    view.cmd_pines[2]=2;
    view.cmd_pines[3]=3;
    view.cmd_pines[4]=4;
    view.cmd_pines[5]=5;
    view.cmd_pines[6]=6;
    view.cmd_pines[7]=7;
    view.regis=9;
    view.write=10;

    lcd_init(&view);
    
        while(1){
    lcd_clear(&view);
    lcd_point(&view, 0, 0);
    lcd_print(&view, "chong CHONG");
    lcd_point(&view, 0, 1);
    lcd_print(&view, "aspen 102.3");
    }
}