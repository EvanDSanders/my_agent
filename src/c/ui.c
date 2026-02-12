#include "ui.h"
#include "map_range.h"

/*
#define DEBUG_X(x) do { \
    int whole = (int)(x); \
    int frac = (int)(((x) - whole) * 100000); \
    APP_LOG(APP_LOG_LEVEL_DEBUG, "var: %d.%05d", whole, frac); \
} while (0)
*/


void timer_update_proc(void *data) {
    // APP_LOG(APP_LOG_LEVEL_DEBUG, "timer_update_proc");


    if (s_running && p < 20) {
        p += 1;
    } else if (!s_running && p > 0) {
        p -= 1;
    }
    
    x += map_range(p, 0, 20, 0, 0.15);

    // DEBUG_X(x);

    if (x > 1) {
        x = 0;
    }
    
    if (s_running || p != 0) {
        app_timer_register(50, timer_update_proc, NULL);
    }
    layer_mark_dirty(s_spinner_layer);

    // int whole = (int)(x);
    // int frac = (int)(((x) - whole) * 50);
    // APP_LOG(APP_LOG_LEVEL_DEBUG, "x: %d.%02d, p: %d", whole, frac, p);
}



void agent_start(void) {
    s_running = true;
    app_timer_register(100, timer_update_proc, NULL);
    // APP_LOG(APP_LOG_LEVEL_DEBUG, "agent_start");
}

void agent_stop(void) {
    s_running = false;
    // APP_LOG(APP_LOG_LEVEL_DEBUG, "agent_stop");
}

void spinner_update_proc(Layer *layer, GContext *ctx) {
    int width = layer_get_bounds(layer).size.w;
    int height = layer_get_bounds(layer).size.h;
    
    GPoint center = GPoint(width/2, height/2);
    int line_length = height/2;  // Length of each line
    
    graphics_context_set_stroke_color(ctx, GColorWhite);
    graphics_context_set_stroke_width(ctx, 1);
    
    for (int i = 0; i < 3; i++) {
        // Each line is 120 degrees apart (TRIG_MAX_ANGLE / 3)
        int32_t angle = ((i+x) * TRIG_MAX_ANGLE) / 3;
        
        // Calculate endpoint using trig lookup
        int32_t sin_val = sin_lookup(angle);
        int32_t cos_val = cos_lookup(angle);
        
        // Convert from fixed-point to pixel coordinates
        // TRIG_MAX_RATIO is the scale factor (typically 65536)
        int end_x = center.x + (sin_val * line_length) / TRIG_MAX_RATIO;
        int end_y = center.y - (cos_val * line_length) / TRIG_MAX_RATIO;  // Subtract because screen Y increases downward
        
        graphics_draw_line(ctx, center, GPoint(end_x, end_y));
    }
}

