#ifndef FAULT_STATE_H
#define FAULT_STATE_H

#include "../State.h"

class FaultState : public State {
private:
    std::string faultMessage;
    bool canRecover;

public:
    FaultState(const std::string& message = "Unknown fault", bool recoverable = true);
    ~FaultState() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    
    // Fault management
    void setFaultMessage(const std::string& message);
    void setRecoverable(bool recoverable);
    bool isRecoverable() const;
    std::string getFaultMessage() const;
};

#endif // FAULT_STATE_H


