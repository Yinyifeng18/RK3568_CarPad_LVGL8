#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <lvgl.h>

// 全局变量，用于存储总时长和当前播放时间
float total_time = 0.0;
float current_time = 0.0;
lv_obj_t* play_slider; // 假设这是你的进度条对象

// 启动MPlayer播放歌曲
void play_music(const char* music_path) {
    char cmd[256];
    sprintf(cmd, "mplayer -slave -input file=/tmp/mplayer_fifo %s", music_path);
    system(cmd);
}

// 更新进度条的线程函数
void* update_progress_bar(void* arg) {
    FILE* fp = fopen("/tmp/mplayer_fifo", "r");
    if (!fp) {
        perror("Failed to open fifo");
        return NULL;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strstr(buffer, "ANS_LENGTH")) {
            // 解析总时长
            sscanf(buffer, "ANS_LENGTH=%f", &total_time);
            printf("Total time: %.2f seconds\n", total_time);
        } else if (strstr(buffer, "ANS_TIME_POSITION")) {
            // 解析当前播放位置
            sscanf(buffer, "ANS_TIME_POSITION=%f", &current_time);
            // 更新进度条
            if (total_time > 0) {
                lv_slider_set_value(play_slider, (int)(current_time / total_time * 100), LV_ANIM_OFF);
            }
        }
    }
    fclose(fp);
    return NULL;
}

int main() {
    // 创建 FIFO 文件
    mkfifo("/tmp/mplayer_fifo", 0666);

    // 初始化 LVGL 和创建进度条等界面元素
    // ...

    // 启动一个线程来更新进度条
    pthread_t thread;
    pthread_create(&thread, NULL, update_progress_bar, NULL);

    // 启动 MPlayer 播放歌曲
    play_music("your_music_file.mp3");

    // 主循环
    while (1) {
        // 处理 LVGL 事件
        lv_task_handler();
        usleep(5000); // 5ms
    }

    // 等待线程结束
    pthread_join(thread, NULL);

    return 0;
}