//
// Created by simon on 03.01.26.
//

#ifndef TESTPICO_IMAGE_CONSTANTS_H
#define TESTPICO_IMAGE_CONSTANTS_H

#include "DEV_Config.h"
#include "stdbool.h"

#define LED_PIN 16
#define GREY_SCALE_PIXEL 96000
#define BLACK_WHITE_PIXEL 48000

typedef enum {
    Black_White = 0,
    Grey_Scale
} E_Image_Variant ;


typedef struct{
    UBYTE data[GREY_SCALE_PIXEL];
    bool new_image;
    E_Image_Variant variant;
} Image;


#endif //TESTPICO_IMAGE_CONSTANTS_H