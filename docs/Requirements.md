# Automatic Transmission Control System - Requirements

## Functional Requirements

### 1. State Management
- **FR1.1**: System shall maintain a current transmission state
- **FR1.2**: System shall allow state transitions between valid states
- **FR1.3**: System shall prevent invalid state transitions
- **FR1.4**: System shall track the last valid state for recovery purposes

### 2. Transmission States
- **FR2.1**: System shall implement Park state (vehicle stationary, transmission locked)
- **FR2.2**: System shall implement Reverse state (vehicle moves backward)
- **FR2.3**: System shall implement Neutral state (no gear engaged, freewheeling)
- **FR2.4**: System shall implement Drive state (automatic gear shifting)
- **FR2.5**: System shall implement Low state (restricted to low gears for engine braking)
- **FR2.6**: System shall implement Fault state (error handling and limp mode)
- **FR2.7**: System shall implement Shutdown state (safe termination)

### 3. Automatic Gear Shifting
- **FR3.1**: Drive state shall automatically shift through 5 gears
- **FR3.2**: Gear shifting shall be based on speed and throttle values
- **FR3.3**: System shall implement 1st gear (0-15 km/h, high torque)
- **FR3.4**: System shall implement 2nd gear (15-30 km/h, moderate acceleration)
- **FR3.5**: System shall implement 3rd gear (30-50 km/h, cruising speed)
- **FR3.6**: System shall implement 4th gear (50-80 km/h, highway cruising)
- **FR3.7**: System shall implement Overdrive (80+ km/h, fuel-efficient)

### 4. Fault Handling
- **FR4.1**: System shall detect and handle transmission faults
- **FR4.2**: System shall block normal state transitions during faults
- **FR4.3**: System shall support fault recovery mechanisms
- **FR4.4**: System shall provide fault status information

### 5. Low Gear Restrictions
- **FR5.1**: Low state shall restrict transmission to 1st and 2nd gears only
- **FR5.2**: Low state shall provide engine braking simulation
- **FR5.3**: System shall prevent shifting to higher gears in Low mode

### 6. Shutdown Handling
- **FR6.1**: System shall safely terminate transmission simulation
- **FR6.2**: Shutdown shall disable further state transitions
- **FR6.3**: System shall gradually reduce speed to zero during shutdown

### 7. User Interface
- **FR7.1**: System shall provide a menu-driven interface
- **FR7.2**: System shall allow manual state switching
- **FR7.3**: System shall display current state and gear information
- **FR7.4**: System shall allow speed and throttle simulation

## Non-Functional Requirements

### 1. Performance
- **NFR1.1**: State transitions shall complete within 100ms
- **NFR1.2**: System shall support real-time simulation updates
- **NFR1.3**: Memory usage shall remain constant during operation

### 2. Reliability
- **NFR2.1**: System shall handle invalid inputs gracefully
- **NFR2.2**: System shall recover from simulated faults
- **NFR2.3**: System shall maintain data integrity during state changes

### 3. Usability
- **NFR3.1**: User interface shall be intuitive and responsive
- **NFR3.2**: System shall provide clear feedback for all operations
- **NFR3.3**: Error messages shall be informative and actionable

### 4. Maintainability
- **NFR4.1**: Code shall follow object-oriented design principles
- **NFR4.2**: System shall use the State design pattern
- **NFR4.3**: Code shall be modular and well-documented
- **NFR4.4**: System shall support unit testing

### 5. Portability
- **NFR5.1**: System shall compile with C++17 standard
- **NFR5.2**: System shall work on Windows, Linux, and macOS
- **NFR5.3**: System shall use standard C++ libraries only

## Technical Constraints

### 1. Implementation
- **TC1.1**: System shall be implemented in C++ only
- **TC1.2**: System shall use console I/O (no GUI frameworks)
- **TC1.3**: System shall use smart pointers for memory management
- **TC1.4**: System shall implement RAII principles

### 2. Architecture
- **TC2.1**: System shall use the State design pattern
- **TC2.2**: System shall maintain the specified folder structure
- **TC2.3**: System shall use CMake for build configuration
- **TC2.4**: System shall include comprehensive unit tests

### 3. Dependencies
- **TC3.1**: System shall not use external libraries beyond standard C++
- **TC3.2**: System shall use CMake 3.10 or higher
- **TC3.3**: System shall require C++17 compatible compiler

## Acceptance Criteria

### 1. State Transitions
- [ ] Park → Drive → Neutral → Reverse → Park transitions work correctly
- [ ] Invalid transitions are prevented with appropriate error messages
- [ ] State changes are reflected immediately in the user interface

### 2. Automatic Gear Shifting
- [ ] Drive mode automatically shifts through all 5 gears
- [ ] Gear changes occur at appropriate speed and throttle thresholds
- [ ] Current gear is displayed during Drive mode operation

### 3. Fault Handling
- [ ] Fault states block normal operations
- [ ] Fault recovery mechanisms work correctly
- [ ] Fault information is clearly displayed to the user

### 4. Low Gear Mode
- [ ] Low mode restricts gears to 1st and 2nd only
- [ ] Attempts to shift to higher gears are prevented
- [ ] Engine braking simulation works correctly

### 5. Shutdown
- [ ] Shutdown safely terminates the system
- [ ] No further operations are allowed after shutdown
- [ ] Speed gradually reduces to zero during shutdown

### 6. Testing
- [ ] All unit tests pass successfully
- [ ] State transition tests verify correct behavior
- [ ] Individual state behavior tests pass
- [ ] Fault handling tests verify error scenarios

### 7. Build and Execution
- [ ] Project builds successfully with CMake
- [ ] Main application runs without errors
- [ ] Test executables run successfully
- [ ] No memory leaks or crashes during operation


