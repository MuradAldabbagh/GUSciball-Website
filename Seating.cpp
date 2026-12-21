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
    int cols;
    int satisfaction_score;
    int conflicts_resolved;
};

// Global variables
vector<Person> people;
map<string, int> name_to_index;
vector<vector<string>> seating_matrix;
int total_rows, total_cols;

// Function to read people data from file
void readPeopleData(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cout << "Error: Could not open " << filename << endl;
        return;
    }
    
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        istringstream iss(line);
        string name, age_str, gender_str, preferences_str;
        
        if (iss >> name >> age_str >> gender_str >> preferences_str) {
            Person person;
            person.name = name;
            person.age = stoi(age_str);
            person.gender = gender_str[0];
            person.assigned = false;
            
            // Parse preferences
            if (preferences_str != "none") {
                string pref = preferences_str.substr(1, preferences_str.length() - 2);
                size_t pos = 0;
                while ((pos = pref.find(",")) != string::npos) {
                    person.preferences.push_back(pref.substr(0, pos));
                    pref.erase(0, pos + 1);
                }
                person.preferences.push_back(pref);
            }
            
            
            people.push_back(person);
            name_to_index[name] = people.size() - 1;
        }
    }
    
    cout << "Loaded " << people.size() << " people from file." << endl;
}
