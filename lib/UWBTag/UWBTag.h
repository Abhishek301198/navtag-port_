#pragma once

#include <WiFi.h>
#include <WiFiClient.h>
#include "DWM3000.h"

// Tag-specific configuration
#define RST_PIN 27
#define CHIP_SELECT_PIN 4
#define NUM_ANCHORS 3 // Change this to scale the system
#define TAG_ID 10
#define FIRST_ANCHOR_ID 1 // Starting ID for anchors (1, 2, 3, ...)
#define FILTER_SIZE 30    // For median filter
#define MIN_DISTANCE 0
#define MAX_DISTANCE 1000.0

struct AnchorData
{
    int anchor_id; // Anchor ID

    // Timing measurements
    int t_roundA;
    int t_replyA;
    long long rx;
    long long tx;
    int clock_offset;

    // Distance measurements
    float distance;
    float distance_history[FILTER_SIZE];
    int history_index;
    float filtered_distance;

    // Signal quality metrics
    float signal_strength;    // RSSI in dBm
    float fp_signal_strength; // First Path RSSI in dBm
};

extern AnchorData anchors[NUM_ANCHORS];

extern const char *ssid;
extern const char *password;
extern const char *host;
extern const int port;
extern WiFiClient client;
extern bool wifiConnected;

void tag_setup();
void tag_loop();
