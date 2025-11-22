#pragma once
#include "CellularTech.h"

/*
  NOTE (Assignment Verified):
  - 32 users per 200 kHz
  - 10 messages per user
  - Total bandwidth NOT given → ASSUMPTION = 1 MHz (1000 kHz)
  - Overhead per 100 messages NOT given → ASSUMPTION = 3
*/

class ThreeG : public CellularTech {
public:
    int usersPerChannel() override { return 32; }
    int messagesPerUser() override { return 10; }
    int totalBandwidth() override { return 1000; }  // ASSUMPTION: 1 MHz
    int channelSize() override { return 200; }      // 200 kHz
    int antennas() override { return 1; }
    int overheadPer100Messages() override { return 3; } // ASSUMPTION
};
