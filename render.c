#include "render.h"
#include "raylib.h"

static Color get_era_bg(Era e) {
    Color c[] = {{180,220,180,255},{200,200,220,255},{150,130,100,255},{30,30,60,255}};
    return c[e];
}

static Color get_unit_color(UnitType t, Team team) {
    if (team == TEAM_PLAYER) {
        Color c[] = {BLUE, DARKBLUE, SKYBLUE};
        return c[t];
    }
    Color c[] = {RED, MAROON, ORANGE};
    return c[t];
}

void render_background(Era e) {
    ClearBackground(get_era_bg(e));
    DrawRectangle(0, 580, 1280, 140, (Color){100,80,50,255});
    DrawLine(0, 580, 1280, 580, BLACK);
}

void render_units(Unit *u, int c) {
    for (int i = 0; i < c; i++) {
        if (!u[i].active) continue;
        Color col = get_unit_color(u[i].type, u[i].team);
        DrawRectangle(u[i].pos.x - 15, u[i].pos.y - 30, 30, 30, col);
        DrawCircle(u[i].pos.x, u[i].pos.y - 35, 8, col);
        
        float r = u[i].hp / u[i].max_hp;
        DrawRectangle(u[i].pos.x - 20, u[i].pos.y - 50, 40, 5, DARKGRAY);
        DrawRectangle(u[i].pos.x - 20, u[i].pos.y - 50, 40*r, 5, 
                     r > 0.5f ? GREEN : (r > 0.25f ? YELLOW : RED));
        
        if (u[i].state == STATE_ATTACK) {
            DrawCircle(u[i].pos.x + (u[i].team == TEAM_PLAYER ? 20 : -20),
                      u[i].pos.y - 15, 5, YELLOW);
        }
    }
}

void render_bases(Base *bases) {
    DrawRectangle(20, 400, 80, 180, DARKBLUE);
    DrawText("BASE", 30, 470, 20, WHITE);
    DrawRectangle(1180, 400, 80, 180, MAROON);
    DrawText("ENEMY", 1185, 470, 18, WHITE);
    
    float pr = bases[0].hp / bases[0].max_hp;
    DrawRectangle(20, 380, 80, 10, DARKGRAY);
    DrawRectangle(20, 380, 80*pr, 10, pr > 0.5f ? GREEN : RED);
    
    float er = bases[1].hp / bases[1].max_hp;
    DrawRectangle(1180, 380, 80, 10, DARKGRAY);
    DrawRectangle(1180, 380, 80*er, 10, er > 0.5f ? GREEN : RED);
}

void render_turrets(Turret *t, int c) {}

void render_ui(Base *p, Era e, float c) {
    char *names[] = {"NGUYEN THUY", "TRUNG CO", "THE CHIEN", "TUONG LAI"};
    DrawText(TextFormat("ERA: %s", names[e]), 500, 10, 24, BLACK);
    DrawText(TextFormat("Gold: %d", (int)p->gold), 10, 10, 22, GOLD);
    DrawText(TextFormat("XP: %d", (int)p->xp), 10, 40, 22, GREEN);
    
    int xp_req[] = {500, 1500, 3000, 99999};
    float r = p->xp / (float)xp_req[e];
    if (r > 1) r = 1;
    DrawRectangle(400, 45, 480, 12, DARKGRAY);
    DrawRectangle(400, 45, 480*r, 12, PURPLE);
    DrawText(TextFormat("Era Up: %d/%d", (int)p->xp, xp_req[e]), 580, 60, 14, BLACK);
    
    if (c > 0) DrawText(TextFormat("SPACE: %.1fs", c), 1050, 10, 18, GRAY);
    else DrawText("SPACE: SAN SANG!", 1050, 10, 18, DARKGREEN);
}

void render_shop(Era e, float gold) {
    int costs[4][3] = {{50,150,80},{120,100,200},{150,350,300},{300,350,600}};
    char *names[4][3] = {
        {"Hang Da","Mammoth","Nem Da"},
        {"Hiep Si","Cung Thu","Ky Binh"},
        {"Linh","Xe Tang","May Bay"},
        {"Robot","Drone","Mech"}
    };
    
    DrawRectangle(0, 620, 1280, 100, (Color){0,0,0,200});
    DrawText("SHOP - Phim 1/2/3 de mua quan", 10, 625, 18, WHITE);
    
    for (int i = 0; i < 3; i++) {
        int x = 50 + i * 250;
        Color col = gold >= costs[e][i] ? DARKGREEN : DARKGRAY;
        DrawRectangle(x, 650, 220, 60, col);
        DrawText(TextFormat("[%d] %s", i+1, names[e][i]), x+10, 660, 18, WHITE);
        DrawText(TextFormat("%dg", costs[e][i]), x+10, 685, 16, GOLD);
    }
}

void render_menu() {}

void render_gameover(bool win) {
    BeginDrawing();
    ClearBackground(BLACK);
    if (win) DrawText("CHIEN THANG!", 450, 300, 60, GOLD);
    else DrawText("THUA CUOC!", 480, 300, 60, RED);
    DrawText("Dong cua so de thoat", 480, 400, 24, WHITE);
    EndDrawing();
    
    double start = GetTime();
    while (GetTime() - start < 3.0 && !WindowShouldClose()) {
        BeginDrawing(); EndDrawing();
    }
}

void render_era_banner(Era e, float t) {}