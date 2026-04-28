#ifndef CORE_H
#define CORE_H

#include "raylib.h"
#include <stdbool.h>

// Định nghĩa các giới hạn của game
#define MAX_UNITS 200
#define MAX_TURRETS 10
#define MAX_PROJECTILES 100

// Các phe trong game
typedef enum { TEAM_PLAYER, TEAM_ENEMY } Team;

// Loại quân lính (3 loại cơ bản)
typedef enum { UNIT_TYPE_1, UNIT_TYPE_2, UNIT_TYPE_3 } UnitType;

// Trạng thái của quân lính
typedef enum { STATE_IDLE, STATE_WALK, STATE_ATTACK, STATE_DEATH } UnitState;

// Các thời đại trong game
typedef enum { ERA_PRIMITIVE, ERA_MEDIEVAL, ERA_WORLDWAR, ERA_FUTURE } Era;

// Chỉ số cơ bản của một loại quân
typedef struct {
  float hp;
  float damage;
  float speed;
  float range;
  float cost;
} UnitStat;

// Cấu trúc một đơn vị quân lính (Unit)
typedef struct {
  Vector2 pos;
  float hp;
  float max_hp;
  float damage;
  float speed;
  float range;
  float attack_timer;
  Team team;
  UnitType type;
  UnitState state;
  bool active;
} Unit;

// Cấu trúc Căn cứ (Base)
typedef struct {
  float hp;
  float max_hp;
  float gold;
  float xp;
} Base;

// Cấu trúc Tháp canh (Turret)
typedef struct {
  Vector2 pos;
  float hp;
  float range;
  float damage;
  float cooldown;
  float cooldown_max;
  bool active;
} Turret;

// Cấu trúc Đạn (Projectile)
typedef struct {
  Vector2 pos;
  Vector2 target;
  float speed;
  float damage;
  Team team;
  bool active;
} Projectile;

// Khai báo các hàm xử lý logic core
UnitStat get_unit_stat(UnitType type, Era era);
void spawn_unit(Unit *units, int *count, Team team, UnitType type, Era era);
void update_units(Unit *units, int count, Base *bases);
void update_turrets(Turret *turrets, int tcount, Unit *units, int ucount);
void update_bases(Base *bases);
void spawn_enemy_ai(Unit *units, int *count, Era era);

#endif // CORE_H
