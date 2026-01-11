#include "Emptychairs.hpp"

Emptychairs::Emptychairs() : left(0), right(-1) {}

Emptychairs::Emptychairs(int l, int r) : left(l), right(r) {
    if (left > right) {
        cerr << "Invalid segment: left > right" << endl;
    }
}

bool Emptychairs::isempty() const {
    return left > right;
}


int Emptychairs::length() const { 
    return right - left + 1;
}

//int Emptychairs::distance() const { 
//    return (length() - 1) / 2;
//}

int Emptychairs::middleseat(bool preference) const{
    int middle_index = (left + right)/2;
    int len = length();
    //if odd length
    if (len % 2 == 1) {
        return middle_index;
    }
    //if even length
    else {
        return preference ? middle_index  : middle_index + 1 ;
    }
}

bool Emptychairs::operator<(const Emptychairs& other) const {
    if (length() != other.length()) {
        return length() > other.length();  // Larger segments come first
    }
    return left < other.left;  // For equal segments, choose left
}
                    