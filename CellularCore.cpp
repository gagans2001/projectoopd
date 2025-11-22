#include "CellularCore.h"

CellularCore::CellularCore(int limit) : maxMessagesPerCore(limit) {
    if (limit <= 0)
        throw std::invalid_argument("Core message capacity must be > 0");
}

int CellularCore::computeUserLimit(CellularTech& tech) {
    int msgUser = tech.messagesPerUser();
    int overhead = tech.overheadPer100Messages();

    double msgWithOverhead = msgUser * (1.0 + overhead / 100.0);

    return static_cast<int>(maxMessagesPerCore / msgWithOverhead);
}

int CellularCore::coresNeededFor(CellularTech& tech, int users) {
    int msg = tech.messagesPerUser();
    int overhead = tech.overheadPer100Messages();

    double total = users * msg;
    double extra = (total / 100.0) * overhead;

    return std::ceil((total + extra) / maxMessagesPerCore);
}
