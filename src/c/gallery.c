#include "gallery.h"

void gallery_init(int height) {
    watch_height = height;
    IN_BOUND_IMAGE = gbitmap_create_with_resource(RESOURCE_ID_IN_BOUND_IMAGE);
    OUT_BOUND_IMAGE = gbitmap_create_with_resource(RESOURCE_ID_OUT_BOUND_IMAGE);
    SEARCH_IMAGE = gbitmap_create_with_resource(RESOURCE_ID_SEARCH_IMAGE);
    TOOL_IMAGE = gbitmap_create_with_resource(RESOURCE_ID_TOOL_IMAGE);
    ERROR_IMAGE = gbitmap_create_with_resource(RESOURCE_ID_ERROR_IMAGE);
}

void gallery_item_create(char *message, GalleryType type) {
    Layer *item_layer;
    int height;
    if (type != GALLERY_SPACER) {
        static char prefix[5] = "    "; // Four spaces and null-terminator
        size_t msg_len = strlen(message);
        char *new_message = malloc(msg_len + 5); // 4 for spaces, 1 for null
        strcpy(new_message, prefix);
        strcpy(new_message + 4, message);
        message = new_message;
        
        GRect bounds = layer_get_bounds(gallery_layer);
        bounds.origin.x = 4;
        GSize size = graphics_text_layout_get_content_size(message, fonts_get_system_font(FONT_KEY_GOTHIC_14), bounds, GTextOverflowModeWordWrap, GTextAlignmentLeft);
        
        height = size.h + 4;
        
        item_layer = layer_create_with_data(GRect(0, offset_y, bounds.size.w, height), sizeof(GalleryItem));
    } else {
        GRect bounds = layer_get_bounds(gallery_layer);
        height = 15;
        item_layer = layer_create_with_data(GRect(0, offset_y, bounds.size.w, height), sizeof(GalleryItem));
    }

    GalleryItem *data = (GalleryItem*)layer_get_data(item_layer);
    data->message = message;
    data->type = type;

    layer_add_child(gallery_layer, item_layer);
    layer_set_update_proc(item_layer, gallery_item_update_proc);
    layer_mark_dirty(item_layer);

    offset_y += height;
    
    GSize bounds = scroll_layer_get_content_size(s_scroll_layer);
    scroll_layer_set_content_size(s_scroll_layer, GSize(bounds.w, offset_y));
    
    // Position background right after all content (offset_y is already incremented)
    layer_set_bounds(s_background_layer, GRect(0, offset_y + height, bounds.w, 200));
    layer_mark_dirty(s_background_layer);
}

void gallery_item_update_proc(Layer *layer, GContext *ctx) {
    GalleryItem *item = layer_get_data(layer);
    char *message = item->message;
    GalleryType type = item->type;
    GRect bounds = layer_get_bounds(layer);

    graphics_context_set_stroke_color(ctx, GColorBlack);
    graphics_context_set_text_color(ctx, GColorBlack);


    
    
    if (type != GALLERY_SPACER) {
        bounds.origin.x = 3;
        graphics_draw_text(ctx, message, fonts_get_system_font(FONT_KEY_GOTHIC_14), bounds, GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
        graphics_draw_line(ctx, GPoint(0, 1), GPoint(0, bounds.size.h-2));
        graphics_draw_line(ctx, GPoint(1, 2), GPoint(1, bounds.size.h-3));
        
        graphics_context_set_compositing_mode(ctx, GCompOpSet);
        
        GBitmap *image = ERROR_IMAGE;
        switch (type) {
            case GALLERY_TEXT_IN:       image = IN_BOUND_IMAGE;     break;
            case GALLERY_TEXT_OUT:      image = OUT_BOUND_IMAGE;    break;
            case GALLERY_TOOL:          image = TOOL_IMAGE;         break;
            case GALLERY_SEARCH:        image = SEARCH_IMAGE;       break;
            default: APP_LOG(APP_LOG_LEVEL_DEBUG, "Excuted code marked as unreachable!"); break;
        }
        graphics_draw_bitmap_in_rect(ctx, image, GRect(3, 4, 11, 11));
        
    } else {
        bounds.origin.y -= 3;
        graphics_draw_text(ctx, message, fonts_get_system_font(FONT_KEY_GOTHIC_14), bounds, GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
        graphics_draw_line(ctx, GPoint(0, 0), GPoint(bounds.size.w, 0));
        graphics_draw_line(ctx, GPoint(0, bounds.size.h - 1), GPoint(bounds.size.w, bounds.size.h - 1));
    }
}



void background_update_proc(Layer *layer, GContext *ctx) {
    GRect bounds = layer_get_bounds(layer);
    graphics_context_set_fill_color(ctx, GColorLightGray);
    graphics_fill_rect(ctx, GRect(0, 0, bounds.size.w, 200), 0, GCornerNone);
}


void gallery_scroll_up(void) {
    scroll_offset += 60;
    scroll_offset = iclamp(scroll_offset, -offset_y - STATUS_BAR_LAYER_HEIGHT + watch_height, 0);
    APP_LOG(APP_LOG_LEVEL_DEBUG, "scrolling up to %d", scroll_offset);
    scroll_layer_set_content_offset(s_scroll_layer, GPoint(0, scroll_offset), true);
}

void gallery_scroll_down(void) {
    scroll_offset -= 60;
    scroll_offset = iclamp(scroll_offset, -offset_y - STATUS_BAR_LAYER_HEIGHT + watch_height, 0);
    APP_LOG(APP_LOG_LEVEL_DEBUG, "scrolling down to %d", scroll_offset);
    scroll_layer_set_content_offset(s_scroll_layer, GPoint(0, scroll_offset), true);
}

int iclamp(int d, int min, int max) {
    const int t = d < min ? min : d;
    return t > max ? max : t;
}