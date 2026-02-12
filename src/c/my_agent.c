#include "my_agent.h"
#include "ui.h"
#include "gallery.h"
#include "coms.h"
#include "voice.h"

static void click_handler(ClickRecognizerRef recognizer, void *context) {
    int btn = click_recognizer_get_button_id(recognizer);
    switch (btn) {
        case BUTTON_ID_SELECT:
            APP_LOG(APP_LOG_LEVEL_DEBUG, "pressed SELECT");
            dictation_start();
            break;
        case BUTTON_ID_UP:
            APP_LOG(APP_LOG_LEVEL_DEBUG, "pressed UP");
            gallery_scroll_up();
            break;
        case BUTTON_ID_DOWN:
            APP_LOG(APP_LOG_LEVEL_DEBUG, "pressed DOWN");
            gallery_scroll_down();
            break;
        default:
            APP_LOG(APP_LOG_LEVEL_DEBUG, "pressed %d", btn);
            break;
    }
    APP_LOG(APP_LOG_LEVEL_DEBUG, "pressed %d", btn);
}

static void prv_click_config_provider(void *context) {
    window_single_click_subscribe(BUTTON_ID_SELECT, click_handler);
    window_single_repeating_click_subscribe(BUTTON_ID_UP,     80, click_handler);
    window_single_repeating_click_subscribe(BUTTON_ID_DOWN,   80, click_handler);
}


static void main_window_load(Window *window) {
    // window_set_background_color(window, GColorLightGray);
    
    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_bounds(window_layer);

    s_scroll_layer = scroll_layer_create(GRect(0, STATUS_BAR_LAYER_HEIGHT, bounds.size.w, bounds.size.h - STATUS_BAR_LAYER_HEIGHT));
    layer_add_child(window_layer, scroll_layer_get_layer(s_scroll_layer));
    scroll_layer_set_content_size(s_scroll_layer, GSize(bounds.size.w, 3000));
    
    gallery_init(bounds.size.h);
    gallery_layer = layer_create(GRect(0, 0, bounds.size.w, 3000));
    scroll_layer_add_child(s_scroll_layer, gallery_layer);

    // Create background layer but don't position it yet
    s_background_layer = layer_create(bounds);
    layer_add_child(window_layer, s_background_layer);
    layer_set_update_proc(s_background_layer, background_update_proc);

    // s_status_layer = status_bar_layer_create( GColorWhite, GColorBlack, GRect(0, 0, bounds.size.w, 20));
    s_status_layer = status_bar_layer_create();
    layer_add_child(window_layer, status_bar_layer_get_layer(s_status_layer));

    s_spinner_layer = layer_create(GRect(1, 1, STATUS_BAR_LAYER_HEIGHT -1, STATUS_BAR_LAYER_HEIGHT -1));
    layer_add_child(window_layer, s_spinner_layer);
    layer_set_update_proc(s_spinner_layer, spinner_update_proc);


    gallery_item_create("Chat message catalog", GALLERY_SPACER);
    window_set_click_config_provider(s_window, prv_click_config_provider);
}
  
static void main_window_unload(Window *window) {
    layer_destroy(gallery_layer);
    layer_destroy(s_spinner_layer);
    scroll_layer_destroy(s_scroll_layer);
    status_bar_layer_destroy(s_status_layer);
}
  


static void init(void) {
    // register AppMessage callbacks, sourced -> https://github.com/bahbka/pebble-talk2web
    app_message_register_inbox_received(inbox_received_callback);
    app_message_register_inbox_dropped(inbox_dropped_callback);
    app_message_register_outbox_failed(outbox_failed_callback);
    app_message_register_outbox_sent(outbox_sent_callback);

    // open AppMessage with sensible buffer sizes
    app_message_open(app_message_inbox_size_maximum(), app_message_outbox_size_maximum()/2);


    s_window = window_create();
    window_set_window_handlers(s_window, (WindowHandlers) {
        .load = main_window_load,
        .unload = main_window_unload,
    });
    const bool animated = true;
    window_stack_push(s_window, animated);

    dictation_start();
}

static void deinit(void) {
    window_destroy(s_window);
    // Layers are already destroyed in main_window_unload, don't destroy them again
}

int main(void) {
    init();
  
    APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p", s_window);
  
    app_event_loop();
    deinit();
  }
  