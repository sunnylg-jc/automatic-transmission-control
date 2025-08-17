#include "../../include/states/NeutralState.h"
#include "../../include/Transmission.h"
#include <iostream>

void NeutralState::handle(Transmission& manager) {
    std::cout << "NEUTRAL STATE - No gear engaged, freewheeling" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // In neutral, throttle doesn't affect speed
    if (manager.getSpeed() > 0) {
        manager.simulateSpeedChange(-3.0); // Natural deceleration
    }
}

std::string NeutralState::getName() const {
    return "Neutral";
}


