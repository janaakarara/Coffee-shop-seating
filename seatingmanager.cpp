#include "seatingmanager.hpp"

seatingmanager::seatingmanager() : numchairs(0), preference(true), Customer(nullptr) {}

seatingmanager::seatingmanager(int numchairs, bool preference) : numchairs(numchairs), preference(preference) {
    
    Customer = new int[numchairs]; 
    for (int i = 0; i < numchairs; i++)
        Customer[i] = 0;

    Emptychairs intialSeg(0,numchairs-1);
    hp.push(intialSeg);
}

seatingmanager::~seatingmanager() {
    if(Customer != nullptr)
        delete[] Customer;
}

void seatingmanager::seatcustomer(int customerID) {
    if (hp.isEmpty()) {
        cout << "No empty segments left! Cannot seat customer " << customerID << endl;
        return;
    }

    Emptychairs bestSegment = hp.pop();
    int seat = bestSegment.middleseat(preference);
    Customer[seat] = customerID;
    // Create left segment
    Emptychairs leftSegment(bestSegment.left, seat - 1);
    if (!leftSegment.isempty()) {
        hp.push(leftSegment);
    }

    // Create right segment
    Emptychairs rightSegment(seat + 1, bestSegment.right);
    if (!rightSegment.isempty()) {
        hp.push(rightSegment);
    }
}

int seatingmanager::customerat(int pos)const{
    if (pos < 0 || pos >= numchairs) {
        cerr << "Invalid chair position!" << endl;
        return -1;
    }
    return Customer[pos];
}

//void seatingmanager::printSeating()const{
//    for (int i = 0; i < numchairs; i++) {
//        if (Customer[i] != 0) {  // skip empty seats
//            cout << Customer[i] << " ";
//        }
//    }
//    cout << endl;
//}