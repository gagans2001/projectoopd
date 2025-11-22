#pragma once
#include <stdexcept>

/*
  NOTE:
  Represents a single user device in the network.
  Demonstrates data hiding by keeping userID private.
*/

class UserDevice {
private:
    int userID;

public:
    UserDevice(int id);

    int getID() const;
};
