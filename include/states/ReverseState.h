#ifndef REVERSE_STATE_H
#define REVERSE_STATE_H

#include "../State.h"

class ReverseState : public State {
public:
    ReverseState() = default;
    ~ReverseState() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
};

#endif // REVERSE_STATE_H


