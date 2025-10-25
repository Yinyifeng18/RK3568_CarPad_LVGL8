/*
    检索/userdata/aidemo/lv_carpad_demo_test/JPG/
    将 .jpg  .bmp 存放到链表中
*/

#ifndef _SEARCH_H
#define _SEARCH_H

#include "table.h"
#include <dirent.h>
#include <stdbool.h>

// #define PATH "/userdata/aidemo/lv_carpad_demo_test/photo"

bool Search_Drt(CTP head);
bool Search_Drt_mp4(CTP head);
bool Search_Drt_music(CTP head);

#endif