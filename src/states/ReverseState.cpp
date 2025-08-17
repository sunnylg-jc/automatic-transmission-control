#include "../../include/states/ReverseState.h"
#include "../../include/Transmission.h"
#include <iostream>

void ReverseState::handle(Transmission& manager) {
    std::cout << "REVERSE STATE - Vehicle moving backward" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Simulate reverse movement
    if (manager.getThrottle() > 0) {
        manager.simulateSpeedChange(-5.0); // Reverse speed increase
    } else {
        manager.simulateSpeedChange(-2.0); // Natural deceleration
    }
}

std::string ReverseState::getName() const {
    return "Reverse";
}


