#ifndef RENDER_H
#define RENDER_H

#include "core.h"
#include "extra.h"

// Khai báo các hàm vẽ đồ họa lên màn hình
void render_background(Era era);
void render_units(Unit *units, int count);
void render_bases(Base *bases);
void render_turrets(Turret *turrets, int count);
void render_ui(Base *player, Era era, float ability_cooldown);
void render_shop(Era era, float gold);
void render_menu();
void render_gameover(bool win);
void render_era_banner(Era era, float timer);

#endif // RENDER_H
