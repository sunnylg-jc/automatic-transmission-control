#include "../include/Transmission.h"
#include "../include/states/ParkState.h"
#include "../include/states/ReverseState.h"
#include "../include/states/NeutralState.h"
#include "../include/states/DriveState.h"
#include "../include/states/LowState.h"
#include "../include/states/FaultState.h"
#include "../include/states/ShutdownState.h"
#include <iostream>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <limits>

void displayMenu() {
    std::cout << "\n=== AUTOMATIC TRANSMISSION CONTROL SYSTEM ===" << std::endl;
    std::cout << "1. Park" << std::endl;
    std::cout << "2. Reverse" << std::endl;
    std::cout << "3. Neutral" << std::endl;
    std::cout << "4. Drive" << std::endl;
    std::cout << "5. Low" << std::endl;
    std::cout << "6. Simulate Fault" << std::endl;
    std::cout << "7. Recover from Fault" << std::endl;
    std::cout << "8. Simulate Speed Change" << std::endl;
    std::cout << "9. Simulate Throttle Change" << std::endl;
    std::cout << "10. Shutdown" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "=============================================" << std::endl;
    std::cout << "Current State: ";
}

void handleStateChange(Transmission& transmission, int choice) {
    switch (choice) {
        case 1: // Park
            transmission.setState(std::make_unique<ParkState>());
            break;
        case 2: // Reverse
            transmission.setState(std::make_unique<ReverseState>());
            break;
        case 3: // Neutral
            transmission.setState(std::make_unique<NeutralState>());
            break;
        case 4: // Drive
            transmission.setState(std::make_unique<DriveState>());
            break;
        case 5: // Low
            transmission.setState(std::make_unique<LowState>());
            break;
        case 6: // Simulate Fault
            {
                std::string faultTypes[] = {
                    "Temperature sensor failure",
                    "Pressure sensor malfunction",
                    "Hydraulic system error",
                    "Electronic control unit fault"
                };
                int faultIndex = rand() % 4;
                bool recoverable = (rand() % 2) == 1;
                transmission.setState(std::make_unique<FaultState>(faultTypes[faultIndex], recoverable));
            }
            break;
        case 7: // Recover from Fault
            transmission.recoverFromFault();
            break;
        case 8: // Simulate Speed Change
            {
                double delta;
                std::cout << "Enter speed change (-50 to +50 km/h): ";
                std::cin >> delta;
                transmission.simulateSpeedChange(delta);
            }
            break;
        case 9: // Simulate Throttle Change
            {
                double delta;
                std::cout << "Enter throttle change (-20 to +20%): ";
                std::cin >> delta;
                transmission.simulateThrottleChange(delta);
            }
            break;
        case 10: // Shutdown
            transmission.setState(std::make_unique<ShutdownState>());
            break;
        default:
            std::cout << "Invalid choice!" << std::endl;
            return;
    }
    
    // Execute the current state
    transmission.request();
}

int main() {
    // Seed random number generator
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    std::cout << "Starting Automatic Transmission Control System..." << std::endl;
    
    // Create transmission controller
    Transmission transmission;
    
    int choice;
    bool running = true;
    
    while (running) {
        displayMenu();
        std::cout << transmission.getStateName() << std::endl;
        
        std::cout << "\nEnter your choice: ";
        std::cin >> choice;
        
        if (choice == 0) {
            std::cout << "Exiting transmission control system..." << std::endl;
            running = false;
        } else if (choice >= 1 && choice <= 10) {
            handleStateChange(transmission, choice);
            
            // Check if system is shut down
            if (transmission.getIsShutdown()) {
                std::cout << "\nSystem has been shut down. Exiting..." << std::endl;
                running = false;
            }
        } else {
            std::cout << "Invalid choice! Please try again." << std::endl;
        }
        
        // Add some delay for better readability
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }
    
    return 0;
}


