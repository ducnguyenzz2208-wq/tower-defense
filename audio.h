#ifndef AUDIO_H
#define AUDIO_H

// Khai báo các hàm xử lý âm thanh (Nhạc nền và Hiệu ứng âm thanh)
void init_audio();
void update_audio();

// Hiệu ứng âm thanh (SFX)
void play_sfx_shoot();
void play_sfx_spawn();
void play_sfx_death();
void play_sfx_buy();
void play_sfx_era_up();
void play_sfx_boss();
void play_sfx_win();
void play_sfx_lose();

// Quản lý nhạc nền (BGM) và hệ thống
void change_bgm(int era);
void set_volume(float master);
void unload_audio();

#endif // AUDIO_H
