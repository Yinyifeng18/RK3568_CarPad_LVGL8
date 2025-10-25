#include "search.h"
#include "table.h"
#include <dirent.h>
#include <stdio.h>
bool Search_Drt(CTP head)
{
    DIR *dp = opendir("/userdata/aidemo/lv_carpad_demo_test/photo");
    if(dp == NULL)
    {
        printf("没有该目录或权限不足!\n");
        return false;
    }

    // 检索目录
    while (1)
    {
        struct dirent *info = readdir(dp);  // 存文件/文件夹 信息
        if(info == NULL)
        {
            break;
        }
        if(info->d_type == DT_REG) // 普通文件  添加到链表
        {
            char buf[258] = {"\0"};
            
            if(strstr(info->d_name, ".jpg") || strstr(info->d_name, ".bmp") || 
                strstr(info->d_name, ".png") || strstr(info->d_name, ".gif"))
            {
                sprintf(buf, "B:%s", info->d_name);
                puts(buf);
                if (Add_Node(head, buf) == false)
                {
                    puts("添加失败");
                    return false;
                }
                else
                {
                    puts("添加成功");
                }
            }
               
        }
    }
    
    return true;
}


bool Search_Drt_mp4(CTP head)
{
    DIR *dp = opendir("/userdata/aidemo/lv_carpad_demo_test/video");
    if(dp == NULL)
    {
        printf("没有该目录或权限不足!\n");
        return false;
    }

    // 检索目录
    while (1)
    {
        struct dirent *info = readdir(dp);  // 存文件/文件夹 信息
        if(info == NULL)
        {
            break;
        }
        if(info->d_type == DT_REG) // 普通文件  添加到链表
        {
            char buf[258] = {"\0"};
            
            if(strstr(info->d_name, ".mp4") || strstr(info->d_name, ".MP4"))
            {
                sprintf(buf, "%s", info->d_name);
                puts(buf);
                if (Add_Node(head, buf) == false)
                {
                    puts("添加失败");
                    return false;
                }
                else
                {
                    puts("添加成功");
                }
            }
               
        }
    }
    
    return true;
}

bool Search_Drt_music(CTP head)
{
    DIR *dp = opendir("/userdata/aidemo/lv_carpad_demo_test/music");
    if(dp == NULL)
    {
        printf("没有该目录或权限不足!\n");
        return false;
    }

    // 检索目录
    while (1)
    {
        struct dirent *info = readdir(dp);  // 存文件/文件夹 信息
        if(info == NULL)
        {
            break;
        }
        if(info->d_type == DT_REG) // 普通文件  添加到链表
        {
            char buf[258] = {"\0"};
            
            if(strstr(info->d_name, ".mp3") || strstr(info->d_name, ".flac"))
            {
                sprintf(buf, "%s", info->d_name);
                puts(buf);
                if (Add_Node(head, buf) == false)
                {
                    puts("添加失败");
                    return false;
                }
                else
                {
                    puts("添加成功");
                }
            }
               
        }
    }
    
    return true;
}