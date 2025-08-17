#include "../../include/states/LowState.h"
#include "../../include/Transmission.h"
#include <iostream>

LowState::LowState() {
    // Start in first gear (restricted to 1st and 2nd)
    currentGearState = std::make_unique<FirstGear>();
    currentSpeed = 0.0;
    currentThrottle = 0.0;
}

void LowState::handle(Transmission& manager) {
    // Capture current speed and throttle for gear shifting logic
    currentSpeed = manager.getSpeed();
    currentThrottle = manager.getThrottle();
    
    std::cout << "LOW STATE - Low gear mode for engine braking ⚠" << std::endl;
    std::cout << "Current Gear: " << getCurrentGearName() << " (Restricted to 1st & 2nd)" << std::endl;
    std::cout << "Speed: " << currentSpeed << " km/h" << std::endl;
    std::cout << "Throttle: " << currentThrottle << "%" << std::endl;
    
    // Handle the current gear state
    if (currentGearState) {
        currentGearState->handle(manager);
        
        // Check if we need to shift gears (restricted shifting)
        shiftGear();
    }
}

std::string LowState::getName() const {
    return "Low";
}

void LowState::setGearState(std::unique_ptr<DriveGearState> newGearState) {
    if (newGearState) {
        // Only allow 1st and 2nd gears in Low mode
        if (newGearState->getGearName() == "1st" || newGearState->getGearName() == "2nd") {
            std::cout << "Shifting from " << getCurrentGearName() << " to " << newGearState->getGearName() << std::endl;
            currentGearState = std::move(newGearState);
        } else {
            std::cout << "Cannot shift to " << newGearState->getGearName() << " in Low mode" << std::endl;
        }
    }
}

std::string LowState::getCurrentGearName() const {
    if (currentGearState) {
        return currentGearState->getGearName();
    }
    return "Unknown";
}

void LowState::shiftGear() {
    if (!currentGearState) return;
    
    // Use the stored current speed and throttle values
    double speed = currentSpeed;
    double throttle = currentThrottle;
    
    std::cout << "Low mode gear check - Speed: " << speed << " km/h, Throttle: " << throttle << "%" << std::endl;
    
    // Check if we should shift up (only to 2nd gear)
    if (currentGearState->shouldShiftUp(speed, throttle) && currentGearState->getGearName() == "1st") {
        std::cout << "Low mode: Shifting up from 1st to 2nd gear" << std::endl;
        setGearState(std::make_unique<SecondGear>());
    }
    // Check if we should shift down (only to 1st gear)
    else if (currentGearState->shouldShiftDown(speed, throttle) && currentGearState->getGearName() == "2nd") {
        std::cout << "Low mode: Shifting down from 2nd to 1st gear" << std::endl;
        setGearState(std::make_unique<FirstGear>());
    }
}


