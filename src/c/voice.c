#include "voice.h"
#include "coms.h"
#include "gallery.h"

void dictation_start(void) {
    // Create dictation session with buffer size
    s_dictation_session = dictation_session_create(sizeof(s_dictation_text),
                                                    dictation_session_callback, 
                                                    NULL);
    
    // Start the session
    dictation_session_start(s_dictation_session);
}

void dictation_session_callback(DictationSession *session, DictationSessionStatus status,
                                 char *transcription, void *context) {
    
    if (status == DictationSessionStatusSuccess) {
        // Copy the transcription to our buffer
        snprintf(s_dictation_text, sizeof(s_dictation_text), "%s", transcription);
        
        // Display it in the gallery
        // gallery_item_create(s_dictation_text, GALLERY_TEXT_OUT);
        
        // Send to phone
        sendMessage(s_dictation_text);
        
        APP_LOG(APP_LOG_LEVEL_INFO, "Dictation success: %s", s_dictation_text);
    } else {
        // Handle errors
        APP_LOG(APP_LOG_LEVEL_ERROR, "Dictation failed with status: %d", (int)status);
    }
    
    // IMPORTANT: Clean up the session after use
    dictation_session_destroy(s_dictation_session);
    s_dictation_session = NULL;
}

