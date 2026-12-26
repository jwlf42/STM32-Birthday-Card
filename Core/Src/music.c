/*
 * LED ausgabe Herz mit 16 LEDS gesteuert über 4 Transistoren (NPN)
 *
 * Autor: Joel Woelfel
 */

#include "main.h"
#include "music.h"
#include "led.h"

#define PAUSE 55
#define C4 262
#define D4 294
#define E4 330
#define F4 349
#define G4 392
#define A4 440
#define B4 494

#define C5 523
#define D5 587
#define E5 659
#define F5 698
#define G5 784
#define F_SHARP5 740
#define A5 880
#define B5 988
#define C6 1047
#define D6 1175


extern I2C_HandleTypeDef hi2c1;

extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

const note_t happyBirthday[HAPPY_BIRTHDAY_SONG_SIZE] =
{
    // Happy Birthday to you
    {G4, 300, 0b0001},
    {G4, 150, 0b0001},
    {A4, 450, 0b0010},
    {G4, 450, 0b0001},
    {C5, 450, 0b0100},
    {B4, 900, 0b1111},

    // Happy Birthday to you
    {G4, 300, 0b0001},
    {G4, 150, 0b0001},
    {A4, 450, 0b0010},
    {G4, 450, 0b0001},
    {D5, 450, 0b1000},
    {C5, 900, 0b1111},

    // Happy Birthday dear ...
    {G4, 300, 0b0001},
    {G4, 150, 0b0001},
    {G5, 450, 0b1000},
    {E5, 450, 0b0100},
    {C5, 450, 0b0010},
    {B4, 450, 0b0001},
    {A4, 900, 0b1111},

    // Happy Birthday to you
    {F5, 300, 0b1000},
    {F5, 150, 0b1000},
    {E5, 450, 0b0100},
    {C5, 450, 0b0010},
    {D5, 450, 0b0110},
    {C5, 900, 0b1111}
};

const note_t oTannenbaum[O_TANNENBAUM_SONG_SIZE] =
{
    {G4, 300, 0b0001}, {C5, 300, 0b0011}, {C5, 300, 0b0010},
    {C5, 600, 0b0011}, {D5, 300, 0b0110}, {E5, 300, 0b0100},
    {E5, 300, 0b1100}, {E5, 300, 0b1000}, {E5, 300, 0b1100},
    {F5, 300, 0b1110}, {G5, 600, 0b1111}, {G5, 300, 0b0111},
    {G5, 300, 0b1011}, {G5, 300, 0b1101}, {G5, 300, 0b1111},
    {A4, 300, 0b1000}, {B4, 300, 0b0100}, {C5, 300, 0b0010},
    {C5, 300, 0b0110}, {C5, 300, 0b0011}, {D5, 300, 0b0001},
    {E5, 600, 0b0011}, {D5, 300, 0b0111}, {C5, 600, 0b1111},
    {C5, 300, 0b1101}, {A4, 300, 0b1011}, {A4, 300, 0b0110},
    {B4, 300, 0b0011}, {C5, 1200, 0b1111}
};

const note_t jingleBells[JINGLE_BELLS_SONG_SIZE] =
{
    {E4, 300, 0b0001}, {E4, 300, 0b0010}, {E4, 600, 0b0100},
    {E4, 300, 0b1000}, {E4, 300, 0b0100}, {E4, 600, 0b0010},
    {E4, 300, 0b0001}, {G4, 300, 0b0010}, {C4, 450, 0b0100},
    {D4, 150, 0b1000}, {E4, 900, 0b1111},
    {F4, 300, 0b1000}, {F4, 300, 0b0100}, {F4, 300, 0b0010},
    {F4, 300, 0b0001}, {F4, 300, 0b1111},
    {E4, 300, 0b0011}, {E4, 300, 0b0110}, {E4, 150, 0b1100},
    {E4, 150, 0b1001}, {D4, 300, 0b1000}, {D4, 300, 0b0100},
    {E4, 300, 0b0010}, {D4, 600, 0b0001}, {G4, 600, 0b1111}
};

const note_t weWishYou[WE_WISH_YOU_SONG_SIZE] =
{
    {D5, 375, 0b0001}, {G5, 375, 0b0011}, {G5, 188, 0b0010},
    {A5, 188, 0b0110}, {G5, 188, 0b1100}, {F_SHARP5, 188, 0b1000},
    {E5, 375, 0b0100}, {E5, 375, 0b0010}, {E5, 375, 0b0001},
    {A5, 375, 0b0011}, {A5, 188, 0b0110}, {B5, 188, 0b1100},
    {A5, 188, 0b1000}, {G5, 188, 0b0100}, {F_SHARP5, 375, 0b0010},
    {D5, 375, 0b0001}, {D5, 375, 0b0011}, {B5, 375, 0b0110},
    {B5, 188, 0b1100}, {C6, 188, 0b1000}, {B5, 188, 0b0100},
    {A5, 188, 0b0010}, {G5, 375, 0b0001}, {E5, 375, 0b0011},
    {D5, 188, 0b0110}, {D5, 188, 0b1100}, {E5, 375, 0b1000},
    {A5, 375, 0b0100}, {F_SHARP5, 375, 0b0010}, {G5, 1125, 0b1111}
};

const note_t amazingGrace[AMAZING_GRACE_SONG_SIZE] =
{
    {D5, 667, 0b0001}, {G5, 1333, 0b0010}, {B5, 333, 0b0100},
    {G5, 333, 0b0010}, {B5, 1333, 0b0100}, {A5, 667, 0b1000},
    {G5, 1333, 0b1111}, {E5, 667, 0b0100}, {D5, 1333, 0b0010},
    {D5, 667, 0b0001}, {G5, 1333, 0b0010}, {B5, 333, 0b0100},
    {G5, 333, 0b0010}, {B5, 1333, 0b0100}, {A5, 667, 0b1000},
    {D6, 2000, 0b1111}
};

void buzzer_set_frequency(uint16_t freq)
{

    if(freq == 0)
    {
        __HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,0);
        return;
    }


    uint32_t arr = 1000000 / freq - 1;


    __HAL_TIM_SET_AUTORELOAD(&htim4,arr);


    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 50);
}


uint8_t play_song(const note_t *song, uint8_t song_size, uint8_t reps, uint8_t *reset)
{
	static uint32_t note_timer=0;
	static uint8_t count=0, j=0;

	if(*reset)
	{
		count=0;
		j=0;
		note_timer=0;
		*reset=0;
	}

    if(HAL_GetTick()>=note_timer)
    {
        if(j>=song_size)
    	{
    		j=0;
    		count++;
    	}
        
    	if(reps<=count)
    	{
    		return 1;
    	}

        buzzer_set_frequency(song[j].frequency);
        song_led(song[j].led);
        note_timer=HAL_GetTick()+song[j].duration+PAUSE;

    	j++;
    }

    if(HAL_GetTick()>=note_timer-PAUSE)
    	buzzer_set_frequency(0);

    return 0;
}
