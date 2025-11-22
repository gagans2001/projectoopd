#pragma once
#include "CellularTech.h"

/*
  NOTE (Assignment Verified):
  - 16 users per 200 kHz (TDMA)
  - 5 data + 15 voice = 20 messages per user
  - 1 MHz total bandwidth
  - Overhead per 100 messages NOT provided → ASSUMPTION = 5
*/

class TwoG : public CellularTech {
public:
    int usersPerChannel() override { return 16; }
    int messagesPerUser() override { return 20; }
    int totalBandwidth() override { return 1000; }  // 1 MHz = 1000 kHz
    int channelSize() override { return 200; }      // 200 kHz
    int antennas() override { return 1; }
    int overheadPer100Messages() override { return 5; } // ASSUMPTION
};
