// main.cpp
#include "PolygonStreamClient.h"
#include <iostream>

int main() {
    const std::string apiKey = "YOUR_POLYGON_API_KEY";
    PolygonStreamClient client(apiKey);

    // Register callback to process incoming data
    client.setDataCallback([](const std::string& jsonData) {
        std::cout << "Received: " << jsonData << std::endl;
        // Here call JSON parser and update your market data cache
    });

    client.connect();
    client.subscribeToTrades("AAPL");

    // Keep the application running to listen continuously
    while(true) {
        // Event loop or just sleep
    }

    return 0;
}
