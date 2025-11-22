#include "UserDevice.h"

UserDevice::UserDevice(int id) : userID(id) {
    if (id < 0) 
        throw std::invalid_argument("User ID cannot be negative");
}

int UserDevice::getID() const {
    return userID;
}
