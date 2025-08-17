#ifndef DRIVE_STATE_H
#define DRIVE_STATE_H

#include "../State.h"
#include "../Transmission.h"
#include "DriveSubstates.h"
#include <memory>

class DriveState : public State {
private:
    std::unique_ptr<DriveGearState> currentGearState;
    double currentSpeed;
    double currentThrottle;
    void shiftGear();

public:
    DriveState();
    ~DriveState() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    
    // Gear management
    void setGearState(std::unique_ptr<DriveGearState> newGearState);
    std::string getCurrentGearName() const;
};

#endif // DRIVE_STATE_H


