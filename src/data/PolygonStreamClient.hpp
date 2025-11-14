#pragma once
#include <websocketpp/config/asio_no_tls_client.hpp>
#include <websocketpp/client.hpp>
#include <nlohmann/json.hpp>
#include <functional>
#include <string>
#include <iostream>
#include <thread>
#include <mutex>

using json = nlohmann::json;
using websocketpp::connection_hdl;

class PolygonStreamClient {
public:
    using DataCallback = std::function<void(const json&)>;

    explicit PolygonStreamClient(const std::string& apiKey);
    ~PolygonStreamClient();

    void connect();
    void subscribeToTrades(const std::string& ticker);
    void setDataCallback(DataCallback callback);
    void close();

private:
    using client = websocketpp::client<websocketpp::config::asio_client>;

    client wsClient;
    websocketpp::connection_hdl connectionHandle;
    std::string apiKey;
    DataCallback dataCallback;
    std::thread asioThread;
    std::mutex connectionMutex;
    bool connected = false;

    void onOpen(connection_hdl hdl);
    void onMessage(connection_hdl, client::message_ptr msg);
    void onClose(connection_hdl);
    void onFail(connection_hdl);
};
