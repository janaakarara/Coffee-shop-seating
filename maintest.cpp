#include <iostream>
#include <cstdlib>
#include "seatingmanager.hpp"
#include "Emptychairs.hpp"

using namespace std;

int main() {
    // 1. Initialize SeatingManager with 10 chairs.
    // Preference 'true' usually means pick the left-most middle seat 
    // in an even-numbered segment.
    int totalChairs = 10;
    seatingmanager manager(totalChairs, true);

    cout << "--- Initializing Seating Manager with " << totalChairs << " chairs ---" << endl;

    // 2. Seat 5 customers and observe the positions
    int customers[] = {101, 102, 103, 104, 105};

    for (int i = 0; i < 5; i++) {
        manager.seatcustomer(customers[i]);
        cout << "Customer " << customers[i] << " has been seated." << endl;
        
        cout << "Current layout: ";
        // Using manager.customerat to see exactly where everyone is
        for (int j = 0; j < totalChairs; j++) {
            int id = manager.customerat(j);
            if (id == 0) cout << "[ _ ] ";
            else cout << "[" << id << "] ";
        }
        cout << "\n" << endl;
    }

    // 3. Final Print using your member function
    cout << "Final Seating Order (Non-empty seats): ";
    manager.printSeating();

    // Keep console open
    system("pause");

    return 0;
}