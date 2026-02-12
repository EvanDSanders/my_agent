# MyAgent 
## MyAgent app client for Pebble smartwatches.

MyAgent is a AI agent app for the Pebble smartwatches. It uses the dictation API to record user input via the microphone* and sends it to a remote AI server.

The AI agent will interpret the message and it's steps and responses will be streamed back in real time.

This is the client, see the server at https://github.com/EvanDSanders/my_agent_server.

*: Transcription is handled the Pebble Core app, the raw audio can not be sent to an external application. 

The mobile companion app needs to be able to access the server. For this I recommend TailScale, a virtual mesh network VPN, this will make server communication set up more easy and secure.

Note that the server target is currently hard-coded. You'll need to change this to your own server address before compiling the app.

Current capabilities: 
- Web search with SearXNG
- Typing text over SSH
- Getting weather via Open Weather Maps One Call API 3.0
- Reasoning with supported models (I.E. Qwen3)
