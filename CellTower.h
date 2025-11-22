#pragma once
#include <vector>
#include <stdexcept>
#include "UserDevice.h"
#include "CellularTech.h"

/*
  NOTE:
  Models the frequency-based limit of a cell tower.

  Channels = (bandwidth / channelSize) * antennas
  Users per channel = usersPerChannel()

  Project requirement matched:
    - “another limit is the number of users that can be 
       accommodated per frequency”
    - “identify the users occupying a specific frequency”
*/

class CellTower {
private:
    int usersPerChannel_;
    int channelSize_;
    int bandwidth_;
    int antennas_;

    std::vector<UserDevice*> activeUsers;  // only admitted users

public:
    CellTower(CellularTech& tech);

    int frequencyLimit() const;                   // max possible users by spectrum
    void admitUser(UserDevice* user);             // push user into active list
    std::vector<UserDevice*> getUsersInChannel(int index); // channel user list
};
