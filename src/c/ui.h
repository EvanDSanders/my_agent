#pragma once

#include <pebble.h>

static float x = 0;
static int   p = 0;

static bool s_running;

Layer *s_spinner_layer;

extern Layer *gallery_layer;

void agent_start(void);
void agent_stop(void);

void spinner_update_proc(Layer *layer, GContext *ctx);


