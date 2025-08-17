#include "../../include/states/ParkState.h"
#include "../../include/Transmission.h"
#include <iostream>

void ParkState::handle(Transmission& manager) {
    std::cout << "PARK STATE - Transmission locked, vehicle stationary" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
}

std::string ParkState::getName() const {
    return "Park";
}


