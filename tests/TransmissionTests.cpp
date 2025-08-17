#include "../include/Transmission.h"
#include "../include/states/ParkState.h"
#include "../include/states/DriveState.h"
#include "../include/states/NeutralState.h"
#include "../include/states/ReverseState.h"
#include "../include/states/FaultState.h"
#include <iostream>
#include <cassert>

void testStateTransitions() {
    std::cout << "Testing state transitions..." << std::endl;
    
    Transmission transmission;
    
    // Test initial state
    assert(transmission.getStateName() == "Park");
    std::cout << "✓ Initial state is Park" << std::endl;
    
    // Test Park -> Drive
    transmission.setState(std::make_unique<DriveState>());
    assert(transmission.getStateName() == "Drive");
    std::cout << "✓ Park -> Drive transition successful" << std::endl;
    
    // Test Drive -> Neutral
    transmission.setState(std::make_unique<NeutralState>());
    assert(transmission.getStateName() == "Neutral");
    std::cout << "✓ Drive -> Neutral transition successful" << std::endl;
    
    // Test Neutral -> Reverse
    transmission.setState(std::make_unique<ReverseState>());
    assert(transmission.getStateName() == "Reverse");
    std::cout << "✓ Neutral -> Reverse transition successful" << std::endl;
    
    // Test Reverse -> Park
    transmission.setState(std::make_unique<ParkState>());
    assert(transmission.getStateName() == "Park");
    std::cout << "✓ Reverse -> Park transition successful" << std::endl;
    
    std::cout << "All state transition tests passed!" << std::endl;
}

void testFaultHandling() {
    std::cout << "\nTesting fault handling..." << std::endl;
    
    Transmission transmission;
    
    // Test fault state
    transmission.setState(std::make_unique<FaultState>("Test fault", true));
    assert(transmission.getStateName() == "Fault");
    assert(transmission.getHasFault() == true);
    std::cout << "✓ Fault state properly set" << std::endl;
    
    // Test that fault blocks normal transitions
    transmission.setState(std::make_unique<DriveState>());
    assert(transmission.getStateName() == "Fault"); // Should remain in fault state
    std::cout << "✓ Fault state blocks normal transitions" << std::endl;
    
    // Test fault recovery
    transmission.recoverFromFault();
    assert(transmission.getHasFault() == false);
    std::cout << "✓ Fault recovery successful" << std::endl;
    
    std::cout << "All fault handling tests passed!" << std::endl;
}

void testSpeedAndThrottleSimulation() {
    std::cout << "\nTesting speed and throttle simulation..." << std::endl;
    
    Transmission transmission;
    
    // Test initial values
    assert(transmission.getSpeed() == 0.0);
    assert(transmission.getThrottle() == 0.0);
    std::cout << "✓ Initial speed and throttle are 0" << std::endl;
    
    // Test speed changes
    transmission.simulateSpeedChange(50.0);
    assert(transmission.getSpeed() == 50.0);
    std::cout << "✓ Speed increase successful" << std::endl;
    
    transmission.simulateSpeedChange(-20.0);
    assert(transmission.getSpeed() == 30.0);
    std::cout << "✓ Speed decrease successful" << std::endl;
    
    // Test throttle changes
    transmission.simulateThrottleChange(75.0);
    assert(transmission.getThrottle() == 75.0);
    std::cout << "✓ Throttle increase successful" << std::endl;
    
    transmission.simulateThrottleChange(-25.0);
    assert(transmission.getThrottle() == 50.0);
    std::cout << "✓ Throttle decrease successful" << std::endl;
    
    // Test bounds checking
    transmission.simulateSpeedChange(200.0); // Should cap at 200
    assert(transmission.getSpeed() == 200.0);
    std::cout << "✓ Speed upper bound enforced" << std::endl;
    
    transmission.simulateSpeedChange(-300.0); // Should cap at 0
    assert(transmission.getSpeed() == 0.0);
    std::cout << "✓ Speed lower bound enforced" << std::endl;
    
    std::cout << "All speed and throttle tests passed!" << std::endl;
}

int main() {
    std::cout << "Running Transmission Tests..." << std::endl;
    std::cout << "================================" << std::endl;
    
    try {
        testStateTransitions();
        testFaultHandling();
        testSpeedAndThrottleSimulation();
        
        std::cout << "\n================================" << std::endl;
        std::cout << "All tests passed successfully!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}


