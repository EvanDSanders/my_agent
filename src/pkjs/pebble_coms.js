
// Import message keys for numeric key values
var messageKeys = require('message_keys');
var Agent = require('./agent_coms.js');


// Receive messages from watch
Pebble.addEventListener('appmessage', function(e) {
    console.log('Received message from watch:', JSON.stringify(e.payload));
    
    if (e.payload.UserMessage) {
        let userText = e.payload.UserMessage;
        // Send to your backend server
        Agent.sendMessage(userText);
    }
});

// Send messages to watch
function sendMessage(messageType, messageContent) {
    console.log('Sending to watch - Type: ' + messageType + ', Content: ' + messageContent);
    
    var message = {};
    // Map response types to message keys
    if (messageType === "Agent") {
        message[messageKeys.AgentMessage] = messageContent;
    } else if (messageType === "Tool") {
        if (messageContent === "searx_search_results") {
            messageContent = "SearXNG_Search"
        }
        message[messageKeys.AgentTool] = messageContent;
    } else if (messageType === "Finished") {
        message[messageKeys.AgentStop] = messageContent;
    } else {
        // Default to AgentMessage for unknown types
        message[messageKeys.AgentMessage] = messageContent;
    }
    
    Pebble.sendAppMessage(message, function() {
        console.log('Message sent successfully');
    }, function(e) {
        console.log('Message failed: ' + JSON.stringify(e));
    });
}

// Export for use in other modules
module.exports = {
    sendMessage: sendMessage
};