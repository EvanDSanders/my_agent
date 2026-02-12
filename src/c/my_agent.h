#pragma once

#include <pebble.h>

static Window *s_window;

Layer *gallery_layer;
ScrollLayer *s_scroll_layer;
Layer *s_background_layer;

static StatusBarLayer *s_status_layer;
extern Layer *s_spinner_layer;
