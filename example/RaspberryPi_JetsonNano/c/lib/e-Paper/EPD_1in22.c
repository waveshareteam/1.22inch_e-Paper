/*****************************************************************************
* | File      	:  	EPD_1in22.c
* | Author      :   Waveshare team
* | Function    :   1.22inch e-paper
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
#include "EPD_1in22.h"
#include "Debug.h"
#include <time.h> 

/******************************************************************************
function :	Software reset
parameter:
******************************************************************************/
static void EPD_1IN22_Reset(void)
{
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(20);
    DEV_Digital_Write(EPD_RST_PIN, 0);
    DEV_Delay_ms(10);
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(20);
}

/******************************************************************************
function :	send command
parameter:
     Reg : Command register
******************************************************************************/
static void EPD_1IN22_SendCommand(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_Digital_Write(EPD_CS_PIN, 0);
    DEV_SPI_WriteByte(Reg);
    DEV_Digital_Write(EPD_CS_PIN, 1);
}

/******************************************************************************
function :	send data
parameter:
    Data : Write data
******************************************************************************/
static void EPD_1IN22_SendData(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_Digital_Write(EPD_CS_PIN, 0);
    DEV_SPI_WriteByte(Data);
    DEV_Digital_Write(EPD_CS_PIN, 1);
}

/******************************************************************************
function :	Wait until the busy_pin goes LOW
parameter:
******************************************************************************/
void EPD_1IN22_ReadBusy(void)
{
    Debug("e-Paper busy\r\n");
    // DEV_Delay_ms(1000);
	while(1)
	{	 //=1 BUSY
		if(DEV_Digital_Read(EPD_BUSY_PIN)==0) 
			break;
		DEV_Delay_ms(10);
	}
	DEV_Delay_ms(10);
    Debug("e-Paper busy release\r\n");
}

/******************************************************************************
function :	Setting the display window
parameter:
	Xstart : X-axis starting position
	Ystart : Y-axis starting position
	Xend : End position of X-axis
	Yend : End position of Y-axis
******************************************************************************/
static void EPD_1IN22_SetWindows(UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend)
{
    EPD_1IN22_SendCommand(0x44); // SET_RAM_X_ADDRESS_START_END_POSITION
    EPD_1IN22_SendData((Xstart>>3) & 0xFF);
    EPD_1IN22_SendData((Xend>>3) & 0xFF);
	
    EPD_1IN22_SendCommand(0x45); // SET_RAM_Y_ADDRESS_START_END_POSITION
    EPD_1IN22_SendData(Ystart & 0xFF);
    EPD_1IN22_SendData((Ystart >> 8) & 0xFF);
    EPD_1IN22_SendData(Yend & 0xFF);
    EPD_1IN22_SendData((Yend >> 8) & 0xFF);
}

/******************************************************************************
function :	Set Cursor
parameter:
	Xstart : X-axis starting position
	Ystart : Y-axis starting position
******************************************************************************/
static void EPD_1IN22_SetCursor(UWORD Xstart, UWORD Ystart)
{
    EPD_1IN22_SendCommand(0x4E); // SET_RAM_X_ADDRESS_COUNTER
    EPD_1IN22_SendData(Xstart & 0xFF);

    EPD_1IN22_SendCommand(0x4F); // SET_RAM_Y_ADDRESS_COUNTER
    EPD_1IN22_SendData(Ystart & 0xFF);
    EPD_1IN22_SendData((Ystart >> 8) & 0xFF);
}

/******************************************************************************
function :	Turn On Display
parameter:
******************************************************************************/
static void EPD_1IN22_TurnOnDisplay(void)
{
	EPD_1IN22_SendCommand(0x22); // Display Update Control
	EPD_1IN22_SendData(0xf7);
	EPD_1IN22_SendCommand(0x20); // Activate Display Update Sequence
	EPD_1IN22_ReadBusy();
}

static void EPD_1IN22_TurnOnDisplay_Fast(void)
{
	EPD_1IN22_SendCommand(0x1A); // Write to temperature register
	EPD_1IN22_SendData(0x6A);
	EPD_1IN22_SendCommand(0x22); // Display Update Control
	EPD_1IN22_SendData(0xD7);
	EPD_1IN22_SendCommand(0x20); // Activate Display Update Sequence
	EPD_1IN22_ReadBusy();
}

static void EPD_1IN22_TurnOnDisplay_Gray4(void)
{
	EPD_1IN22_SendCommand(0x1A); // Write to temperature register
	EPD_1IN22_SendData(0x5A);
	EPD_1IN22_SendCommand(0x22); // Display Update Control
	EPD_1IN22_SendData(0xD7);
	EPD_1IN22_SendCommand(0x20); // Activate Display Update Sequence
	EPD_1IN22_ReadBusy();
}

static void EPD_1IN22_TurnOnDisplay_Partial(void)
{
	EPD_1IN22_SendCommand(0x22); // Display Update Control
	EPD_1IN22_SendData(0xff);	// fast:0x0c, quality:0x0f, 0xcf
	EPD_1IN22_SendCommand(0x20); // Activate Display Update Sequence
	EPD_1IN22_ReadBusy();
}

/******************************************************************************
function :	Initialize the e-Paper register
parameter:
******************************************************************************/
void EPD_1IN22_Init(void)
{
	EPD_1IN22_Reset();

	EPD_1IN22_ReadBusy();   
	EPD_1IN22_SendCommand(0x12);  //SWRESET
	EPD_1IN22_ReadBusy();   
		
	EPD_1IN22_SendCommand(0x01); //Driver output control      
	EPD_1IN22_SendData((EPD_1IN22_HEIGHT-1)%256);
	EPD_1IN22_SendData((EPD_1IN22_HEIGHT-1)/256);
	EPD_1IN22_SendData(0x00);

	EPD_1IN22_SendCommand(0x11); //data entry mode       
	EPD_1IN22_SendData(0x03);

	EPD_1IN22_SetWindows(0, 0, EPD_1IN22_WIDTH-1, EPD_1IN22_HEIGHT-1);
	EPD_1IN22_SetCursor(0, 0);

	EPD_1IN22_SendCommand(0x3C); //BorderWavefrom
	EPD_1IN22_SendData(0x05);	
		
	EPD_1IN22_SendCommand(0x21); //  Display update control
	EPD_1IN22_SendData(0x00);		
	EPD_1IN22_SendData(0x80);	
		
	EPD_1IN22_SendCommand(0x18); //Read built-in temperature sensor
	EPD_1IN22_SendData(0x80);	
	EPD_1IN22_ReadBusy();  
}

// It only blinks once, but the refresh time is longer than blinking multiple times
void EPD_1IN22_Init_Fast(void)
{
	EPD_1IN22_Reset();

	EPD_1IN22_SendCommand(0x12);  //SWRESET
	EPD_1IN22_ReadBusy();   

	EPD_1IN22_SendCommand(0x18); //Read built-in temperature sensor
	EPD_1IN22_SendData(0x80);

	EPD_1IN22_SendCommand(0x11); //data entry mode       
	EPD_1IN22_SendData(0x03);

	EPD_1IN22_SetWindows(0, 0, EPD_1IN22_WIDTH-1, EPD_1IN22_HEIGHT-1);
	EPD_1IN22_SetCursor(0, 0);	
		
	EPD_1IN22_SendCommand(0x22); // Load temperature value
	EPD_1IN22_SendData(0xB1);		
	EPD_1IN22_SendCommand(0x20);	
	EPD_1IN22_ReadBusy();   

	EPD_1IN22_SendCommand(0x1A); // Write to temperature register
	EPD_1IN22_SendData(0x64);		
	EPD_1IN22_SendData(0x00);	
					
	EPD_1IN22_SendCommand(0x22); // Load temperature value
	EPD_1IN22_SendData(0x91);		
	EPD_1IN22_SendCommand(0x20);	
	EPD_1IN22_ReadBusy();   
}

void EPD_1IN22_Init_partial(void)
{
	EPD_1IN22_Reset();
	EPD_1IN22_ReadBusy();   

	// EPD_1IN22_SendCommand(0x12);  //SWRESET
	// EPD_1IN22_ReadBusy()

	EPD_1IN22_SendCommand(0x3C);  // border folating
	EPD_1IN22_SendData(0x80);	
}

/******************************************************************************
function :	Clear screen
parameter:
******************************************************************************/
void EPD_1IN22_Clear(void)
{
	UWORD Width, Height;
    Width = (EPD_1IN22_WIDTH % 8 == 0)? (EPD_1IN22_WIDTH / 8 ): (EPD_1IN22_WIDTH / 8 + 1);
    Height = EPD_1IN22_HEIGHT;
	
    EPD_1IN22_SendCommand(0x24);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(0XFF);
        }
    }	

    EPD_1IN22_SendCommand(0x26);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(0XFF);
        }
    }	

	EPD_1IN22_TurnOnDisplay();
}

void EPD_1IN22_Clear_Base(void)
{
	UWORD Width, Height;
    Width = (EPD_1IN22_WIDTH % 8 == 0)? (EPD_1IN22_WIDTH / 8 ): (EPD_1IN22_WIDTH / 8 + 1);
    Height = EPD_1IN22_HEIGHT;
	
    EPD_1IN22_SendCommand(0x24);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(0XFF);
        }
    }

    EPD_1IN22_SendCommand(0x26);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(0XFF);
        }
    }	

	EPD_1IN22_TurnOnDisplay();
}

void EPD_1IN22_Clear_Black(void)
{
	UWORD Width, Height;
    Width = (EPD_1IN22_WIDTH % 8 == 0)? (EPD_1IN22_WIDTH / 8 ): (EPD_1IN22_WIDTH / 8 + 1);
    Height = EPD_1IN22_HEIGHT;
	
    EPD_1IN22_SendCommand(0x24);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(0X00);
        }
    }	

    EPD_1IN22_SendCommand(0x26);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(0X00);
        }
    }

	EPD_1IN22_TurnOnDisplay();
}

/******************************************************************************
function :	Sends the image buffer in RAM to e-Paper and displays
parameter:
	Image : Image data
******************************************************************************/
void EPD_1IN22_Display(const UBYTE *Image)
{
	UWORD Width, Height;
    Width = (EPD_1IN22_WIDTH % 8 == 0)? (EPD_1IN22_WIDTH / 8 ): (EPD_1IN22_WIDTH / 8 + 1);
    Height = EPD_1IN22_HEIGHT;
	
    EPD_1IN22_SendCommand(0x24);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(Image[i + j * Width]);
        }
    }	
	
	EPD_1IN22_TurnOnDisplay();	
}

void EPD_1IN22_Display_Fast(const UBYTE *Image)
{
	UWORD Width, Height;
    Width = (EPD_1IN22_WIDTH % 8 == 0)? (EPD_1IN22_WIDTH / 8 ): (EPD_1IN22_WIDTH / 8 + 1);
    Height = EPD_1IN22_HEIGHT;
	
    EPD_1IN22_SendCommand(0x24);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
            EPD_1IN22_SendData(Image[i + j * Width]);
        }
    }	
	
	EPD_1IN22_TurnOnDisplay_Fast();	
}

void EPD_1IN22_Display_Gray4(const UBYTE *Image)
{
	UWORD Width, Height;
    Width = (EPD_1IN22_WIDTH % 4 == 0)? (EPD_1IN22_WIDTH / 4 ): (EPD_1IN22_WIDTH / 4 + 1);
    Height = EPD_1IN22_HEIGHT;

	EPD_1IN22_SendCommand(0x24);
	for (UWORD y = 0; y < Height; y++) {
		UBYTE DTM1 = 0;
		for (UWORD x = 0; x < EPD_1IN22_WIDTH; x++) {
			UBYTE Data = Image[x / 4 + y * Width];
			UBYTE Gray = (Data >> (6 - (x % 4) * 2)) & 0x03;
			if ((Gray & 0x01) == 0) {
				DTM1 |= 0x80 >> (x % 8);
			}
			if ((x % 8) == 7) {
				EPD_1IN22_SendData(DTM1);
				DTM1 = 0;
			}
		}
	}

	EPD_1IN22_SendCommand(0x26);
	for (UWORD y = 0; y < Height; y++) {
		UBYTE DTM2 = 0;
		for (UWORD x = 0; x < EPD_1IN22_WIDTH; x++) {
			UBYTE Data = Image[x / 4 + y * Width];
			UBYTE Gray = (Data >> (6 - (x % 4) * 2)) & 0x03;
			if ((Gray & 0x02) == 0) {
				DTM2 |= 0x80 >> (x % 8);
			}
			if ((x % 8) == 7) {
				EPD_1IN22_SendData(DTM2);
				DTM2 = 0;
			}
		}
	}

	EPD_1IN22_TurnOnDisplay_Gray4();
}


/******************************************************************************
function :	Refresh a base image
parameter:
	Image : Image data	
******************************************************************************/
void EPD_1IN22_Display_Base(const UBYTE *Image)
{  
	UWORD Width, Height;
    Width = (EPD_1IN22_WIDTH % 8 == 0)? (EPD_1IN22_WIDTH / 8 ): (EPD_1IN22_WIDTH / 8 + 1);
    Height = EPD_1IN22_HEIGHT;
	
	EPD_1IN22_SendCommand(0x24);   //Write Black and White image to RAM
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {        
			EPD_1IN22_SendData(Image[i + j * Width]);
		}
	}
	EPD_1IN22_SendCommand(0x26);   //Write Black and White image to RAM
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width; i++) {
			EPD_1IN22_SendData(Image[i + j * Width]);
		}
	}
	EPD_1IN22_TurnOnDisplay();	
}

/******************************************************************************
function :	Sends the image buffer in RAM to e-Paper and partial refresh
parameter:
	Image : Image data
******************************************************************************/
void EPD_1IN22b_Display_Partial(const UBYTE *Image, UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend)
{
    UWORD i, Width;
    Width = Xend -  Xstart;
    Width = Width % 8 == 0 ? Width / 8 : Width / 8 + 1;
	if((Xstart % 8 + Xend % 8 == 8 && Xstart % 8 > Xend % 8) || Xstart % 8 + Xend % 8 == 0 || (Xend - Xstart)%8 == 0)
    {
        Xstart = Xstart / 8 ;
        Xend = Xend / 8;
    }
    else if(((Xstart % 8) < 4) && ((Xend % 8) < 4))
    {
        Xstart = Xstart / 8 ;
        Xend = Xend % 8 == 0 ? Xend / 8 : Xend / 8 + 1;
    } else {
        Xstart = Xstart / 8 ;
        Xend = Xend / 8;
    }
    
	// Width = Xend -  Xstart;
	UWORD IMAGE_COUNTER = Width * (Yend-Ystart);

    if((Xend -  Xstart) != Width)
        Xend = Xstart + Width;

    Xend -= 1;
	Yend -= 1;	

	//Reset
    EPD_1IN22_Reset();

	EPD_1IN22_SendCommand(0x3C); //BorderWavefrom
	EPD_1IN22_SendData(0x80);	

	EPD_1IN22_SendCommand(0x44);
    EPD_1IN22_SendData(Xstart);
    EPD_1IN22_SendData(Xend);
	
    EPD_1IN22_SendCommand(0x45);
    EPD_1IN22_SendData(Ystart & 0xFF);
    EPD_1IN22_SendData((Ystart >> 8) & 0xFF);
    EPD_1IN22_SendData(Yend & 0xFF);
    EPD_1IN22_SendData((Yend >> 8) & 0xFF);


    EPD_1IN22_SendCommand(0x4E); 
    EPD_1IN22_SendData(Xstart);
	
    EPD_1IN22_SendCommand(0x4F);
    EPD_1IN22_SendData(Ystart & 0xFF);
    EPD_1IN22_SendData((Ystart >> 8) & 0xFF);

	EPD_1IN22_SendCommand(0x24);   //Write Black and White image to RAM
    for (i = 0; i < IMAGE_COUNTER; i++) {
	    EPD_1IN22_SendData(Image[i]);
	}

	EPD_1IN22_TurnOnDisplay_Partial();
}

/******************************************************************************
function :	Enter sleep mode
parameter:
******************************************************************************/
void EPD_1IN22_Sleep(void)
{
	EPD_1IN22_SendCommand(0x10); //enter deep sleep
	EPD_1IN22_SendData(0x01); 
	DEV_Delay_ms(100);
}
