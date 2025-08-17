#include "../../include/states/DriveState.h"
#include "../../include/Transmission.h"
#include <iostream>

DriveState::DriveState() {
    // Start in first gear
    currentGearState = std::make_unique<FirstGear>();
}

void DriveState::handle(Transmission& manager) {
    std::cout << "DRIVE STATE - Automatic gear shifting" << std::endl;
    std::cout << "Current Gear: " << getCurrentGearName() << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Handle the current gear state
    if (currentGearState) {
        currentGearState->handle(manager);
        
        // Check if we need to shift gears
        shiftGear();
    }
}

std::string DriveState::getName() const {
    return "Drive";
}

void DriveState::setGearState(std::unique_ptr<DriveGearState> newGearState) {
    if (newGearState) {
        std::cout << "Shifting from " << getCurrentGearName() << " to " << newGearState->getGearName() << std::endl;
        currentGearState = std::move(newGearState);
    }
}

std::string DriveState::getCurrentGearName() const {
    if (currentGearState) {
        return currentGearState->getGearName();
    }
    return "Unknown";
}

void DriveState::shiftGear() {
    if (!currentGearState) return;
    
    // Get current speed and throttle from the transmission
    // Note: This would need to be passed from the handle method
    // For now, we'll use placeholder values
    double speed = 0.0;
    double throttle = 0.0;
    
    // Check if we should shift up
    if (currentGearState->shouldShiftUp(speed, throttle)) {
        if (currentGearState->getGearName() == "1st") {
            setGearState(std::make_unique<SecondGear>());
        } else if (currentGearState->getGearName() == "2nd") {
            setGearState(std::make_unique<ThirdGear>());
        } else if (currentGearState->getGearName() == "3rd") {
            setGearState(std::make_unique<FourthGear>());
        } else if (currentGearState->getGearName() == "4th") {
            setGearState(std::make_unique<Overdrive>());
        }
    }
    // Check if we should shift down
    else if (currentGearState->shouldShiftDown(speed, throttle)) {
        if (currentGearState->getGearName() == "OD") {
            setGearState(std::make_unique<FourthGear>());
        } else if (currentGearState->getGearName() == "4th") {
            setGearState(std::make_unique<ThirdGear>());
        } else if (currentGearState->getGearName() == "3rd") {
            setGearState(std::make_unique<SecondGear>());
        } else if (currentGearState->getGearName() == "2nd") {
            setGearState(std::make_unique<FirstGear>());
        }
    }
}
