#include "audio.h"
#include "core.h"
#include "extra.h"
#include "raylib.h"
#include "render.h"


int main(void) {
  // Khởi tạo cửa sổ game
  InitWindow(1280, 720, "Chrono War");
  SetTargetFPS(60);

  // Khởi tạo hệ thống âm thanh
  init_audio();

  // ==========================================
  // KHỞI TẠO BIẾN TRẠNG THÁI GAME
  // ==========================================
  Unit units[MAX_UNITS] = {0};
  int unit_count = 0;

  // bases[0] là Player, bases[1] là Enemy
  // Tham số: hp, max_hp, gold, xp
  Base bases[2] = {{1000.0f, 1000.0f, 500.0f, 0.0f},
                   {1000.0f, 1000.0f, 500.0f, 0.0f}};

  Turret turrets[MAX_TURRETS] = {0};
  Era current_era = ERA_PRIMITIVE;
  Ability player_ability = {0.0f, 15.0f};

  // ==========================================
  // VÒNG LẶP GAME CHÍNH
  // ==========================================
  while (!WindowShouldClose()) {

    // 1. UPDATE (Cập nhật logic)
    update_units(units, unit_count, bases);
    update_turrets(turrets, MAX_TURRETS, units, unit_count);
    update_bases(bases);
    spawn_enemy_ai(units, &unit_count, current_era);
    check_era_up(&bases[0], &current_era);
    check_boss_wave(&bases[0], current_era);
    update_ability_cooldown(&player_ability);
    update_audio();

    // 2. INPUT (Xử lý tương tác người dùng)
    // Dùng chuột mua Unit từ giao diện Shop (Logic UI sẽ kiểm tra tọa độ cụ
    // thể)
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      // Giả lập logic bắt click shop:
      // if (check_click_shop_button()) { ... }
    }

    // Nhấn phím SPACE để sử dụng kỹ năng đặc biệt
    if (IsKeyPressed(KEY_SPACE)) {
      use_special_ability(units, unit_count, &player_ability);
    }

    if (IsKeyPressed(KEY_ONE)) {
      int cost = get_unit_cost(UNIT_TYPE_1, current_era);
      if (bases[0].gold >= cost) {
        bases[0].gold -= cost;
        spawn_unit(units, &unit_count, TEAM_PLAYER, UNIT_TYPE_1, current_era);
      }
    }
    if (IsKeyPressed(KEY_TWO)) {
      int cost = get_unit_cost(UNIT_TYPE_2, current_era);
      if (bases[0].gold >= cost) {
        bases[0].gold -= cost;
        spawn_unit(units, &unit_count, TEAM_PLAYER, UNIT_TYPE_2, current_era);
      }
    }
    if (IsKeyPressed(KEY_THREE)) {
      int cost = get_unit_cost(UNIT_TYPE_3, current_era);
      if (bases[0].gold >= cost) {
        bases[0].gold -= cost;
        spawn_unit(units, &unit_count, TEAM_PLAYER, UNIT_TYPE_3, current_era);
      }
    }

    // 3. DRAW (Vẽ đồ họa ra màn hình)
    BeginDrawing();
    ClearBackground(RAYWHITE);

    render_background(current_era);
    render_turrets(turrets, MAX_TURRETS);
    render_units(units, unit_count);
    render_bases(bases);
    render_ui(&bases[0], current_era, player_ability.cooldown);
    render_shop(current_era, bases[0].gold);

    EndDrawing();

    // 4. WIN/LOSE (Kiểm tra điều kiện thắng/thua)
    if (bases[1].hp <= 0) {
      // Phá được nhà địch -> Thắng
      render_gameover(true);
      break; // Thoát vòng lặp chính
    }
    if (bases[0].hp <= 0) {
      // Nhà mình bị phá -> Thua
      render_gameover(false);
      break; // Thoát vòng lặp chính
    }
  }

  // ==========================================
  // CLEANUP (Dọn dẹp bộ nhớ trước khi thoát)
  // ==========================================
  unload_audio();
  CloseWindow();

  return 0;
}
