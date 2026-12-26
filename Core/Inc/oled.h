/*
 * oled.h
 *
 *  Created on: 25.10.2026
 *      Author: joelw
 */

#ifndef INC_OLED_H_
#define INC_OLED_H_

#include "fonts.h"

typedef struct{
	uint16_t ms;
	uint16_t s;
	uint16_t m;
	uint16_t h;
}zeit_t;


typedef struct{
	uint8_t x;
	uint8_t y;
}coordinates_t;

typedef struct{
	char *text;
	coordinates_t pos;
	FontDef_t *Font;

}oled_line_t;

typedef struct{
	oled_line_t *line;
	uint32_t delay;
}oled_screen_t;

typedef struct{
	const unsigned char *bitmap;
	uint32_t duration_ms;
}oled_image_t;

#define BIRTHDAY_IMAGE_COUNT 2U
#define CHRISTMAS_IMAGE_COUNT 5U
#define CHRISTMAS_IMAGE_COUNT_2 3U

void ShowTime(RTC_TimeTypeDef sTime);
uint8_t ShowText(oled_screen_t *liste, uint8_t list_size, uint8_t *reset);
uint8_t countdown(uint8_t number, uint8_t *reset);
uint8_t show_images(const oled_image_t *images, uint8_t image_count, uint8_t *reset);

extern const unsigned char  image_1[];
extern const unsigned char  image_2[];
extern const unsigned char  Merry_Christmas[];
extern const unsigned char  Frankfurt[];
extern const oled_image_t birthday_images[BIRTHDAY_IMAGE_COUNT];
extern const oled_image_t christmas_images[CHRISTMAS_IMAGE_COUNT];
extern const oled_image_t christmas_images_2[CHRISTMAS_IMAGE_COUNT_2];

extern oled_line_t screen_1[];
extern oled_line_t screen_2[];
extern oled_line_t screen_3[];
extern oled_line_t screen_4[];

extern oled_screen_t birthday_screens[];


#endif /* INC_OLED_H_ */
