#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>

//Inspired by https://github.com/Sushumna09/Seating_Arrangement

using namespace std;

// Person structure
struct Person {
    string name;
    int age;
    char gender;
    vector<string> preferences;
    bool assigned;
};

// Seating arrangement structure
struct SeatingArrangement {
    vector<vector<string>> seats;
    int rows;
    int satisfaction_score;
    int conflicts_resolved;
};