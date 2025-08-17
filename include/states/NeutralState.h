#ifndef NEUTRAL_STATE_H
#define NEUTRAL_STATE_H

#include "../State.h"

class NeutralState : public State {
public:
    NeutralState() = default;
    ~NeutralState() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
};

#endif // NEUTRAL_STATE_H


