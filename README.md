# Automatic Transmission Control System

A complete C++ console application that simulates an automatic transmission control system using the State design pattern. This project demonstrates object-oriented design principles, state machine implementation, and modular architecture.

## Project Overview

The Automatic Transmission Control System simulates a vehicle's automatic transmission with the following features:

- **State Management**: Uses the State pattern to manage transmission states
- **Automatic Gear Shifting**: Drive mode automatically shifts through 5 gears based on speed and throttle
- **Fault Handling**: Simulates transmission faults with recovery mechanisms
- **Low Gear Mode**: Restricts transmission to low gears for engine braking
- **Safety Features**: Includes shutdown procedures and fault protection

## Architecture

### State Hierarchy
```
State (Abstract Base)
├── ParkState
├── ReverseState
├── NeutralState
├── DriveState
│   └── DriveGearState (Abstract)
│       ├── FirstGear
│       ├── SecondGear
│       ├── ThirdGear
│       ├── FourthGear
│       └── Overdrive
├── LowState
├── FaultState
└── ShutdownState
```

### Key Components

- **Transmission**: Main controller that manages state transitions
- **State Classes**: Individual state implementations with specific behaviors
- **Drive Substates**: Automatic gear shifting logic for drive mode
- **Fault Management**: Error handling and recovery mechanisms

## Features

### Transmission States
- **Park**: Vehicle stationary, transmission locked
- **Reverse**: Vehicle moves backward
- **Neutral**: No gear engaged, freewheeling
- **Drive**: Automatic shifting through 5 gears
- **Low**: Restricted to 1st and 2nd gears for engine braking
- **Fault**: Error handling and limp mode
- **Shutdown**: Safe termination of transmission

### Automatic Gear Shifting
- **1st Gear**: 0-15 km/h, high torque
- **2nd Gear**: 15-30 km/h, moderate acceleration
- **3rd Gear**: 30-50 km/h, cruising speed
- **4th Gear**: 50-80 km/h, highway cruising
- **Overdrive**: 80+ km/h, fuel-efficient

### Safety Features
- Fault detection and recovery
- State transition validation
- Shutdown procedures
- Speed and throttle bounds checking

## Building the Project

### Prerequisites
- CMake 3.10 or higher
- C++17 compatible compiler (GCC, Clang, or MSVC)

### Build Instructions

1. **Clone and navigate to the project directory:**
   ```bash
   cd AutomaticTransmissionControl
   ```

2. **Create build directory:**
   ```bash
   mkdir build
   cd build
   ```

3. **Configure with CMake:**
   ```bash
   cmake ..
   ```

4. **Build the project:**
   ```bash
   cmake --build .
   ```

5. **Run the main application:**
   ```bash
   ./bin/AutomaticTransmissionControl
   ```

6. **Run tests:**
   ```bash
   ./bin/TransmissionTests
   ./bin/StateTests
   ```

## Usage

### Main Application
The main application provides an interactive menu:

```
=== AUTOMATIC TRANSMISSION CONTROL SYSTEM ===
1. Park
2. Reverse
3. Neutral
4. Drive
5. Low
6. Simulate Fault
7. Recover from Fault
8. Simulate Speed Change
9. Simulate Throttle Change
10. Shutdown
0. Exit
=============================================
```

### Simulation Features
- **State Switching**: Manually change transmission states
- **Speed Simulation**: Adjust vehicle speed (-50 to +50 km/h)
- **Throttle Simulation**: Adjust throttle position (-20 to +20%)
- **Fault Simulation**: Random fault generation with recovery
- **Automatic Shifting**: Observe gear changes in Drive mode

## Testing

The project includes comprehensive unit tests:

- **TransmissionTests**: Tests state transitions and fault handling
- **StateTests**: Tests individual state behaviors and gear logic

Run tests to verify system functionality:
```bash
cd build
./bin/TransmissionTests
./bin/StateTests
```

## Design Patterns

### State Pattern
- **Base State Class**: Abstract interface for all states
- **Concrete States**: Specific implementations for each transmission mode
- **Context**: Transmission class manages state transitions

### Strategy Pattern
- **Gear Selection**: Different shifting strategies for Drive vs Low modes
- **Fault Handling**: Configurable fault recovery strategies

### Factory Pattern
- **State Creation**: Dynamic state instantiation based on user input
- **Gear Management**: Automatic gear state creation in Drive mode

## Technical Details

### C++ Features Used
- **Smart Pointers**: `std::unique_ptr` for memory management
- **Virtual Functions**: Polymorphic state behavior
- **RAII**: Automatic resource management
- **Exception Safety**: Robust error handling

### Performance Considerations
- **Minimal Memory Allocation**: States are created on-demand
- **Efficient State Switching**: Direct pointer manipulation
- **Bounded Simulation**: Speed and throttle limits prevent runaway values

## Future Enhancements

- **Real-time Simulation**: Continuous time-based simulation
- **Data Logging**: Record state transitions and performance metrics
- **Configuration Files**: External parameter configuration
- **Network Interface**: Remote monitoring and control
- **Advanced Fault Detection**: More sophisticated error scenarios

## Contributing

This project demonstrates clean C++ architecture and can be extended with:
- Additional transmission states
- More complex gear shifting algorithms
- Enhanced fault detection
- Performance optimizations
- Additional safety features

## License

This project is provided as an educational example of C++ design patterns and state machine implementation.
