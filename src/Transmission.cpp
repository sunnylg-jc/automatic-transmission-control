#include "../include/Transmission.h"
#include "../include/states/ParkState.h"
#include <iostream>

Transmission::Transmission() 
    : currentState(std::make_unique<ParkState>()), 
      lastValidState(nullptr),
      isShutdown(false), 
      hasFault(false), 
      speed(0.0), 
      throttle(0.0) {
    
    // Set initial valid state
    lastValidState = std::make_unique<ParkState>();
}

void Transmission::setState(std::unique_ptr<State> newState) {
    if (isShutdown) {
        std::cout << "Cannot change state - vehicle is shut down" << std::endl;
        return;
    }
    
    if (hasFault && newState->getName() != "Fault") {
        std::cout << "Cannot change state while fault is active" << std::endl;
        return;
    }
    
    // Store current state as last valid if it's not a fault state
    if (currentState && currentState->getName() != "Fault") {
        lastValidState = std::move(currentState);
    }
    
    currentState = std::move(newState);
    std::cout << "State changed to: " << currentState->getName() << std::endl;
}

void Transmission::request() {
    if (currentState) {
        currentState->handle(*this);
    }
}

std::string Transmission::getStateName() const {
    if (currentState) {
        return currentState->getName();
    }
    return "No State";
}

void Transmission::setLastValidState(std::unique_ptr<State> state) {
    lastValidState = std::move(state);
}

void Transmission::recoverFromFault() {
    if (hasFault && lastValidState) {
        std::cout << "Recovering from fault to: " << lastValidState->getName() << std::endl;
        currentState = std::move(lastValidState);
        hasFault = false;
    }
}

void Transmission::simulateSpeedChange(double delta) {
    speed += delta;
    if (speed < 0.0) speed = 0.0;
    if (speed > 200.0) speed = 200.0; // Max speed 200 km/h
    
    std::cout << "Speed: " << speed << " km/h" << std::endl;
}

void Transmission::simulateThrottleChange(double delta) {
    throttle += delta;
    if (throttle < 0.0) throttle = 0.0;
    if (throttle > 100.0) throttle = 100.0; // Max throttle 100%
    
    std::cout << "Throttle: " << throttle << "%" << std::endl;
}


