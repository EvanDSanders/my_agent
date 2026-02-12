/******/ (function(modules) { // webpackBootstrap
/******/ 	// The module cache
/******/ 	var installedModules = {};
/******/
/******/ 	// The require function
/******/ 	function __webpack_require__(moduleId) {
/******/
/******/ 		// Check if module is in cache
/******/ 		if(installedModules[moduleId])
/******/ 			return installedModules[moduleId].exports;
/******/
/******/ 		// Create a new module (and put it into the cache)
/******/ 		var module = installedModules[moduleId] = {
/******/ 			exports: {},
/******/ 			id: moduleId,
/******/ 			loaded: false
/******/ 		};
/******/
/******/ 		// Execute the module function
/******/ 		modules[moduleId].call(module.exports, module, module.exports, __webpack_require__);
/******/
/******/ 		// Flag the module as loaded
/******/ 		module.loaded = true;
/******/
/******/ 		// Return the exports of the module
/******/ 		return module.exports;
/******/ 	}
/******/
/******/
/******/ 	// expose the modules object (__webpack_modules__)
/******/ 	__webpack_require__.m = modules;
/******/
/******/ 	// expose the module cache
/******/ 	__webpack_require__.c = installedModules;
/******/
/******/ 	// __webpack_public_path__
/******/ 	__webpack_require__.p = "";
/******/
/******/ 	// Load entry module and return exports
/******/ 	return __webpack_require__(0);
/******/ })
/************************************************************************/
/******/ ([
/* 0 */
/***/ (function(module, exports, __webpack_require__) {

	__webpack_require__(1);
	module.exports = __webpack_require__(2);


/***/ }),
/* 1 */
/***/ (function(module, exports) {

	/**
	 * Copyright 2024 Google LLC
	 *
	 * Licensed under the Apache License, Version 2.0 (the "License");
	 * you may not use this file except in compliance with the License.
	 * You may obtain a copy of the License at
	 *
	 *     http://www.apache.org/licenses/LICENSE-2.0
	 *
	 * Unless required by applicable law or agreed to in writing, software
	 * distributed under the License is distributed on an "AS IS" BASIS,
	 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
	 * See the License for the specific language governing permissions and
	 * limitations under the License.
	 */
	
	(function(p) {
	  if (!p === undefined) {
	    console.error('Pebble object not found!?');
	    return;
	  }
	
	  // Aliases:
	  p.on = p.addEventListener;
	  p.off = p.removeEventListener;
	
	  // For Android (WebView-based) pkjs, print stacktrace for uncaught errors:
	  if (typeof window !== 'undefined' && window.addEventListener) {
	    window.addEventListener('error', function(event) {
	      if (event.error && event.error.stack) {
	        console.error('' + event.error + '\n' + event.error.stack);
	      }
	    });
	  }
	
	})(Pebble);


/***/ }),
/* 2 */
/***/ (function(module, exports, __webpack_require__) {

	var Agent = __webpack_require__(3);
	var Watch = __webpack_require__(4);
	
	
	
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


/***/ }),
/* 3 */
/***/ (function(module, exports) {

	const token = Pebble.getAccountToken();
	
	var latitude = 0;
	var longitude = 0;
	var messageCallback = null;
	
	function setMessageCallback(callback) {
	    messageCallback = callback;
	}
	
	function getUpdateLoop(response, userCallback) {
	    console.log(`AgentComs :: Update: ${JSON.stringify(response)}`);
	    if (response.type !== "Finished") {
	        getUpdate(getUpdateLoop, userCallback);
	        if (userCallback) {
	            userCallback(response);
	        }
	    } else {
	        console.log("Done");
	        if (userCallback) {
	            userCallback(response);
	        }
	    }
	}
	
	function sendMessage(message) {
	
	    getUpdate(getUpdateLoop, messageCallback);
	    
	    // WebSocket is not supported on iOS Pebble app, use HTTP instead
	    
	    // Move all payload to URL query parameters. There should be no payload/body.
	    // Flask server expects: token, text, lat, lon
	    const AgentServer = `http://expressgameserver:5000/pebble-agent/v2/request`
	        + `?token=${encodeURIComponent(token)}`
	        + `&text=${encodeURIComponent(message)}`
	        + `&lat=${encodeURIComponent(latitude)}`
	        + `&lon=${encodeURIComponent(longitude)}`;
	
	    console.log(`Sending to ${AgentServer}`);
	    
	    var xhr = new XMLHttpRequest();
	    xhr.open('POST', AgentServer, true);
	    
	    xhr.onload = function() {
	        if (xhr.status >= 200 && xhr.status < 300) {
	            console.log(`SUCCESS: ${xhr.responseText}`);
	            try {
	                var response = JSON.parse(xhr.responseText);
	                console.log(`Response: ${JSON.stringify(response)}`);
	                // Handle response here - maybe send to watch via Pebble.sendAppMessage()
	            } catch (e) {
	                console.log(`Response (not JSON): ${xhr.responseText}`);
	            }
	        } else {
	            console.log(`ERROR: HTTP ${xhr.status} - ${xhr.statusText}`);
	        }
	    };
	    
	    xhr.onerror = function() {
	        console.log(`ERROR: Network request failed`);
	    };
	    
	    xhr.ontimeout = function() {
	        console.log(`ERROR: Request timed out`);
	    };
	    
	    xhr.timeout = 30000; // 30 second timeout
	    xhr.send(); // POST with no body - all data in query params
	}
	
	
	function getUpdate(callback, userCallback) {
	    // Long polling: Send request and wait for server response
	    // Token must be in query params to match Flask server expectation
	    const AgentServer = "http://expressgameserver:5000/pebble-agent/v2/update?token=" + encodeURIComponent(token);
	    
	    console.log(`Long polling: ${AgentServer}`);
	    
	    var xhr = new XMLHttpRequest();
	    xhr.open('GET', AgentServer, true);
	    
	    xhr.onload = function() {
	        if (xhr.status >= 200 && xhr.status < 300) {
	            // console.log(`Long poll response: ${xhr.responseText}`);
	            try {
	                var response = JSON.parse(xhr.responseText);
	                // console.log(`Parsed response: ${JSON.stringify(response)}`);
	                
	                // Call the callback with the response and userCallback
	                if (callback) {
	                    callback(response, userCallback);
	                }
	            } catch (e) {
	                console.log(`Failed to parse response: ${e.message}`);
	                if (callback) {
	                    callback(new Error('Invalid JSON response'), userCallback);
	                }
	            }
	        } else {
	            console.log(`Long poll error: HTTP ${xhr.status} - ${xhr.statusText}`);
	            if (callback) {
	                callback(new Error('HTTP ' + xhr.status + ': ' + xhr.statusText), userCallback);
	            }
	        }
	    };
	    
	    xhr.onerror = function() {
	        console.log(`Long poll network error`);
	        if (callback) {
	            callback(new Error('Network request failed'), userCallback);
	        }
	    };
	    
	    xhr.ontimeout = function() {
	        console.log(`Long poll timeout`);
	        if (callback) {
	            callback(new Error('Request timed out'), userCallback);
	        }
	    };
	    
	    xhr.timeout = 30000; // 30 second timeout for long polling
	    xhr.send(); // GET request has no body
	}
	
	
	
	const options = {
	    enableHighAccuracy: true,
	    timeout: 5000,
	    maximumAge: 0,
	};
	
	function success(pos) {
	    const crd = pos.coords;
	    latitude = crd.latitude;
	    longitude = crd.longitude;
	    console.log(`Latitude : ${crd.latitude}`);
	    console.log(`Longitude: ${crd.longitude}`);
	    console.log(`More or less ${crd.accuracy} meters.`);
	    // Agent.setLocation(crd.latitude, crd.longitude);
	    // Watch.setLocation(crd.latitude, crd.longitude);
	
	}
	
	function error(err) {
	    console.warn(`ERROR(${err.code}): ${err.message}`);
	}
	
	function whereAreWe() {
	    navigator.geolocation.getCurrentPosition(success, error, options);
	}
	
	
	
	
	// Export functions for use in other modules
	module.exports = {
	    sendMessage: sendMessage,
	    getUpdate: getUpdate,
	    getUpdateLoop: getUpdateLoop,
	    whereAreWe: whereAreWe,
	    setMessageCallback: setMessageCallback
	};


/***/ }),
/* 4 */
/***/ (function(module, exports, __webpack_require__) {

	
	// Import message keys for numeric key values
	var messageKeys = __webpack_require__(5);
	var Agent = __webpack_require__(3);
	
	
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

/***/ }),
/* 5 */
/***/ (function(module, exports) {

	module.exports = {"AgentMessage":10003,"AgentStart":10000,"AgentStop":10001,"AgentTool":10002,"UserMessage":10004,"UserStop":10005}

/***/ })
/******/ ]);
//# sourceMappingURL=pebble-js-app.js.map