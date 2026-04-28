#include "extra.h"
#include "audio.h"
#include "raylib.h"

static int era_xp_required[] = {500, 1500, 3000, 99999};

void check_era_up(Base *base, Era *era) {
    if (*era >= ERA_FUTURE) return;
    if (base->xp >= era_xp_required[*era]) {
        base->xp = 0;
        (*era)++;
        apply_era(*era);
        play_sfx_era_up();
    }
}

void apply_era(Era era) { change_bgm(era); }
void trigger_era_transition(Era era) {}
void spawn_boss(Era era) {}
void check_boss_wave(Base *player, Era era) {}
void update_boss(Unit *units, int count) {}

bool use_special_ability(Unit *enemies, int count, Ability *ab) {
    if (ab->cooldown > 0) return false;
    for (int i = 0; i < count; i++) {
        if (!enemies[i].active || enemies[i].team != TEAM_ENEMY) continue;
        enemies[i].hp -= 300;
        if (enemies[i].hp <= 0) enemies[i].active = false;
    }
    ab->cooldown = ab->cooldown_max;
    return true;
}

void update_ability_cooldown(Ability *ab) {
    if (ab->cooldown > 0) {
        ab->cooldown -= GetFrameTime();
        if (ab->cooldown < 0) ab->cooldown = 0;
    }
}

void set_difficulty(Difficulty d) {}

int get_unit_cost(UnitType type, Era era) {
    int costs[4][3] = {{50,150,80},{120,100,200},{150,350,300},{300,350,600}};
    return costs[era][type];
}