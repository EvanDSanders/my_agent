#pragma once

#include <pebble.h>

static int watch_height = 0;    

extern Layer *gallery_layer;
extern ScrollLayer *s_scroll_layer;
extern Layer *s_background_layer;

static int offset_y = 0;
static int scroll_offset = 0;

typedef enum {
    GALLERY_TEXT_IN,
    GALLERY_TEXT_OUT,
    GALLERY_TOOL,
    GALLERY_SEARCH,
    GALLERY_SPACER,
} GalleryType;

typedef struct {
    char *message;
    GalleryType type;
} GalleryItem;

static GBitmap *IN_BOUND_IMAGE;
static GBitmap *OUT_BOUND_IMAGE;
static GBitmap *SEARCH_IMAGE;
static GBitmap *TOOL_IMAGE;
static GBitmap *ERROR_IMAGE;    

void gallery_init(int height);
void gallery_item_create(char *message, GalleryType type);
void gallery_item_update_proc(Layer *layer, GContext *ctx);

void gallery_scroll_up(void);
void gallery_scroll_down(void);

void background_update_proc(Layer *layer, GContext *ctx);


int iclamp(int d, int min, int max);