#include "Game.h"
#include <iostream>
#include <limits>

void displayMenu() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════╗\n";
    std::cout << "║        MARBLE KINGDOMS GAME            ║\n";
    std::cout << "╚════════════════════════════════════════╝\n";
    std::cout << "\n";
    std::cout << "A strategic simulation where marble kingdoms\n";
    std::cout << "compete for territorial dominance!\n\n";
    std::cout << "Game Features:\n";
    std::cout << "  • 6 AI-controlled marble kingdoms\n";
    std::cout << "  • Turn-based territorial expansion\n";
    std::cout << "  • Different AI strategies (Aggressive, Balanced, Defensive)\n";
    std::cout << "  • Real-time visualization with colors\n";
    std::cout << "  • Combat system for territory disputes\n\n";
    std::cout << "Options:\n";
    std::cout << "  1. Start Standard Game (40x20 map, 6 kingdoms)\n";
    std::cout << "  2. Start Small Game (30x15 map, 4 kingdoms)\n";
    std::cout << "  3. Start Large Game (60x30 map, 8 kingdoms)\n";
    std::cout << "  4. Exit\n\n";
    std::cout << "Enter your choice: ";
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    bool running = true;
    
    while (running) {
        displayMenu();
        
        int choice;
        std::cin >> choice;
        clearInput();
        
        switch (choice) {
            case 1: {
                Game game(40, 20, 6);
                game.run();
                std::cout << "\nPress Enter to return to menu...";
                std::cin.get();
                break;
            }
            case 2: {
                Game game(30, 15, 4);
                game.run();
                std::cout << "\nPress Enter to return to menu...";
                std::cin.get();
                break;
            }
            case 3: {
                Game game(60, 30, 8);
                game.run();
                std::cout << "\nPress Enter to return to menu...";
                std::cin.get();
                break;
            }
            case 4:
                std::cout << "\nThank you for playing Marble Kingdoms!\n\n";
                running = false;
                break;
            default:
                std::cout << "\nInvalid choice. Please try again.\n";
                std::cout << "Press Enter to continue...";
                std::cin.get();
                break;
        }
        
        std::cout << "\033[2J\033[H";
    }
    
    return 0;
}
