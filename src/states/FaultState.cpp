#include "../../include/states/FaultState.h"
#include "../../include/Transmission.h"
#include <iostream>

FaultState::FaultState(const std::string& message, bool recoverable) 
    : faultMessage(message), canRecover(recoverable) {
}

void FaultState::handle(Transmission& manager) {
    std::cout << "TRANSMISSION FAULT 🚨" << std::endl;
    std::cout << "Fault: " << faultMessage << std::endl;
    std::cout << "Recoverable: " << (canRecover ? "Yes" : "No") << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Set fault flag in transmission
    manager.setFault(true);
    
    // In fault state, reduce speed for safety
    if (manager.getSpeed() > 0) {
        manager.simulateSpeedChange(-5.0); // Emergency deceleration
    }
    
    // Simulate fault recovery if recoverable
    if (canRecover && manager.getSpeed() == 0) {
        std::cout << "Fault condition cleared. Ready for recovery." << std::endl;
    }
}

std::string FaultState::getName() const {
    return "Fault";
}

void FaultState::setFaultMessage(const std::string& message) {
    faultMessage = message;
}

void FaultState::setRecoverable(bool recoverable) {
    canRecover = recoverable;
}

bool FaultState::isRecoverable() const {
    return canRecover;
}

std::string FaultState::getFaultMessage() const {
    return faultMessage;
}


