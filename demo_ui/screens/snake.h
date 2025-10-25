#ifndef __SNAKE_H
#define __SNAKE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../ui.h"

/* 供 UI 框架统一调用 */
void ui_snake_screen_init(void);
void ui_snake_screen_deinit(void);
extern lv_obj_t *scr;


#ifdef __cplusplus
}
#endif
#endif /* __SNAKE_H */