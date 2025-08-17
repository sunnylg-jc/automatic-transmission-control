#ifndef DRIVE_SUBSTATES_H
#define DRIVE_SUBSTATES_H

#include "../State.h"
#include <string>

// Base class for drive gear substates
class DriveGearState : public State {
public:
    virtual ~DriveGearState() = default;
    virtual std::string getGearName() const = 0;
    virtual bool shouldShiftUp(double speed, double throttle) const = 0;
    virtual bool shouldShiftDown(double speed, double throttle) const = 0;
};

// First gear - low speed, high torque
class FirstGear : public DriveGearState {
public:
    FirstGear() = default;
    ~FirstGear() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    std::string getGearName() const override;
    bool shouldShiftUp(double speed, double throttle) const override;
    bool shouldShiftDown(double speed, double throttle) const override;
};

// Second gear - mid-low speed
class SecondGear : public DriveGearState {
public:
    SecondGear() = default;
    ~SecondGear() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    std::string getGearName() const override;
    bool shouldShiftUp(double speed, double throttle) const override;
    bool shouldShiftDown(double speed, double throttle) const override;
};

// Third gear - mid-high speed
class ThirdGear : public DriveGearState {
public:
    ThirdGear() = default;
    ~ThirdGear() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    std::string getGearName() const override;
    bool shouldShiftUp(double speed, double throttle) const override;
    bool shouldShiftDown(double speed, double throttle) const override;
};

// Fourth gear - higher speed cruising
class FourthGear : public DriveGearState {
public:
    FourthGear() = default;
    ~FourthGear() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    std::string getGearName() const override;
    bool shouldShiftUp(double speed, double throttle) const override;
    bool shouldShiftDown(double speed, double throttle) const override;
};

// Overdrive - highest speed, fuel-efficient
class Overdrive : public DriveGearState {
public:
    Overdrive() = default;
    ~Overdrive() = default;
    
    void handle(Transmission& manager) override;
    std::string getName() const override;
    std::string getGearName() const override;
    bool shouldShiftUp(double speed, double throttle) const override;
    bool shouldShiftDown(double speed, double throttle) const override;
};

#endif // DRIVE_SUBSTATES_H


