#include "../../include/states/ShutdownState.h"
#include "../../include/Transmission.h"
#include <iostream>

void ShutdownState::handle(Transmission& manager) {
    std::cout << "VEHICLE SHUTDOWN" << std::endl;
    std::cout << "Safely terminating transmission simulation..." << std::endl;
    std::cout << "Final Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Final Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Set shutdown flag in transmission
    manager.setShutdown(true);
    
    // Gradually reduce speed to zero
    if (manager.getSpeed() > 0) {
        manager.simulateSpeedChange(-10.0); // Rapid deceleration
    }
    
    std::cout << "Transmission safely shut down." << std::endl;
}

std::string ShutdownState::getName() const {
    return "Shutdown";
}
