#ifndef SHUTDOWN_STATE_H
#define SHUTDOWN_STATE_H

#include "../State.h"

class ShutdownState : public State {
public:
    ShutdownState() = default;
    ~ShutdownState() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
};

#endif // SHUTDOWN_STATE_H


