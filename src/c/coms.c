#include "coms.h"
#include "gallery.h"
#include "ui.h"
#include <string.h>


// Send a message to the phone
void sendMessage(char *text) {
    DictionaryIterator *iter;
    app_message_outbox_begin(&iter);
    dict_write_cstring(iter, MESSAGE_KEY_UserMessage, text);
    app_message_outbox_send();
    
    gallery_item_create(text, GALLERY_TEXT_OUT);
}

// Receive messages from phone
void inbox_received_callback(DictionaryIterator *iterator, void *context) {
    APP_LOG(APP_LOG_LEVEL_INFO, "inbox_received_callback called!");
    light_enable_interaction();
    
    // Check for regular Agent messages (Started, Reasoning, Responding, etc.)
    Tuple *agent_message = dict_find(iterator, MESSAGE_KEY_AgentMessage);
    if (agent_message) {
        char *message = agent_message->value->cstring;
        APP_LOG(APP_LOG_LEVEL_INFO, "AgentMessage: %s", message);
        
        if (strcmp(message, "Started") == 0) {
            agent_start();
            // gallery_item_create(message, GALLERY_TEXT_IN);
        } else if (strcmp(message, "Reasoning") == 0) {
            gallery_item_create(message, GALLERY_TEXT_IN);
        } else if (strcmp(message, "Responding") == 0) {
            gallery_item_create(message, GALLERY_TEXT_IN);
        } else {
            // Default: assume it's the final response text
            gallery_item_create(message, GALLERY_TEXT_IN);
        }
        return;
    }
    
    // Check for Tool messages
    Tuple *tool_message = dict_find(iterator, MESSAGE_KEY_AgentTool);
    if (tool_message) {
        char *message = tool_message->value->cstring;
        APP_LOG(APP_LOG_LEVEL_INFO, "AgentTool: %s", message);
        gallery_item_create(message, strcmp(message, "SearXNG_Search") == 0 ? GALLERY_SEARCH : GALLERY_TOOL);
        return;
    }
    
    // Check for Stop/Finished messages
    Tuple *stop_message = dict_find(iterator, MESSAGE_KEY_AgentStop);
    if (stop_message) {
        char *message = stop_message->value->cstring;
        APP_LOG(APP_LOG_LEVEL_INFO, "AgentStop: %s", message);
        agent_stop();
        gallery_item_create(message, GALLERY_TEXT_IN);
        return;
    }
    
    APP_LOG(APP_LOG_LEVEL_INFO, "No recognized message keys found");
}

void inbox_dropped_callback(AppMessageResult reason, void *context) {
    APP_LOG(APP_LOG_LEVEL_INFO, "Inbox dropped: %d", reason);
}

void outbox_failed_callback(DictionaryIterator *iterator, AppMessageResult reason, void *context) {
    APP_LOG(APP_LOG_LEVEL_INFO, "Outbox failed: %d", reason);
}

void outbox_sent_callback(DictionaryIterator *iterator, void *context) {
    APP_LOG(APP_LOG_LEVEL_INFO, "Outbox sent successfully");
}