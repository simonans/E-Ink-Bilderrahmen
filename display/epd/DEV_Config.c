/*****************************************************************************
* | File      	:   DEV_Config.c
* | Author      :   Waveshare team
* | Function    :   Hardware underlying interface
* | Info        :
*----------------
* |	This version:   V3.0
* | Date        :   2019-07-31
* | Info        :   
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of theex Software, and to permit persons to  whom the Software is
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
#include "DEV_Config.h"
#include "hardware/gpio.h"
#include "hardware/spi.h"
#include <hardware/structs/io_bank0.h>
#include <pico/time.h>

#if USE_LGPIO_LIB
int GPIO_Handle;
int SPI_Handle;
#endif

/**
 * GPIO
**/
int EPD_RST_PIN;
int EPD_DC_PIN;
int EPD_CS_PIN;
int EPD_BUSY_PIN;
int EPD_PWR_PIN;
int EPD_MOSI_PIN;
int EPD_SCLK_PIN;

/**
 * GPIO read and write
**/
void DEV_Digital_Write(UWORD Pin, UBYTE Value)
{
	gpio_put(Pin, (bool)Value);
}

UBYTE DEV_Digital_Read(UWORD Pin)
{
	UBYTE Read_value = 0;
	Read_value = gpio_get(Pin);
	return Read_value;
}

/**
 * SPI
**/
void DEV_SPI_WriteByte(uint8_t Value)
{
	spi_write_blocking(spi0, &Value, 1);
}

void DEV_SPI_Write_nByte(uint8_t *pData, uint32_t Len)
{
	spi_write_blocking(spi0, pData, Len);
}

void DEV_Delay_ms(UDOUBLE xms)
{
	sleep_ms((uint32_t)xms);
}
/*
/*
 * GPIO Mode
**/
void DEV_GPIO_Mode(UWORD Pin, UWORD Mode)
{
	gpio_init(Pin);
	gpio_set_dir(Pin, (bool)Mode);
}

void DEV_GPIO_Init(void)
{
	EPD_RST_PIN     = 13;
	EPD_DC_PIN      = 12;
	EPD_CS_PIN      = 17;
    EPD_PWR_PIN     = 15;
	EPD_BUSY_PIN    = 14;
    EPD_MOSI_PIN    = 19;
	EPD_SCLK_PIN    = 18;

    DEV_GPIO_Mode(EPD_BUSY_PIN, GPIO_IN);
	DEV_GPIO_Mode(EPD_RST_PIN, GPIO_OUT);
	DEV_GPIO_Mode(EPD_DC_PIN, GPIO_OUT);
	DEV_GPIO_Mode(EPD_CS_PIN, GPIO_OUT);
    DEV_GPIO_Mode(EPD_PWR_PIN, GPIO_OUT);

	DEV_Digital_Write(EPD_CS_PIN, 1);
    DEV_Digital_Write(EPD_PWR_PIN, 1);
	DEV_Digital_Write(5, 1);
    
}


/******************************************************************************
function:	Module Initialize, the library and initialize the pins, SPI protocol
parameter:
Info:
******************************************************************************/
UBYTE DEV_Module_Init(void)
{
    DEV_GPIO_Init();
	
	//sdio_init_all();

	//1 MHz
	spi_init(spi0, 1000 * 1000);
	gpio_set_function(EPD_SCLK_PIN, GPIO_FUNC_SPI);
	gpio_set_function(EPD_MOSI_PIN, GPIO_FUNC_SPI);

	return 0;
}

/******************************************************************************
function:	Module exits, closes SPI and BCM2835 library
parameter:
Info:
******************************************************************************/
void DEV_Module_Exit(void)
{
	DEV_Digital_Write(EPD_CS_PIN, LOW);
    DEV_Digital_Write(EPD_PWR_PIN, LOW);
	DEV_Digital_Write(EPD_DC_PIN, LOW);
	DEV_Digital_Write(EPD_RST_PIN, LOW);

	spi_deinit(spi0);
}
