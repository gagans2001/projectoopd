#pragma once

/*
  NOTE:
  Abstract base class for all cellular technologies (2G, 3G, 4G, 5G).
  Ensures strong use of inheritance and polymorphism.

  Each technology MUST implement:
    - usersPerChannel()
    - messagesPerUser()
    - totalBandwidth()
    - channelSize()
    - antennas()
    - overheadPer100Messages()
*/

class CellularTech {
public:
    virtual int usersPerChannel() = 0;
    virtual int messagesPerUser() = 0;
    virtual int totalBandwidth() = 0;   // in kHz
    virtual int channelSize() = 0;      // in kHz
    virtual int antennas() = 0;
    virtual int overheadPer100Messages() = 0;

    virtual ~CellularTech() {}
};
