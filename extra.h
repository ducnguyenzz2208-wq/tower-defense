#ifndef EXTRA_H
#define EXTRA_H

#include "core.h"
#include <stdbool.h>

// Mức độ khó của AI
typedef enum { DIFF_EASY, DIFF_MEDIUM, DIFF_HARD } Difficulty;

// Cấu trúc Boss xuất hiện ở mỗi mốc 80% thời đại
typedef struct {
  bool active;
  float hp;
  float max_hp;
  float damage;
  float speed;
  Era era;
} Boss;

// Kỹ năng đặc biệt của người chơi (dùng phím Space)
typedef struct {
  float cooldown;
  float cooldown_max;
} Ability;

// Khai báo các hàm chức năng nâng cao (thời đại, boss, kỹ năng)
void check_era_up(Base *base, Era *era);
void apply_era(Era era);
void trigger_era_transition(Era era);

void spawn_boss(Era era);
void check_boss_wave(Base *player, Era era);
void update_boss(Unit *units, int count);

bool use_special_ability(Unit *enemies, int count, Ability *ab);
void update_ability_cooldown(Ability *ab);

void set_difficulty(Difficulty d);
int get_unit_cost(UnitType type, Era era);

#endif // EXTRA_H
