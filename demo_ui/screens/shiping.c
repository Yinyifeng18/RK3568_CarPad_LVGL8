/* shiping.c  最终整理版 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/stat.h>
#include "../../lvgl/lvgl.h"

#define MUSICPATH "/userdata/aidemo/lv_carpad_demo_test/music/jiangnan.mp3"
#define VIDEOPATH "3.mp4"
#define PLAYERMUSIC true
#define PLAYEVIDEO false

/* ---------- 全局变量 ---------- */
static float total_time       = 0.0f;
static float current_time     = 0.0f;
static lv_obj_t * play_slider = NULL;
static FILE * cmd_fp          = NULL;        /* 全局写端 */
static bool player            = PLAYERMUSIC; // 默认播放音乐

/* ---------- 滑块事件：拖动时 seek ---------- */
static void play_slider_event(lv_event_t * e)
{
    if(total_time <= 0) return;

    int percent   = lv_slider_get_value(play_slider);
    float seek_to = total_time * (percent / 100.0f);

    if(cmd_fp) {
        fprintf(cmd_fp, "seek %.0f 2\n", seek_to);
        fflush(cmd_fp);
    }
}

/* ---------- 后台线程：更新进度 ---------- */
static void * update_progress_bar(void * arg)
{
    FILE * reply_fp = fopen("/tmp/mplayer_reply", "r");
    cmd_fp          = fopen("/tmp/mplayer_cmd", "w");
    if(!cmd_fp || !reply_fp) {
        perror("open fifo");
        return NULL;
    }

    if(player == PLAYERMUSIC) {
        fprintf(cmd_fp, "loadfile \"%s\"\n", MUSICPATH);
        fflush(cmd_fp);
    } else {
        usleep(300000);                                  // 300 ms
        fprintf(cmd_fp, "loadfile \"%s\"\n", VIDEOPATH); // 原来是 MUSICPATH
        fflush(cmd_fp);
    }
    fprintf(cmd_fp, "get_time_length\n");
    fflush(cmd_fp);

    char buf[256];
    while(fgets(buf, sizeof(buf), reply_fp)) {
        if(sscanf(buf, "ANS_LENGTH=%f", &total_time) == 1) {
            printf("Total time: %.2f s\n", total_time);
            break;
        }
    }

    for(;;) {
        fprintf(cmd_fp, "get_time_pos\n");
        fflush(cmd_fp);

        if(!fgets(buf, sizeof(buf), reply_fp)) /* mplayer 退出/EOF */
            break;

        if(sscanf(buf, "ANS_TIME_POSITION=%f", &current_time) == 1) {
            if(total_time > 0) {
                int percent = (int)(current_time / total_time * 100);
                lv_slider_set_value(play_slider, percent, LV_ANIM_OFF);
            }
        }
        sleep(1);
    }

    fclose(reply_fp);
    fclose(cmd_fp);
    cmd_fp = NULL;
    return NULL;
}

/* ---------- 启动 mplayer ---------- */
static void play_music(const char * path)
{
    player = PLAYERMUSIC;
    char cmd[512];
    snprintf(cmd, sizeof(cmd),
             "mplayer -slave -quiet -input file=/tmp/mplayer_cmd "
             "-idle > /tmp/mplayer_reply 2>&1 \"%s\" &",
             path);
    system(cmd);
}

void shipingdraw_init(void)
{
    unlink("/tmp/mplayer_cmd");
    unlink("/tmp/mplayer_reply");
    mkfifo("/tmp/mplayer_cmd", 0666);
    mkfifo("/tmp/mplayer_reply", 0666);

    play_music(MUSICPATH);

    lv_obj_t * scr = lv_obj_create(NULL);
    lv_scr_load(scr);

    play_slider = lv_slider_create(scr);
    lv_slider_set_range(play_slider, 0, 100);
    lv_slider_set_value(play_slider, 0, LV_ANIM_ON);
    lv_obj_set_size(play_slider, 1024, 10);
    lv_obj_align(play_slider, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_add_event_cb(play_slider, play_slider_event, LV_EVENT_VALUE_CHANGED, NULL);

    pthread_t tid;
    pthread_create(&tid, NULL, update_progress_bar, NULL);
    pthread_detach(tid);
}
