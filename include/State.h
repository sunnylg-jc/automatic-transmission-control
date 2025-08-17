#ifndef STATE_H
#define STATE_H

#include <string>

// Forward declaration
class Transmission;

class State {
public:
    virtual ~State() = default;
    virtual void handle(Transmission& manager) = 0;
    virtual std::string getName() const = 0;
};

#endif // STATE_H


