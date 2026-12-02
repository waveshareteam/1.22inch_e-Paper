/*****************************************************************************
* | File      	:   EPD_1in22_test.c
* | Author      :   Waveshare team
* | Function    :   1.22inch e-paper test demo
* | Info        :
*----------------
* |	This version:   V1.0
* | Date        :   2026-07-20
* | Info        :
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/
#include "EPD_Test.h"
#include "EPD_1in22.h"
#include <time.h> 

int EPD_1in22_test(void)
{

    Debug("EPD_1in22_test Demo\r\n");
    if(DEV_Module_Init()!=0){
        return -1;
    }

    Debug("e-Paper Init and Clear...\r\n");
	EPD_1IN22_Init();
    EPD_1IN22_Clear();
    DEV_Delay_ms(2000);

    //Create a new image cache
    UBYTE *BlackImage;
    UDOUBLE Imagesize = ((EPD_1IN22_WIDTH % 8 == 0)? (EPD_1IN22_WIDTH / 8 ): (EPD_1IN22_WIDTH / 8 + 1)) * EPD_1IN22_HEIGHT;
    if((BlackImage = (UBYTE *)malloc(Imagesize)) == NULL) {
        Debug("Failed to apply for black memory...\r\n");
        return -1;
    }
    Debug("Paint_NewImage\r\n");
    Paint_NewImage(BlackImage, EPD_1IN22_WIDTH, EPD_1IN22_HEIGHT, 0, WHITE);
	Paint_Clear(WHITE);
	
#if 0  // show bmp
    Debug("show bmp------------------------\r\n");
    Paint_SelectImage(BlackImage);
    GUI_ReadBmp("./pic/1in22.bmp", 0, 0);
    EPD_1IN22_Display(BlackImage);
    DEV_Delay_ms(3000);
#endif

#if 1   //show image for array    
    Debug("show image for array\r\n");
    EPD_1IN22_Init_Fast();
    EPD_1IN22_Display_Fast(gImage_image_1_22);
    DEV_Delay_ms(2000);
#endif

#if 1 // Drawing on the image
    Debug("Drawing\r\n");
    //1.Select Image
    EPD_1IN22_Init();
    Paint_SelectImage(BlackImage);
    Paint_Clear(WHITE);

    // 2.Drawing on the image
    Paint_DrawPoint(5, 10, BLACK, DOT_PIXEL_1X1, DOT_STYLE_DFT);
    Paint_DrawPoint(5, 25, BLACK, DOT_PIXEL_2X2, DOT_STYLE_DFT);
    Paint_DrawPoint(5, 40, BLACK, DOT_PIXEL_3X3, DOT_STYLE_DFT);
    Paint_DrawPoint(5, 55, BLACK, DOT_PIXEL_4X4, DOT_STYLE_DFT);

    Paint_DrawLine(20, 10, 70, 60, BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    Paint_DrawLine(70, 10, 20, 60, BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    Paint_DrawLine(170, 15, 170, 55, BLACK, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);
    Paint_DrawLine(150, 35, 190, 35, BLACK, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);

    Paint_DrawRectangle(20, 10, 70, 60, BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    Paint_DrawRectangle(85, 10, 130, 60, BLACK, DOT_PIXEL_1X1, DRAW_FILL_FULL);

    Paint_DrawCircle(170, 35, 20, BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    Paint_DrawCircle(170, 85, 20, BLACK, DOT_PIXEL_1X1, DRAW_FILL_FULL);
    Paint_DrawString_EN(5, 65, "waveshare", &Font20, BLACK, WHITE);
    Paint_DrawNum(5, 85, 123456789, &Font20, BLACK, WHITE);

    Paint_DrawString_CN(5, 100, "微雪电子", &Font24CN, WHITE, BLACK);

    EPD_1IN22_Display_Base(BlackImage);
	
    DEV_Delay_ms(2000);
#endif

#if 1   //Partial refresh, example shows time
    // EPD_1IN22_Init();
    // EPD_1IN22_Clear();
    printf("Partial refresh\r\n");
    Paint_NewImage(BlackImage, 95, 20, 0, WHITE);
    Paint_SelectImage(BlackImage);
	  Paint_SetScale(2);
    Paint_Clear(WHITE);
    
    PAINT_TIME sPaint_time;
    sPaint_time.Hour = 12;
    sPaint_time.Min = 34;
    sPaint_time.Sec = 56;
    UBYTE num = 10;
    UBYTE i = 0;
    for (;;) {
        sPaint_time.Sec = sPaint_time.Sec + 1;
        if (sPaint_time.Sec == 60) {
            sPaint_time.Min = sPaint_time.Min + 1;
            sPaint_time.Sec = 0;
            if (sPaint_time.Min == 60) {
                sPaint_time.Hour =  sPaint_time.Hour + 1;
                sPaint_time.Min = 0;
                if (sPaint_time.Hour == 24) {
                    sPaint_time.Hour = 0;
                    sPaint_time.Min = 0;
                    sPaint_time.Sec = 0;
                }
            }
        }
        
        Paint_Clear(WHITE);
        Paint_DrawTime(1, 1, &sPaint_time, &Font20, WHITE, BLACK);

        num = num - 1;
        if(num == 0) {
            break;
        }
        EPD_1IN22b_Display_Partial(BlackImage, 0, 150, 95, 170); // Xstart must be a multiple of 8
        i++;
        DEV_Delay_ms(500);
        }
#endif

#if 1   // 4 gray display
    free(BlackImage);
    Debug("4 gray display------------------------\r\n");
    Imagesize = ((EPD_1IN22_WIDTH % 4 == 0)? (EPD_1IN22_WIDTH / 4 ): (EPD_1IN22_WIDTH / 4 + 1)) * EPD_1IN22_HEIGHT;
    if((BlackImage = (UBYTE *)malloc(Imagesize)) == NULL) {
        Debug("Failed to apply for gray memory...\r\n");
        return -1;
    }

    EPD_1IN22_Init();
    Paint_NewImage(BlackImage, EPD_1IN22_WIDTH, EPD_1IN22_HEIGHT, 0, WHITE);
    Paint_SetScale(4);
    Paint_Clear(WHITE);

    Paint_DrawPoint(5, 80, GRAY4, DOT_PIXEL_1X1, DOT_STYLE_DFT);
    Paint_DrawPoint(5, 90, GRAY4, DOT_PIXEL_2X2, DOT_STYLE_DFT);
    Paint_DrawPoint(5, 100, GRAY4, DOT_PIXEL_3X3, DOT_STYLE_DFT);
    Paint_DrawLine(15, 70, 65, 120, GRAY4, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    Paint_DrawLine(65, 70, 15, 120, GRAY4, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    Paint_DrawRectangle(15, 70, 65, 120, GRAY4, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    Paint_DrawRectangle(70, 70, 120, 120, GRAY4, DOT_PIXEL_1X1, DRAW_FILL_FULL);
    Paint_DrawCircle(40, 95, 20, GRAY4, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    Paint_DrawCircle(95, 95, 20, GRAY2, DOT_PIXEL_1X1, DRAW_FILL_FULL);
    Paint_DrawLine(75, 95, 115, 95, GRAY4, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);
    Paint_DrawLine(95, 75, 95, 115, GRAY4, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);
    Paint_DrawString_EN(5, 0, "waveshare", &Font16, GRAY4, GRAY1);
    Paint_DrawString_EN(5, 20, "hello world", &Font12, GRAY3, GRAY1);
    Paint_DrawNum(5, 33, 123456789, &Font12, GRAY4, GRAY2);
    Paint_DrawNum(5, 50, 987654321, &Font16, GRAY1, GRAY4);
    Paint_DrawString_CN(120, 0, "你好abc", &Font12CN, GRAY4, GRAY1);
    Paint_DrawString_CN(120, 20, "你好abc", &Font12CN, GRAY3, GRAY2);
    Paint_DrawString_CN(120, 40, "你好abc", &Font12CN, GRAY2, GRAY3);
    Paint_DrawString_CN(120, 60, "你好abc", &Font12CN, GRAY1, GRAY4);
    Paint_DrawString_CN(5, 130, "微雪电子", &Font24CN, GRAY1, GRAY4);
    EPD_1IN22_Display_Gray4(BlackImage);
    DEV_Delay_ms(3000);
#endif

    Debug("Clear...\r\n");
	EPD_1IN22_Init();
    EPD_1IN22_Clear();
    DEV_Delay_ms(2000);
	
    Debug("Goto Sleep...\r\n");
    EPD_1IN22_Sleep();
    free(BlackImage);
    BlackImage = NULL;
    DEV_Delay_ms(2000);//important, at least 2s
	
    // close 5V
    Debug("close 5V, Module enters 0 power consumption ...\r\n");
    DEV_Module_Exit();
    return 0;
}

