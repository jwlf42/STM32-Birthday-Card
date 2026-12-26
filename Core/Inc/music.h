#ifndef MUSIC_H
#define MUSIC_H



typedef struct {
    uint16_t frequency;
    uint16_t duration;
    uint8_t led;
} note_t;

#define HAPPY_BIRTHDAY_SONG_SIZE 25
#define O_TANNENBAUM_SONG_SIZE 29
#define JINGLE_BELLS_SONG_SIZE 25
#define WE_WISH_YOU_SONG_SIZE 30
#define AMAZING_GRACE_SONG_SIZE 16

void buzzer_set_frequency(uint16_t freq);
uint8_t play_song(const note_t *song, uint8_t song_size, uint8_t reps, uint8_t *reset);

extern const note_t happyBirthday[HAPPY_BIRTHDAY_SONG_SIZE];
extern const note_t oTannenbaum[O_TANNENBAUM_SONG_SIZE];
extern const note_t jingleBells[JINGLE_BELLS_SONG_SIZE];
extern const note_t weWishYou[WE_WISH_YOU_SONG_SIZE];
extern const note_t amazingGrace[AMAZING_GRACE_SONG_SIZE];

#endif
