#include "sound.h"

#ifdef _WIN32
#include <windows.h>

void play_sound_attack() {
    Beep(900, 60);
    Beep(1100, 50);
}

void play_sound_damage() {
    Beep(250, 120);
    Beep(200, 100);
}

void play_sound_item() {
    Beep(1000, 60);
    Beep(1300, 80);
}

void play_sound_levelup() {
    Beep(523, 100);
    Beep(659, 100);
    Beep(784, 150);
}

void play_sound_flee() {
    Beep(500, 60);
    Beep(350, 100);
}

void play_sound_victory() {
    Beep(523, 150);
    Beep(659, 150);
    Beep(784, 150);
    Beep(1047, 400);
}

void play_sound_gameover() {
    Beep(300, 200);
    Beep(250, 200);
    Beep(200, 500);
}

#else

void play_sound_victory() {}
void play_sound_gameover() {}

void play_sound_attack() {}
void play_sound_damage() {}
void play_sound_item() {}
void play_sound_levelup() {}
void play_sound_flee() {}

#endif
