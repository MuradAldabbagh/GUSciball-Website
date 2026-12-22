#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>

using namespace std;

class Person {
    public:
        string name;
        int age;
        vector<string> preferences;
        bool assigned;
        Person(string name1, int age1, vector<string> preferences1, bool assigned1) {
            name = name1;
            age = age1;
            preferences = preferences1;
            assigned = assigned1;
        }
};