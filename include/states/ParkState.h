#ifndef PARK_STATE_H
#define PARK_STATE_H

#include "../State.h"

class ParkState : public State {
public:
    ParkState() = default;
    ~ParkState() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
};

#endif // PARK_STATE_H


