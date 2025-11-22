#pragma once
#include "CellularTech.h"

/*
  NOTE (Assignment Verified):
  - Additional 10 MHz spectrum at 1800 MHz → 10,000 kHz total
  - Supports ONLY 30 users per 1 MHz (THIS IS A TOTAL LIMIT, NOT per antenna)
    → So antennas DO NOT multiply user capacity here.
  - Massive MIMO with up to 16 antennas (affects data rate, NOT user count)
  - Messages/user NOT given → ASSUMPTION = 10
  - Overhead per 100 messages NOT given → ASSUMPTION = 8
*/

class FiveG : public CellularTech {
public:
    int usersPerChannel() override { return 30; }     // 30 users per 1 MHz

    int messagesPerUser() override { return 10; }     // ASSUMPTION

    int totalBandwidth() override { return 10000; }   // 10 MHz = 10,000 kHz
    int channelSize() override { return 1000; }       // 1 MHz channels

    // IMPORTANT:
    // The project says "only 30 users per 1 MHz" → DO NOT scale with antennas
    int antennas() override { return 1; }             

    int overheadPer100Messages() override { return 8; } // ASSUMPTION
};
