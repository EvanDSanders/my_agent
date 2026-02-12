#pragma once

#include <pebble.h>



static DictationSession *s_dictation_session;
static char s_dictation_text[512];

void dictation_start(void);

void dictation_session_callback(DictationSession *session, DictationSessionStatus status,
    char *transcription, void *context);
