var Agent = require('./agent_coms.js');
var Watch = require('./pebble_coms.js');



Pebble.addEventListener("ready",
    function(e) {
        console.log("App Ready");
        
        Agent.whereAreWe();

        console.log("Starting long polling");
        Agent.setMessageCallback(newUpdate);
    }
);



function newUpdate(response) {
    console.log(`Index :: Update: ${JSON.stringify(response)}`);
    if (response && response.type && response.content) {
        Watch.sendMessage(response.type, response.content);
    }
}
