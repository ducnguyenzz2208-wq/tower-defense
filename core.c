#include "core.h"
#include "audio.h"
#include <math.h>
#include <stddef.h>

// ==========================================
// LẤY CHỈ SỐ UNIT THEO LOẠI VÀ THỜI ĐẠI
// ==========================================
UnitStat get_unit_stat(UnitType type, Era era) {
    // Bảng stat: [era][type] = {hp, damage, speed, range, cost}
    UnitStat stats[4][3] = {
        // ERA_PRIMITIVE - Nguyên Thủy
        {{100, 10, 60,  30, 50},    // Người hang đá
         {400, 25, 30,  30, 150},   // Voi Mammoth
         {70,  15, 50, 200, 80}},   // Người ném đá

        // ERA_MEDIEVAL - Trung Cổ
        {{250, 30, 55,  35, 120},   // Hiệp sĩ
         {120, 25, 60, 250, 100},   // Cung thủ
         {200, 40, 90,  35, 200}},  // Kỵ binh

        // ERA_WORLDWAR - Thế Chiến
        {{300, 35, 65, 220, 150},   // Lính bộ binh
         {800, 60, 40, 280, 350},   // Xe tăng
         {150, 50, 100, 320, 300}}, // Máy bay

        // ERA_FUTURE - Tương Lai
        {{500, 70,  70, 240, 300},  // Robot
         {200, 80, 120, 350, 350},  // Drone
         {1500, 120, 25, 300, 600}} // Mech
    };
    return stats[era][type];
}

// ==========================================
// SPAWN UNIT MỚI
// ==========================================
void spawn_unit(Unit *units, int *count, Team team, UnitType type, Era era) {
    // Tìm slot trống trong mảng
    int slot = -1;
    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active) {
            slot = i;
            break;
        }
    }
    if (slot == -1) return; // Mảng đầy

    UnitStat s = get_unit_stat(type, era);

    units[slot].pos.x = (team == TEAM_PLAYER) ? 100 : 1180;
    units[slot].pos.y = 550;
    units[slot].hp = s.hp;
    units[slot].max_hp = s.hp;
    units[slot].damage = s.damage;
    units[slot].speed = s.speed;
    units[slot].range = s.range;
    units[slot].attack_timer = 0;
    units[slot].team = team;
    units[slot].type = type;
    units[slot].state = STATE_WALK;
    units[slot].active = true;

    // Cập nhật count nếu cần
    if (slot >= *count) *count = slot + 1;

    play_sfx_spawn();
}

// ==========================================
// CẬP NHẬT UNIT (DI CHUYỂN + ĐÁNH NHAU)
// ==========================================
void update_units(Unit *units, int count, Base *bases) {
    float dt = GetFrameTime();

    for (int i = 0; i < count; i++) {
        if (!units[i].active) continue;

        // Tìm enemy gần nhất
        Unit *target = 0;
        float min_dist = 999999;
        for (int j = 0; j < count; j++) {
            if (!units[j].active) continue;
            if (units[j].team == units[i].team) continue;

            float dist = fabsf(units[i].pos.x - units[j].pos.x);
            if (dist < min_dist) {
                min_dist = dist;
                target = &units[j];
            }
        }

        // Trong tầm đánh -> đứng lại đánh
        if (target && min_dist <= units[i].range) {
            units[i].state = STATE_ATTACK;
            units[i].attack_timer += dt;

            if (units[i].attack_timer >= 1.0f) {
                target->hp -= units[i].damage;
                units[i].attack_timer = 0;

                // Enemy chết
                if (target->hp <= 0) {
                    target->active = false;
                    bases[units[i].team].gold += 30;
                    bases[units[i].team].xp += 20;
                    play_sfx_death();
                }
            }
        }
        // Không có target trong range -> tiến về phía base địch
        else {
            units[i].state = STATE_WALK;
            float dir = (units[i].team == TEAM_PLAYER) ? 1 : -1;
            units[i].pos.x += dir * units[i].speed * dt;

            // Player unit chạm base địch
            if (units[i].team == TEAM_PLAYER && units[i].pos.x >= 1180) {
                bases[TEAM_ENEMY].hp -= units[i].damage * 5;
                units[i].active = false;
            }
            // Enemy unit chạm base player
            if (units[i].team == TEAM_ENEMY && units[i].pos.x <= 100) {
                bases[TEAM_PLAYER].hp -= units[i].damage * 5;
                units[i].active = false;
            }
        }
    }
}

// ==========================================
// CẬP NHẬT TURRET (CHƯA IMPLEMENT)
// ==========================================
void update_turrets(Turret *turrets, int tcount, Unit *units, int ucount) {
    // Để trống cho TV4 mở rộng sau
    (void)turrets;
    (void)tcount;
    (void)units;
    (void)ucount;
}

// ==========================================
// CẬP NHẬT BASE (TỰ SINH GOLD THEO THỜI GIAN)
// ==========================================
void update_bases(Base *bases) {
    float dt = GetFrameTime();
    bases[TEAM_PLAYER].gold += 15 * dt;
    bases[TEAM_ENEMY].gold  += 15 * dt;
}

// ==========================================
// AI ĐỊCH TỰ ĐỘNG SPAWN UNIT
// ==========================================
void spawn_enemy_ai(Unit *units, int *count, Era era) {
    static float timer = 0;
    // Tốc độ spawn theo era (giây/lần)
    float spawn_rate[] = {3.5f, 3.0f, 2.5f, 2.0f};

    timer += GetFrameTime();
    if (timer >= spawn_rate[era]) {
        timer = 0;
        UnitType type = GetRandomValue(0, 2);
        spawn_unit(units, count, TEAM_ENEMY, type, era);
    }
}