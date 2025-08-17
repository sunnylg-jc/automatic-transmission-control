#include "../../include/states/DriveState.h"
#include "../../include/Transmission.h"
#include <iostream>

DriveState::DriveState() {
    // Start in first gear
    currentGearState = std::make_unique<FirstGear>();
    currentSpeed = 0.0;
    currentThrottle = 0.0;
}

void DriveState::handle(Transmission& manager) {
    // Capture current speed and throttle for gear shifting logic
    currentSpeed = manager.getSpeed();
    currentThrottle = manager.getThrottle();
    
    std::cout << "DRIVE STATE - Automatic gear shifting" << std::endl;
    std::cout << "Current Gear: " << getCurrentGearName() << std::endl;
    std::cout << "Speed: " << currentSpeed << " km/h" << std::endl;
    std::cout << "Throttle: " << currentThrottle << "%" << std::endl;
    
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
    
    // Use the stored current speed and throttle values
    double speed = currentSpeed;
    double throttle = currentThrottle;
    
    std::cout << "Checking gear shift - Speed: " << speed << " km/h, Throttle: " << throttle << "%" << std::endl;
    
    // Check if we should shift up
    if (currentGearState->shouldShiftUp(speed, throttle)) {
        if (currentGearState->getGearName() == "1st") {
            std::cout << "Shifting up from 1st to 2nd gear" << std::endl;
            setGearState(std::make_unique<SecondGear>());
        } else if (currentGearState->getGearName() == "2nd") {
            std::cout << "Shifting up from 2nd to 3rd gear" << std::endl;
            setGearState(std::make_unique<ThirdGear>());
        } else if (currentGearState->getGearName() == "3rd") {
            std::cout << "Shifting up from 3rd to 4th gear" << std::endl;
            setGearState(std::make_unique<FourthGear>());
        } else if (currentGearState->getGearName() == "4th") {
            std::cout << "Shifting up from 4th to Overdrive" << std::endl;
            setGearState(std::make_unique<Overdrive>());
        }
    }
    // Check if we should shift down
    else if (currentGearState->shouldShiftDown(speed, throttle)) {
        if (currentGearState->getGearName() == "OD") {
            std::cout << "Shifting down from Overdrive to 4th gear" << std::endl;
            setGearState(std::make_unique<FourthGear>());
        } else if (currentGearState->getGearName() == "4th") {
            std::cout << "Shifting down from 4th to 3rd gear" << std::endl;
            setGearState(std::make_unique<ThirdGear>());
        } else if (currentGearState->getGearName() == "3rd") {
            std::cout << "Shifting down from 3rd to 2nd gear" << std::endl;
            setGearState(std::make_unique<SecondGear>());
        } else if (currentGearState->getGearName() == "2nd") {
            std::cout << "Shifting down from 2nd to 1st gear" << std::endl;
            setGearState(std::make_unique<FirstGear>());
        }
    }
}
