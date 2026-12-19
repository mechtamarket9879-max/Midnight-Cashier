#ifndef MC_GAME_H
#define MC_GAME_H
#include <stdint.h>
#include <stdbool.h>
#define W 1280
#define H 720
enum { NAV_L, NAV_R, NAV_U, NAV_D, ACT };
typedef struct {
    bool key[2][5];
    bool esc, reset, mute, help;
} Input;
typedef struct {
    float x, y, cycle, faceTime;
    int dir;
    bool moving;
} Player;
typedef struct {
    Player p[2];
    Input prev;
    float time, age, error;
    bool locked[2], paused, muted, redact;
    int index[2], tries;
    unsigned seed;
} Scene;
extern Scene g;
extern uint32_t pixels[W * H];
void init(unsigned seed);
void render(void);
void step(Input k, float dt);
void mix_audio(int16_t *samples, int n);
#endif
