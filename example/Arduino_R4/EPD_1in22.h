/*****************************************************************************
* | File      	:   EPD_1in22.h
* | Author      :   Waveshare team
* | Function    :   1.22inch e-paper
* | Info        :
*----------------
* |	This version:   V1.0
* | Date        :   2026-07-20
* | Info        :
* -----------------------------------------------------------------------------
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
#ifndef __EPD_1IN22_H_
#define __EPD_1IN22_H_

#include "DEV_Config.h"


// Display resolution
#define EPD_1IN22_WIDTH       192
#define EPD_1IN22_HEIGHT      176

void EPD_1IN22_Init(void);
void EPD_1IN22_Init_Fast(void);
void EPD_1IN22_Init_partial(void);
void EPD_1IN22_Clear(void);
void EPD_1IN22_Clear_Base(void);
void EPD_1IN22_Clear_Black(void);
void EPD_1IN22_Display(const UBYTE *Image);
void EPD_1IN22_Display_Fast(const UBYTE *Image);
void EPD_1IN22_Display_Gray4(const UBYTE *Image);
void EPD_1IN22_Display_Base(const UBYTE *Image);
void EPD_1IN22b_Display_Partial(const UBYTE *Image, UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend);
void EPD_1IN22_Sleep(void);


#endif
