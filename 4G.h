#pragma once
#include "CellularTech.h"

/*
  NOTE (Assignment Verified):
  - OFDM splits into smaller subchannels
  - 30 users per 10 kHz
  - 10 messages per user
  - Up to 4 antennas → allows channel reuse
  - Total bandwidth NOT given → ASSUMPTION = 1 MHz (1000 kHz)
  - Overhead per 100 messages NOT given → ASSUMPTION = 4
*/

class FourG : public CellularTech {
public:
    int usersPerChannel() override { return 30; }
    int messagesPerUser() override { return 10; }
    int totalBandwidth() override { return 1000; }  // ASSUMPTION: 1 MHz
    int channelSize() override { return 10; }       // 10 kHz subchannels
    int antennas() override { return 4; }           // channel reuse
    int overheadPer100Messages() override { return 4; } // ASSUMPTION
};
