#pragma once

#include <DHT.h>

#include <string>

constexpr uint8_t LED_PIN = 38;
constexpr uint8_t DHT22_PIN = 4;
constexpr uint8_t DHT22_TYPE = DHT22;

constexpr uint8_t RELAY_PIN = 5;

constexpr uint8_t BUTTON_ON_PIN = 6;
constexpr uint8_t BUTTON_OFF_PIN = 7;

// const std::string WIFI_SSID = "8bitbunny";
// const std::string WIFI_PASSWORD = "ass4trash";
const std::string WIFI_SSID = "PIZZAGATE";
const std::string WIFI_PASSWORD = "makeartnotwar";
const uint32_t WIFI_TIMEOUT = 10;

constexpr uint16_t WEB_SERVER_PORT = 80;
