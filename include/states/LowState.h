#ifndef LOW_STATE_H
#define LOW_STATE_H

#include "../State.h"
#include "../Transmission.h"
#include "DriveSubstates.h"
#include <memory>

class LowState : public State {
private:
    std::unique_ptr<DriveGearState> currentGearState;
    double currentSpeed;
    double currentThrottle;
    void shiftGear();

public:
    LowState();
    ~LowState() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    
    // Gear management (restricted to 1st and 2nd)
    void setGearState(std::unique_ptr<DriveGearState> newGearState);
    std::string getCurrentGearName() const;
};

#endif // LOW_STATE_H


