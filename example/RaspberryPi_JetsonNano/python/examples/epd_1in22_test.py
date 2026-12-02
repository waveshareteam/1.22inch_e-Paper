#!/usr/bin/python
# -*- coding:utf-8 -*-
import sys
import os
picdir = os.path.join(os.path.dirname(os.path.dirname(os.path.realpath(__file__))), 'pic')
libdir = os.path.join(os.path.dirname(os.path.dirname(os.path.realpath(__file__))), 'lib')
if os.path.exists(libdir):
    sys.path.append(libdir)

import logging
from waveshare_epd import epd1in22
import time
from PIL import Image,ImageDraw,ImageFont
import traceback

logging.basicConfig(level=logging.DEBUG)

try:
    logging.info("epd1in22 Demo")

    epd = epd1in22.EPD()   
    logging.info("init and Clear")
    epd.init()
    epd.Clear()
    time.sleep(2)
    font24 = ImageFont.truetype(os.path.join(picdir, 'Font.ttc'), 24)
    font18 = ImageFont.truetype(os.path.join(picdir, 'Font.ttc'), 18)
    font20 = ImageFont.truetype(os.path.join(picdir, 'Font.ttc'), 20)

    # read bmp file 
    logging.info("read bmp file")
    epd.init_Fast()
    Himage = Image.open(os.path.join(picdir, '1in22.bmp'))
    epd.display_Fast(epd.getbuffer(Himage))
    time.sleep(2)

    # Drawing on the Horizontal image
    logging.info("Drawing on the Horizontal image...")
    epd.init()
    Himage = Image.new('1', (epd.width, epd.height), 255)  # 255: clear the frame
    draw = ImageDraw.Draw(Himage)
    draw.text((10, 0), 'hello world', font = font20, fill = 0)
    draw.text((10, 25), '1.22inch e-Paper', font = font20, fill = 0)
    draw.text((5, 100), u'微雪电子', font = font24, fill = 0)    
    draw.line((20, 50, 60, 90), fill = 0)
    draw.line((60, 50, 20, 90), fill = 0)
    draw.rectangle((20, 50, 60, 90), outline = 0)
    draw.line((105, 50, 105, 90), fill = 0)
    draw.line((85, 70, 125, 70), fill = 0)
    draw.arc((85, 50, 125, 90), 0, 360, fill = 0)
    epd.display_Base(epd.getbuffer(Himage))
    time.sleep(2)

    
    logging.info("show time")
    PartialImage = Image.new('1', (112, 30), 255)
    partial_draw = ImageDraw.Draw(PartialImage)
    num = 0
    while (True):
        partial_draw.rectangle((0, 0, 112, 30), fill = 255)
        partial_draw.text((2, 0), time.strftime('%H:%M:%S'), font = font24, fill = 0)
        epd.display_Partial(epd.getbuffer(PartialImage), 8, 130, 120, 160)
        num = num + 1
        if(num == 10):
            break
    time.sleep(2)

    logging.info("4 gray display")
    epd.init()
    GrayImage = Image.new('L', (epd.width, epd.height), 0)  # 255: clear the frame
    gray_draw = ImageDraw.Draw(GrayImage)
    gray_draw.text((5, 0), 'waveshare', font = font18, fill = epd.GRAY1)
    gray_draw.text((5, 22), 'hello world', font = font18, fill = epd.GRAY2)
    gray_draw.text((5, 48), '123456789', font = font18, fill = epd.GRAY3)
    gray_draw.text((120, 0), u'你好abc', font = font18, fill = epd.GRAY1)
    gray_draw.text((120, 24), u'你好abc', font = font18, fill = epd.GRAY2)
    gray_draw.text((120, 48), u'你好abc', font = font18, fill = epd.GRAY3)
    gray_draw.text((5, 130), u'微雪电子', font = font24, fill = epd.GRAY1)
    gray_draw.line((15, 70, 65, 120), fill = epd.GRAY1)
    gray_draw.line((65, 70, 15, 120), fill = epd.GRAY2)
    gray_draw.rectangle((15, 70, 65, 120), outline = epd.GRAY1)
    gray_draw.rectangle((70, 70, 120, 120), fill = epd.GRAY2)
    gray_draw.ellipse((20, 75, 60, 115), outline = epd.GRAY1)
    gray_draw.ellipse((75, 75, 115, 115), fill = epd.GRAY3)
    epd.display_Gray4(epd.getbuffer_4Gray(GrayImage))
    time.sleep(3)
    
    logging.info("Clear...")
    epd.init()
    epd.Clear()
    time.sleep(2)
    
    logging.info("Goto Sleep...")
    epd.sleep()
    
    logging.info("close 5V, Module enters 0 power consumption ...")
    epd.EPD_END()
        
except IOError as e:
    logging.info(e)
    
except KeyboardInterrupt:    
    logging.info("ctrl + c:")
    epd1in22.epdconfig.module_exit(cleanup=True)
    exit()
