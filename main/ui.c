#include "ui.h"
#include "esp_log.h"
#include "lvgl.h"
#include "touch.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "ui";

static lv_obj_t *start_group = NULL;
static lv_obj_t *fullscreen_group = NULL;
static lv_obj_t *fullscreen_label = NULL;
static bool is_fullscreen = false;

// Создание всех объектов (один раз при старте)
static void create_ui_objects(void)
{
    lv_obj_t *scr = lv_scr_act();

    // Полное обнуление отступов корневого экрана
    lv_obj_set_style_pad_all(scr, 0, 0);
    lv_obj_set_style_margin_all(scr, 0, 0);
    lv_obj_set_style_border_width(scr, 0, 0);
    lv_obj_set_style_outline_width(scr, 0, 0);
    lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);

    // ----- Стартовая группа -----
    start_group = lv_obj_create(scr);
    lv_obj_set_size(start_group, 800, 480);
    lv_obj_set_pos(start_group, 0, 0);
    lv_obj_set_style_bg_opa(start_group, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(start_group, 0, 0);
    lv_obj_set_style_pad_all(start_group, 0, 0);
    lv_obj_clear_flag(start_group, LV_OBJ_FLAG_SCROLLABLE);

    // Синяя рамка
    lv_obj_t *frame = lv_obj_create(start_group);
    lv_obj_set_size(frame, 796, 476);
    lv_obj_set_pos(frame, 2, 2);
    lv_obj_set_style_border_width(frame, 2, 0);
    lv_obj_set_style_border_color(frame, lv_color_hex(0x0000FF), 0);
    lv_obj_set_style_border_opa(frame, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_opa(frame, LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_all(frame, 0, 0);

    // Красный квадрат
    lv_obj_t *red_sq = lv_obj_create(start_group);
    lv_obj_set_size(red_sq, 150, 150);
    lv_obj_set_pos(red_sq, 87, 165);
    lv_obj_set_style_bg_color(red_sq, lv_color_hex(0xFF0000), 0);
    lv_obj_set_style_bg_opa(red_sq, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(red_sq, 0, 0);
    lv_obj_set_user_data(red_sq, (void*)0xFF0000);

    lv_obj_t *red_label = lv_label_create(start_group);
    lv_label_set_text(red_label, "Red");
    lv_obj_set_style_text_color(red_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(red_label, &lv_font_montserrat_20, 0);
    lv_obj_align_to(red_label, red_sq, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    // Зелёный квадрат
    lv_obj_t *green_sq = lv_obj_create(start_group);
    lv_obj_set_size(green_sq, 150, 150);
    lv_obj_set_pos(green_sq, 324, 165);
    lv_obj_set_style_bg_color(green_sq, lv_color_hex(0x00FF00), 0);
    lv_obj_set_style_bg_opa(green_sq, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(green_sq, 0, 0);
    lv_obj_set_user_data(green_sq, (void*)0x00FF00);

    lv_obj_t *green_label = lv_label_create(start_group);
    lv_label_set_text(green_label, "Green");
    lv_obj_set_style_text_color(green_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(green_label, &lv_font_montserrat_20, 0);
    lv_obj_align_to(green_label, green_sq, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    // Синий квадрат
    lv_obj_t *blue_sq = lv_obj_create(start_group);
    lv_obj_set_size(blue_sq, 150, 150);
    lv_obj_set_pos(blue_sq, 561, 165);
    lv_obj_set_style_bg_color(blue_sq, lv_color_hex(0x0000FF), 0);
    lv_obj_set_style_bg_opa(blue_sq, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(blue_sq, 0, 0);
    lv_obj_set_user_data(blue_sq, (void*)0x0000FF);

    lv_obj_t *blue_label = lv_label_create(start_group);
    lv_label_set_text(blue_label, "Blue");
    lv_obj_set_style_text_color(blue_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(blue_label, &lv_font_montserrat_20, 0);
    lv_obj_align_to(blue_label, blue_sq, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    // ----- Полноэкранная группа (скрыта по умолчанию) -----
    fullscreen_group = lv_obj_create(scr);
    lv_obj_set_size(fullscreen_group, 800, 480);
    lv_obj_set_pos(fullscreen_group, 0, 0);
    lv_obj_set_style_bg_color(fullscreen_group, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(fullscreen_group, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(fullscreen_group, 0, 0);
    lv_obj_set_style_pad_all(fullscreen_group, 0, 0);
    lv_obj_clear_flag(fullscreen_group, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(fullscreen_group, LV_OBJ_FLAG_HIDDEN);

    // Единственная метка внутри полноэкранной группы (будем менять текст и цвет фона)
    fullscreen_label = lv_label_create(fullscreen_group);
    lv_obj_set_style_text_color(fullscreen_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(fullscreen_label, &lv_font_montserrat_32, 0);
    lv_obj_center(fullscreen_label);
}

// Установка содержимого полноэкранного режима
static void set_fullscreen(uint32_t color, const char *text)
{
    lv_obj_set_style_bg_color(fullscreen_group, lv_color_hex(color), 0);
    lv_label_set_text(fullscreen_label, text);
    // Явное центрирование после изменения текста
    lv_obj_update_layout(fullscreen_label);
    lv_obj_center(fullscreen_label);
}

// Показать стартовый экран
static void show_start_screen(void)
{
    lv_obj_add_flag(fullscreen_group, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(start_group, LV_OBJ_FLAG_HIDDEN);
    is_fullscreen = false;
    // Даём время на применение стилей и скрытия
    vTaskDelay(pdMS_TO_TICKS(10));
    lv_refr_now(lv_display_get_default());
}

// Показать полноэкранный режим
static void show_fullscreen_screen(uint32_t color, const char *text)
{
    set_fullscreen(color, text);
    lv_obj_clear_flag(fullscreen_group, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(start_group, LV_OBJ_FLAG_HIDDEN);
    is_fullscreen = true;
    vTaskDelay(pdMS_TO_TICKS(10));
    lv_refr_now(lv_display_get_default());
}

// Проверка попадания касания в квадраты (только когда активен стартовый экран)
static int hit_test(int x, int y)
{
    if (is_fullscreen) return -1;
    if (x >= 87 && x <= 237 && y >= 165 && y <= 315) return 0xFF0000;
    if (x >= 324 && x <= 474 && y >= 165 && y <= 315) return 0x00FF00;
    if (x >= 561 && x <= 711 && y >= 165 && y <= 315) return 0x0000FF;
    return -1;
}

// Публичные функции
void ui_create_start_screen(void)
{
    if (!start_group) {
        create_ui_objects();
    }
    show_start_screen();
}

void ui_handle_touch(void)
{
    uint16_t x, y;
    if (touch_get_tap(&x, &y)) {
        ESP_LOGI(TAG, "Tap at (%d, %d)", x, y);
        if (is_fullscreen) {
            show_start_screen();
        } else {
            int color = hit_test(x, y);
            if (color == 0xFF0000) show_fullscreen_screen(0xFF0000, "Red");
            else if (color == 0x00FF00) show_fullscreen_screen(0x00FF00, "Green");
            else if (color == 0x0000FF) show_fullscreen_screen(0x0000FF, "Blue");
        }
    }
}