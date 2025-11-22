#include "CellTower.h"

CellTower::CellTower(CellularTech& tech)
    : usersPerChannel_(tech.usersPerChannel()),
      channelSize_(tech.channelSize()),
      bandwidth_(tech.totalBandwidth()),
      antennas_(tech.antennas()) {}


int CellTower::frequencyLimit() const {
    int channels = (bandwidth_ / channelSize_) * antennas_;
    return channels * usersPerChannel_;
}


void CellTower::admitUser(UserDevice* user) {
    if (!user)
        throw std::invalid_argument("Cannot admit a null user pointer.");

    activeUsers.push_back(user);
}


std::vector<UserDevice*> CellTower::getUsersInChannel(int index) {
    if (index < 0)
        throw std::invalid_argument("Channel index cannot be negative.");

    std::vector<UserDevice*> result;
    int start = index * usersPerChannel_;

    for (int i = start; i < start + usersPerChannel_ && i < (int)activeUsers.size(); i++)
        result.push_back(activeUsers[i]);

    return result;
}
