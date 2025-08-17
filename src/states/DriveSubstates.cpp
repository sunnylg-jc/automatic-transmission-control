#include "../../include/states/DriveSubstates.h"
#include "../../include/Transmission.h"
#include <iostream>

// FirstGear implementation
void FirstGear::handle(Transmission& manager) {
    std::cout << "FIRST GEAR - Low speed, high torque" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Simulate acceleration in first gear
    if (manager.getThrottle() > 0) {
        manager.simulateSpeedChange(8.0); // Strong acceleration
    } else {
        manager.simulateSpeedChange(-2.0); // Deceleration
    }
}

std::string FirstGear::getName() const {
    return "First Gear";
}

std::string FirstGear::getGearName() const {
    return "1st";
}

bool FirstGear::shouldShiftUp(double speed, double throttle) const {
    return speed > 15.0 && throttle > 30.0; // Shift up at 15 km/h with sufficient throttle
}

bool FirstGear::shouldShiftDown(double speed, double throttle) const {
    return speed < 5.0; // Shift down below 5 km/h
}

// SecondGear implementation
void SecondGear::handle(Transmission& manager) {
    std::cout << "SECOND GEAR - Mid-low speed" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Simulate acceleration in second gear
    if (manager.getThrottle() > 0) {
        manager.simulateSpeedChange(6.0); // Moderate acceleration
    } else {
        manager.simulateSpeedChange(-2.0); // Deceleration
    }
}

std::string SecondGear::getName() const {
    return "Second Gear";
}

std::string SecondGear::getGearName() const {
    return "2nd";
}

bool SecondGear::shouldShiftUp(double speed, double throttle) const {
    return speed > 30.0 && throttle > 25.0; // Shift up at 30 km/h
}

bool SecondGear::shouldShiftDown(double speed, double throttle) const {
    return speed < 10.0; // Shift down below 10 km/h
}

// ThirdGear implementation
void ThirdGear::handle(Transmission& manager) {
    std::cout << "THIRD GEAR - Mid-high speed" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Simulate acceleration in third gear
    if (manager.getThrottle() > 0) {
        manager.simulateSpeedChange(4.0); // Moderate acceleration
    } else {
        manager.simulateSpeedChange(-2.0); // Deceleration
    }
}

std::string ThirdGear::getName() const {
    return "Third Gear";
}

std::string ThirdGear::getGearName() const {
    return "3rd";
}

bool ThirdGear::shouldShiftUp(double speed, double throttle) const {
    return speed > 50.0 && throttle > 20.0; // Shift up at 50 km/h
}

bool ThirdGear::shouldShiftDown(double speed, double throttle) const {
    return speed < 25.0; // Shift down below 25 km/h
}

// FourthGear implementation
void FourthGear::handle(Transmission& manager) {
    std::cout << "FOURTH GEAR - Higher speed cruising" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Simulate acceleration in fourth gear
    if (manager.getThrottle() > 0) {
        manager.simulateSpeedChange(3.0); // Gentle acceleration
    } else {
        manager.simulateSpeedChange(-2.0); // Deceleration
    }
}

std::string FourthGear::getName() const {
    return "Fourth Gear";
}

std::string FourthGear::getGearName() const {
    return "4th";
}

bool FourthGear::shouldShiftUp(double speed, double throttle) const {
    return speed > 80.0 && throttle > 15.0; // Shift up at 80 km/h
}

bool FourthGear::shouldShiftDown(double speed, double throttle) const {
    return speed < 45.0; // Shift down below 45 km/h
}

// Overdrive implementation
void Overdrive::handle(Transmission& manager) {
    std::cout << "OVERDRIVE - Highest speed, fuel-efficient" << std::endl;
    std::cout << "Speed: " << manager.getSpeed() << " km/h" << std::endl;
    std::cout << "Throttle: " << manager.getThrottle() << "%" << std::endl;
    
    // Simulate acceleration in overdrive
    if (manager.getThrottle() > 0) {
        manager.simulateSpeedChange(2.0); // Very gentle acceleration
    } else {
        manager.simulateSpeedChange(-2.0); // Deceleration
    }
}

std::string Overdrive::getName() const {
    return "Overdrive";
}

std::string Overdrive::getGearName() const {
    return "OD";
}

bool Overdrive::shouldShiftUp(double speed, double throttle) const {
    return false; // Overdrive is the highest gear
}

bool Overdrive::shouldShiftDown(double speed, double throttle) const {
    return speed < 70.0; // Shift down below 70 km/h
}


