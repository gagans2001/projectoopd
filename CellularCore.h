#pragma once
#include <cmath>
#include <stdexcept>
#include "CellularTech.h"

/*
  NOTE:
  Models the CORE LIMIT of the network.
  Each core can only process a certain number of messages.

  Limits depend on:
    - messages per user (protocol dependent)
    - overhead per 100 messages (protocol dependent)
    - maxMessagesPerCore (constructor argument, ASSUMED = 50,000)

  Matches the project requirement:
  “amount of overhead generated per 100 messages imposes a limit on
   the number of user devices.”
*/

class CellularCore {
private:
    int maxMessagesPerCore;

public:
    CellularCore(int limit);

    int computeUserLimit(CellularTech& tech);
    int coresNeededFor(CellularTech& tech, int users);
};
