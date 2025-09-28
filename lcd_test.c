#include "lcd_test.h"

#include "LCD_1in28.h"

#include "pico/stdlib.h"
#include "hardware/adc.h"

#include <stdio.h>
#include <stdlib.h> // malloc() free()

UBYTE flag = 0,flgh = 0,l;
UWORD *Arrow,*BlackImage,x,y;
struct repeating_timer timer_Get_Point;

bool timer_screen_refresh_cb(struct repeating_timer *t)
{
    l++;//Determine continuous or single point 
    if (l == 253)
    {
        l = 252;
    }      
  return true;
}


void LCD_Test()
{
    if (DEV_Module_Init() != 0)
    {
        return;
    }

    /* LCD Init */
    printf("Loading MOTOPASS...\r\n");
    LCD_1IN28_Init(HORIZONTAL);
    LCD_1IN28_Clear(MAGENTA);
    //backlight settings
    DEV_SET_PWM(100);

    //set buffer
    UDOUBLE Imagesize = LCD_1IN28_HEIGHT * LCD_1IN28_WIDTH * 2;
    if ((Arrow = (UWORD *)malloc(Imagesize)) == NULL)
    {
        printf("Failed to apply for black memory...\r\n");
        exit(0);
    }
    // /*1.Create a new image cache named IMAGE_RGB and fill it with white*/
    Paint_NewImage((UBYTE *)Arrow, LCD_1IN28.WIDTH, LCD_1IN28.HEIGHT, 0, WHITE);
    Paint_SetScale(65);
    Paint_Clear(BLACK);
    Paint_SetRotate(ROTATE_0);
    LCD_1IN28_Display(Arrow); 

    // /* GUI */
    printf("drawing...\r\n");
    add_repeating_timer_us(1000, timer_screen_refresh_cb, NULL, &timer_Get_Point);

    // /*2.Drawing on the image*/
    // arrow body line
    Paint_DrawLine(120, 40, 120, 140, WHITE, DOT_PIXEL_4X4, LINE_STYLE_SOLID);
    // arrow point cornet lines
    Paint_DrawLine(120, 40, 90, 70, WHITE, DOT_PIXEL_4X4, LINE_STYLE_SOLID);
    Paint_DrawLine(120, 40, 150, 70, WHITE, DOT_PIXEL_4X4, LINE_STYLE_SOLID);
    
    Paint_DrawString_EN(55, 180, "Manolis 2025", &Font16, BLACK, WHITE);

    // /*3.Refresh the picture in RAM to LCD*/
    LCD_1IN28_Display(Arrow);
    DEV_Delay_ms(10000);

    /* Module Exit */
    free(Arrow);
    Arrow = NULL;

    DEV_Module_Exit();
    return;
}