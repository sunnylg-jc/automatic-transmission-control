#include "../include/Transmission.h"
#include "../include/states/ParkState.h"
#include "../include/states/DriveState.h"
#include "../include/states/LowState.h"
#include "../include/states/FaultState.h"
#include "../include/states/ShutdownState.h"
#include <iostream>
#include <cassert>

void testParkState() {
    std::cout << "Testing ParkState..." << std::endl;
    
    ParkState parkState;
    Transmission transmission;
    
    assert(parkState.getName() == "Park");
    std::cout << "✓ ParkState name is correct" << std::endl;
    
    // Test that park state doesn't change speed
    double initialSpeed = transmission.getSpeed();
    parkState.handle(transmission);
    assert(transmission.getSpeed() == initialSpeed);
    std::cout << "✓ ParkState maintains stationary speed" << std::endl;
    
    std::cout << "ParkState tests passed!" << std::endl;
}

void testDriveState() {
    std::cout << "\nTesting DriveState..." << std::endl;
    
    DriveState driveState;
    Transmission transmission;
    
    assert(driveState.getName() == "Drive");
    std::cout << "✓ DriveState name is correct" << std::endl;
    
    // Test initial gear
    assert(driveState.getCurrentGearName() == "1st");
    std::cout << "✓ DriveState starts in 1st gear" << std::endl;
    
    // Test gear shifting logic
    driveState.setGearState(std::make_unique<SecondGear>());
    assert(driveState.getCurrentGearName() == "2nd");
    std::cout << "✓ DriveState gear shifting works" << std::endl;
    
    std::cout << "DriveState tests passed!" << std::endl;
}

void testLowState() {
    std::cout << "\nTesting LowState..." << std::endl;
    
    LowState lowState;
    Transmission transmission;
    
    assert(lowState.getName() == "Low");
    std::cout << "✓ LowState name is correct" << std::endl;
    
    // Test initial gear
    assert(lowState.getCurrentGearName() == "1st");
    std::cout << "✓ LowState starts in 1st gear" << std::endl;
    
    // Test gear restriction
    lowState.setGearState(std::make_unique<ThirdGear>());
    assert(lowState.getCurrentGearName() == "1st"); // Should remain in 1st
    std::cout << "✓ LowState restricts gears to 1st and 2nd only" << std::endl;
    
    // Test valid gear change
    lowState.setGearState(std::make_unique<SecondGear>());
    assert(lowState.getCurrentGearName() == "2nd");
    std::cout << "✓ LowState allows valid gear changes" << std::endl;
    
    std::cout << "LowState tests passed!" << std::endl;
}

void testFaultState() {
    std::cout << "\nTesting FaultState..." << std::endl;
    
    FaultState faultState("Test fault", true);
    Transmission transmission;
    
    assert(faultState.getName() == "Fault");
    std::cout << "✓ FaultState name is correct" << std::endl;
    
    assert(faultState.getFaultMessage() == "Test fault");
    std::cout << "✓ FaultState message is correct" << std::endl;
    
    assert(faultState.isRecoverable() == true);
    std::cout << "✓ FaultState recoverable flag is correct" << std::endl;
    
    // Test fault handling
    faultState.handle(transmission);
    assert(transmission.getHasFault() == true);
    std::cout << "✓ FaultState properly sets fault flag" << std::endl;
    
    std::cout << "FaultState tests passed!" << std::endl;
}

void testShutdownState() {
    std::cout << "\nTesting ShutdownState..." << std::endl;
    
    ShutdownState shutdownState;
    Transmission transmission;
    
    assert(shutdownState.getName() == "Shutdown");
    std::cout << "✓ ShutdownState name is correct" << std::endl;
    
    // Test shutdown handling
    shutdownState.handle(transmission);
    assert(transmission.getIsShutdown() == true);
    std::cout << "✓ ShutdownState properly sets shutdown flag" << std::endl;
    
    std::cout << "ShutdownState tests passed!" << std::endl;
}

void testGearSubstates() {
    std::cout << "\nTesting Gear Substates..." << std::endl;
    
    // Test FirstGear
    FirstGear firstGear;
    assert(firstGear.getGearName() == "1st");
    assert(firstGear.shouldShiftUp(20.0, 40.0) == true); // Should shift up
    assert(firstGear.shouldShiftDown(3.0) == true); // Should shift down
    std::cout << "✓ FirstGear logic works correctly" << std::endl;
    
    // Test SecondGear
    SecondGear secondGear;
    assert(secondGear.getGearName() == "2nd");
    assert(secondGear.shouldShiftUp(35.0, 30.0) == true); // Should shift up
    assert(secondGear.shouldShiftDown(8.0) == true); // Should shift down
    std::cout << "✓ SecondGear logic works correctly" << std::endl;
    
    // Test Overdrive (highest gear)
    Overdrive overdrive;
    assert(overdrive.getGearName() == "OD");
    assert(overdrive.shouldShiftUp(100.0, 50.0) == false); // Cannot shift up
    assert(overdrive.shouldShiftDown(60.0) == true); // Should shift down
    std::cout << "✓ Overdrive logic works correctly" << std::endl;
    
    std::cout << "Gear Substates tests passed!" << std::endl;
}

int main() {
    std::cout << "Running State Tests..." << std::endl;
    std::cout << "================================" << std::endl;
    
    try {
        testParkState();
        testDriveState();
        testLowState();
        testFaultState();
        testShutdownState();
        testGearSubstates();
        
        std::cout << "\n================================" << std::endl;
        std::cout << "All state tests passed successfully!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}


