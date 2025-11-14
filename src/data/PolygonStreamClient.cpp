// PolygonStreamClient.cpp
#include "PolygonStreamClient.h"
#include <iostream>

// Constructor
PolygonStreamClient::PolygonStreamClient(const std::string& apiKey)
    : _apiKey(apiKey) 
{
    // setup websocket client
}

void PolygonStreamClient::connect() {
    // Connect to wss://socket.polygon.io/stocks
    // Send auth message
    sendMessage("{\"action\":\"auth\",\"params\":\"" + _apiKey + "\"}");
}

void PolygonStreamClient::subscribeToTrades(const std::string& ticker) {
    sendMessage("{\"action\":\"subscribe\",\"params\":\"T." + ticker + "\"}");
}

void PolygonStreamClient::setDataCallback(DataCallback cb) {
    _dataCallback = cb;
}

void PolygonStreamClient::onMessageReceived(const std::string& message) {
    if (_dataCallback) {
        _dataCallback(message);
    }
}

void PolygonStreamClient::sendMessage(const std::string& message) {
    // Code to send message over websocket connection
}
