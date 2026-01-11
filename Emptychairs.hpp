#ifndef EMPTYCHAIRS_HPP
#define EMPTYCHAIRS_HPP

#include <iostream>
using namespace std;




class Emptychairs{
public:
    int left, right;

    Emptychairs();
    Emptychairs(int left, int right);
    bool isempty() const;
    int length() const;
    int distance() const;
    int middleseat(bool preference) const;
    bool operator<(const Emptychairs& other) const;
};

#endif