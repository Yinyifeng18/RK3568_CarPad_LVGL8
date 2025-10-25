SET(SOURCES components/ui_comp_button1.c
    components/ui_comp_tabview1.c
    components/ui_comp_tabview2.c
    components/ui_comp.c
    screens/ui_maindraw.c
    screens/ui_Registerdraw.c
    screens/ui_logdraw.c
    screens/ui_systemdraw.c
    screens/ui_gamedraw.c
    screens/ui_photodraw.c
    screens/ui_videodraw.c
    screens/ui_tooldraw.c
    screens/ui_shoudraw.c
    screens/ui_infdraw.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_5_png.c
    images/ui_img_1834597780.c
    images/ui_img_video_png.c
    images/ui_img_608779653.c
    images/ui_img_1474504389.c
    images/ui_img_1741439431.c
    images/ui_img_1207650022.c)

add_library(ui ${SOURCES})
