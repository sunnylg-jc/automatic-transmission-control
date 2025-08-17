#ifndef TRANSMISSION_H
#define TRANSMISSION_H

#include "State.h"
#include <memory>
#include <string>

class Transmission {
private:
    std::unique_ptr<State> currentState;
    std::unique_ptr<State> lastValidState;
    bool isShutdown;
    bool hasFault;
    double speed;
    double throttle;

public:
    Transmission();
    ~Transmission() = default;

    // State management
    void setState(std::unique_ptr<State> newState);
    void request();
    std::string getStateName() const;
    
    // State recovery
    void setLastValidState(std::unique_ptr<State> state);
    void recoverFromFault();
    
    // Accessors
    double getSpeed() const { return speed; }
    double getThrottle() const { return throttle; }
    bool getIsShutdown() const { return isShutdown; }
    bool getHasFault() const { return hasFault; }
    
    // Setters
    void setSpeed(double newSpeed) { speed = newSpeed; }
    void setThrottle(double newThrottle) { throttle = newThrottle; }
    void setShutdown(bool shutdown) { isShutdown = shutdown; }
    void setFault(bool fault) { hasFault = fault; }
    
    // Simulation helpers
    void simulateSpeedChange(double delta);
    void simulateThrottleChange(double delta);
};

#endif // TRANSMISSION_H


