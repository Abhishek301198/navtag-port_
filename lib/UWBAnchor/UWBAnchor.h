#pragma once

#include <Arduino.h>
#include <SPI.h>
#include "DWM3000.h"

// Anchor-specific configuration
#define RST_PIN 27
#define CHIP_SELECT_PIN 4
#define ANCHOR_ID 1
#define RESPONSE_TIMEOUT_MS 10 // Maximum time to wait for a response
#define MAX_RETRIES 3

void resetRadio();
void anchor_setup();
void anchor_loop();
