<<<<<<< HEAD
#include <iostream>
#include "NumericalBoard.h"
#include "NumericalUI.h"
using namespace std;

// Numerical Game entry point
void run_numerical_game();

class Menu {
public:
    void displayMenu() {

        int choice;

        cout << "====================================\n";
        cout << "       WELCOME TO BOARD GAME SUITE      \n";
        cout << "====================================\n\n";

        while (true) {

            cout << "============== GAME MENU ==============\n\n";

            cout << "1. Infinity Tic-Tac-Toe\n";
            cout << "2. Numerical Game\n";
            cout << "0. Exit\n\n";

            cout << "=======================================\n";
            cout << "Enter your choice: ";
            cin >> choice;

            cout << "\n";

            switch (choice) {

                case 1:
                    // Call the Infinity Tic-Tac-Toe game here later. (DON'T FORGET)
                    break;

                case 2:
                    run_numerical_game();
                    break;

                case 0:
                    cout << "Thank you for playing! :)\n";
                    return;

                default:
                    cout << "Wrong choice! Please try again from the options listed above.\n";
            }

            cout << "\nReturning to the main menu :(\n";
        }
    }
};
=======

#include <iostream>
#include "Menu.h"
using namespace std;

void run_numerical_game();
void run_infinity_game();

void Menu::displayMenu() {

    int choice;

    cout << "====================================\n";
    cout << "       WELCOME TO BOARD GAME SUITE      \n";
    cout << "====================================\n\n";

    while (true) {

        cout << "============== GAME MENU ==============\n\n";

        cout << "1. Numerical Game\n";
        cout << "2. Infinity Tic-Tac-Toe\n";
        cout << "0. Exit\n\n";

        cout << "=======================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        cout << "\n";

        switch (choice) {

        case 1:
			run_numerical_game();
			break;

        case 2:
            run_infinity_game();
            break;

        case 0:
            cout << "Thank you for playing! :)\n";
            return;

        default:
            cout << "Wrong choice! Please try again from the options listed above.\n";
        }

        cout << "\nReturning to the main menu :(\n";
    }
}

int main() {
    Menu menu;
    menu.displayMenu();

    return 0;
}
>>>>>>> 9907a44 (Integrate Infinity and Numerical games with main menu)
