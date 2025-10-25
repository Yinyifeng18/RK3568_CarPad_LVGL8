// main.c - 拼音输入法演示程序
// 该文件演示如何在LVGL中使用拼音输入法功能

#include "lvgl/lvgl.h"                // LVGL核心库头文件
#include "lvgl/demos/lv_demos.h"      // LVGL演示程序头文件
#include "lv_drivers/display/fbdev.h" // 帧缓冲区设备驱动
#include "lv_drivers/indev/evdev.h"   // 输入设备驱动
#include <unistd.h>                   // Unix标准函数
#include <pthread.h>                  // 线程相关
#include <time.h>                     // 时间相关
#include <sys/time.h>                 // 系统时间相关

#include "demo_ui/ui.h"         // UI定义头文件
#include "demo_ui/ui_helpers.h" // UI辅助函数
#include "search.h"
#include <stdio.h>
#include "demo_ui/screens/snake.h"
#include "demo_ui/screens/ui_GAMEdarw.h"

#include "demo_ui/screens/shiping.h"




#define DISP_BUF_SIZE (128 * 1024)

int main(void)
{
    /*LittlevGL初始化*/
    lv_init();

    /*Linux帧缓冲区设备初始化*/
    fbdev_init();

    /*为LittlevGL绘制屏幕内容的小缓冲区*/
    static lv_color_t buf[DISP_BUF_SIZE];

    /*初始化缓冲区描述符*/
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE);

    /*初始化并注册显示驱动程序*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf = &disp_buf;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.hor_res  = 720; // 水平分辨率
    disp_drv.ver_res  = 1280;  // 垂直分辨率
    disp_drv.sw_rotate = 1;   // 启用软件旋转
    disp_drv.rotated = LV_DISP_ROT_90;  // 旋转90度
    lv_disp_drv_register(&disp_drv);

    /*初始化输入设备*/
    evdev_init();
    static lv_indev_drv_t indev_drv_1;
    lv_indev_drv_init(&indev_drv_1);          /*基本初始化*/
    indev_drv_1.type = LV_INDEV_TYPE_POINTER; // 指针类型输入设备

    /*该函数将被库定期调用以获取鼠标位置和状态*/
    indev_drv_1.read_cb      = evdev_read;
    lv_indev_t * mouse_indev = lv_indev_drv_register(&indev_drv_1);

    ui_init();    
    //lv_demo_widgets();

    // shipingdraw_init();



    /*处理LittlevGL任务（无tick模式）*/
    while(1) {
        lv_timer_handler();
        usleep(5000); // 每5ms处理一次
    }

    return 0;
}

uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}
