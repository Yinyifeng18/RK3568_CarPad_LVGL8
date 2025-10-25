/*****************************************************************************
 *  snake.c  ——  LVGL-8.3  纯 C 贪吃蛇（UI 适配版）
 *****************************************************************************/
#include "snake.h"

#include "../ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include "../lvgl/lvgl.h"
#include <time.h>

/*----------------  配置  ----------------*/
#define GRID_W 24
#define GRID_H 20
#define CELL_PX 30
#define GAME_MS 400
#define BTN_LOCK_MS 150
/*---------------------------------------*/

lv_obj_t * scr;
static lv_obj_t * grid;
static lv_obj_t * btns[4];
static lv_obj_t * score_label;
static lv_obj_t * cell[GRID_H][GRID_W];
lv_obj_t * exit_btn = NULL;
lv_obj_t * exit_lbl = NULL;
lv_obj_t * pp_lbl   = NULL;
lv_group_t * g      = NULL;
lv_obj_t * panel    = NULL;

static int score;
static bool game_paused;
static lv_obj_t * play_pause_btn;

static lv_color_t col_bg    = LV_COLOR_MAKE(0x22, 0x22, 0x22);
static lv_color_t col_snake = LV_COLOR_MAKE(0x00, 0xFF, 0x00);
static lv_color_t col_food  = LV_COLOR_MAKE(0xFF, 0x00, 0x00);

typedef enum { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } dir_t;
static dir_t dir = DIR_RIGHT;

static int snake_x[GRID_W * GRID_H];
static int snake_y[GRID_W * GRID_H];
static int snake_len;
static int food_x, food_y;
static lv_timer_t * game_timer = NULL;

static bool init_in_progress = false;

/*---------------- 内部函数原型 ----------------*/
static void create_grid(void);
static inline void set_cell(int x, int y, lv_color_t c);
static void clear_grid(void);
static void new_food(void);
static void game_tick(lv_timer_t * t);
static void set_dir(dir_t d);
static void unlock_btn_cb(lv_timer_t * t);
static void btn_dir_cb(lv_event_t * e);
static void keyboard_cb(lv_event_t * e);
static void play_pause_cb(lv_event_t * e);
static void exit_cb(lv_event_t * e);

static inline int sw(void)
{
    return lv_disp_get_hor_res(NULL);
}
static inline int sh(void)
{
    return lv_disp_get_ver_res(NULL);
}
static inline int rand_range(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

/****************  内部实现  ****************/

static void create_grid(void)
{
    for(int y = 0; y < GRID_H; y++)
        for(int x = 0; x < GRID_W; x++) {
            cell[y][x] = lv_obj_create(grid);
            lv_obj_set_size(cell[y][x], CELL_PX, CELL_PX);
            lv_obj_set_pos(cell[y][x], x * CELL_PX, y * CELL_PX);
            lv_obj_set_style_radius(cell[y][x], 0, LV_PART_MAIN);

            /* 1 px 十字网格线，颜色比背景稍亮/暗 */
            lv_obj_set_style_border_width(cell[y][x], 1, LV_PART_MAIN);
            lv_obj_set_style_border_color(cell[y][x], lv_color_hex(0x483D8B), LV_PART_MAIN);
            lv_obj_set_style_border_side(cell[y][x],
                LV_BORDER_SIDE_RIGHT | LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN);

            lv_obj_set_style_bg_color(cell[y][x], col_bg, LV_PART_MAIN);

            /* 去掉内边距，防止蛇身缩进去 */
            lv_obj_set_style_pad_left  (cell[y][x], 0, LV_PART_MAIN);
            lv_obj_set_style_pad_right (cell[y][x], 0, LV_PART_MAIN);
            lv_obj_set_style_pad_top   (cell[y][x], 0, LV_PART_MAIN);
            lv_obj_set_style_pad_bottom(cell[y][x], 0, LV_PART_MAIN);
        }

    /* 外层 grid 不再画边框，否则会重复 */
    lv_obj_set_style_border_width(grid, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(grid, 0, LV_PART_MAIN);
}


static inline void set_cell(int x, int y, lv_color_t c)
{
    if(x < 0 || x >= GRID_W || y < 0 || y >= GRID_H) return;
    lv_obj_set_style_bg_color(cell[y][x], c, 0);
}

static void clear_grid(void)
{
    for(int y = 0; y < GRID_H; y++)
        for(int x = 0; x < GRID_W; x++) set_cell(x, y, col_bg);
}

static void new_food(void)
{
    while(1) {
        food_x = rand_range(0, GRID_W - 1);
        food_y = rand_range(0, GRID_H - 1);
        int ok = 1;
        for(int i = 0; i < snake_len; i++)
            if(snake_x[i] == food_x && snake_y[i] == food_y) {
                ok = 0;
                break;
            }
        if(ok) break;
    }
}

static void game_tick(lv_timer_t * t)
{
    int nx = snake_x[0], ny = snake_y[0];
    switch(dir) {
        case DIR_UP: ny--; break;
        case DIR_DOWN: ny++; break;
        case DIR_LEFT: nx--; break;
        case DIR_RIGHT: nx++; break;
    }

    /* 撞墙 */
    if(nx < 0 || nx >= GRID_W || ny < 0 || ny >= GRID_H) {
        lv_timer_del(game_timer);
        game_timer = NULL;
        ui_snake_screen_init();
        return;
    }
    /* 撞自己 */
    for(int i = 1; i < snake_len; i++)
        if(snake_x[i] == nx && snake_y[i] == ny) {
            lv_timer_del(game_timer);
            game_timer = NULL;
            ui_snake_screen_init();
            return;
        }

    /* 移动蛇身 */
    for(int i = snake_len; i > 0; i--) {
        snake_x[i] = snake_x[i - 1];
        snake_y[i] = snake_y[i - 1];
    }
    snake_x[0] = nx;
    snake_y[0] = ny;

    if(nx == food_x && ny == food_y) {
        snake_len++;
        score++;
        lv_label_set_text_fmt(score_label, "Score: %d", score);
        new_food();
    }

    clear_grid();
    for(int i = 0; i < snake_len; i++) set_cell(snake_x[i], snake_y[i], col_snake);
    set_cell(food_x, food_y, col_food);
}

static void set_dir(dir_t d)
{
    if((d == DIR_UP && dir == DIR_DOWN) || (d == DIR_DOWN && dir == DIR_UP) || (d == DIR_LEFT && dir == DIR_RIGHT) ||
       (d == DIR_RIGHT && dir == DIR_LEFT))
        return;
    dir = d;
}

static void unlock_btn_cb(lv_timer_t * t)
{
    lv_obj_clear_state((lv_obj_t *)t->user_data, LV_STATE_DISABLED);
    lv_timer_del(t);
}

static void btn_dir_cb(lv_event_t * e)
{
    dir_t d = (dir_t)(int)(intptr_t)lv_event_get_user_data(e);
    set_dir(d);
    lv_obj_t * btn = lv_event_get_target(e);
    lv_obj_add_state(btn, LV_STATE_DISABLED);
    lv_timer_create(unlock_btn_cb, BTN_LOCK_MS, btn);
}

static void keyboard_cb(lv_event_t * e)
{
    uint32_t key = lv_indev_get_key(lv_indev_get_act());
    switch(key) {
        case LV_KEY_UP: set_dir(DIR_UP); break;
        case LV_KEY_DOWN: set_dir(DIR_DOWN); break;
        case LV_KEY_LEFT: set_dir(DIR_LEFT); break;
        case LV_KEY_RIGHT: set_dir(DIR_RIGHT); break;
    }
}

static void play_pause_cb(lv_event_t * e)
{

    if(game_paused) {
        lv_timer_resume(game_timer);
        lv_label_set_text(lv_obj_get_child(play_pause_btn, 0), "PAUSE");
    } else {
        lv_timer_pause(game_timer);
        lv_label_set_text(lv_obj_get_child(play_pause_btn, 0), "START");
    }
    game_paused = !game_paused;
}

static void exit_cb(lv_event_t * e)
{
    if(game_timer) {
        lv_timer_del(game_timer);
        game_timer = NULL;
    }

    _ui_screen_change(&ui_GAMEdarw, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_GAMEdarw_screen_init);
}

static void scr_loaded_cb(lv_event_t * e)
{
    if(!game_timer) // 防止重复创建
        game_timer = lv_timer_create(game_tick, GAME_MS, NULL);
}

/****************  对外接口  ****************/
void ui_snake_screen_init(void)
{
    if(init_in_progress) return;
    init_in_progress = true;

    if(game_timer) {
        lv_timer_del(game_timer);
        game_timer = NULL;
    }

    score     = 0;
    dir       = DIR_RIGHT;
    snake_len = 3;
    srand(time(NULL));

    scr = lv_obj_create(NULL);
    lv_obj_set_size(scr, sw(), sh());
    lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
    lv_scr_load_anim(scr, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, false);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scroll_dir(scr, LV_DIR_NONE);

    lv_obj_add_event_cb(scr, scr_loaded_cb, LV_EVENT_SCREEN_LOADED, NULL);

    grid = lv_obj_create(scr);
    lv_obj_set_size(grid, GRID_W * CELL_PX, GRID_H * CELL_PX);
    lv_obj_align(grid, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_style_bg_color(grid, col_bg, 0);

    lv_obj_set_style_border_width(grid, 2, 0);
    lv_obj_set_style_border_color(grid, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_clear_flag(grid, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_scroll_dir(grid, LV_DIR_NONE);

    /* 初始化蛇、食物 */
    for(int i = 0; i < snake_len; i++) {
        snake_x[i] = GRID_W / 2 - i;
        snake_y[i] = GRID_H / 2;
    }
    new_food();

    create_grid();
    for(int i = 0; i < snake_len; i++) set_cell(snake_x[i], snake_y[i], col_snake);
    set_cell(food_x, food_y, col_food);

    game_timer = lv_timer_create(game_tick, GAME_MS, NULL);

    init_in_progress = false;

    panel = lv_obj_create(scr);
    lv_obj_set_size(panel, 290, 290);
    lv_obj_align(panel, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_bg_color(panel, lv_color_hex(0x9C9C9C), LV_PART_MAIN);

    /* 分数标签 */
    score_label = lv_label_create(panel);
    lv_label_set_text(score_label, "Score: 0");
    lv_obj_align(score_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(score_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(score_label, &lv_font_montserrat_40, LV_PART_MAIN);

    /* 方向按钮（W S A D） */
    int bw = 80, bh = 60, gap = 10;
    int x0                = GRID_W * CELL_PX + 120;
    const char * arrow[4] = {"W", "S", "A", "D"};
    for(int i = 0; i < 4; i++) {
        btns[i] = lv_btn_create(scr);
        lv_obj_set_size(btns[i], bw, bh);
        switch(i) {
            case 0: lv_obj_align(btns[i], LV_ALIGN_TOP_LEFT, x0, 20); break;
            case 1: lv_obj_align(btns[i], LV_ALIGN_TOP_LEFT, x0, 20 + bh + gap); break;
            case 2: lv_obj_align(btns[i], LV_ALIGN_TOP_LEFT, x0 - bw - gap, 20 + bh + gap); break;
            case 3: lv_obj_align(btns[i], LV_ALIGN_TOP_LEFT, x0 + bw + gap, 20 + bh + gap); break;
        }
        lv_obj_add_event_cb(btns[i], btn_dir_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_t * l = lv_label_create(btns[i]);
        lv_label_set_text(l, arrow[i]);
        lv_obj_center(l);
    }

    /* EXIT 按钮 */
    exit_btn = lv_btn_create(scr);
    lv_obj_set_size(exit_btn, 100, 50);
    lv_obj_align(exit_btn, LV_ALIGN_BOTTOM_RIGHT, -10, -10);
    lv_obj_set_style_bg_color(exit_btn, lv_color_hex(0xFF4040), 0);
    exit_lbl = lv_label_create(exit_btn);
    lv_label_set_text(exit_lbl, "EXIT");
    lv_obj_center(exit_lbl);
    lv_obj_add_event_cb(exit_btn, exit_cb, LV_EVENT_CLICKED, NULL);

    /* PAUSE / START 按钮 */
    play_pause_btn = lv_btn_create(scr);
    lv_obj_set_size(play_pause_btn, 100, 50);
    lv_obj_align_to(play_pause_btn, exit_btn, LV_ALIGN_OUT_LEFT_MID, -86, 0);
    lv_obj_set_style_bg_color(play_pause_btn, lv_color_hex(0x00A0FF), 0);
    pp_lbl = lv_label_create(play_pause_btn);
    lv_label_set_text(pp_lbl, "PAUSE");
    lv_obj_center(pp_lbl);
    lv_obj_add_event_cb(play_pause_btn, play_pause_cb, LV_EVENT_CLICKED, NULL);

    /* 键盘组 */
    g = lv_group_create();
    lv_indev_set_group(lv_indev_get_next(NULL), g);
    lv_group_add_obj(g, scr);
    lv_obj_add_event_cb(scr, keyboard_cb, LV_EVENT_KEY, NULL);
}

void ui_snake_screen_deinit(void)
{
    if(game_timer) {
        lv_timer_del(game_timer);
        game_timer = NULL;
    }
    if(scr) {
        lv_obj_del(scr);
        scr = NULL;
    }

    memset(cell, 0, sizeof(cell));
}