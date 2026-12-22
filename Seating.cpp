#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>

//Taken inspiration on syntax and general structure from: https://github.com/Sushumna09/Seating_Arrangement
using namespace std;

vector<person> people;
vector<vector<string>> plan;
int tr, tc;

class person {
    public:
        string name;
        int age;
        vector<string> preferences;
        bool assigned;
        person(string name1, int age1, vector<string> preferences1, bool assigned1) {
            name = name1;
            age = age1;
            preferences = preferences1;
            //If the person has been given a seat
            assigned = assigned1;
        }

        person() {
            name = " ";
            age = 0;
            preferences.push_back(NULL);
            assigned = false;
        }

        bool comp(const person& p1) {
            for (const string& preferences : p1.preferences) {
                if (preferences == name) {
                    return true;
                } else {
                return false;
                }
            }
        }

};

void read(const string& f) {
    ifstream file(f);
    if (!file) {
        cout << "Error: Could not open " << f << endl;
        return;
    }
    
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        istringstream iss(line);
        string name, age_str, gender_str, preferences_str, conflicts_str;
        
        if (iss >> name >> age_str >> gender_str >> preferences_str >> conflicts_str) {
            person person;
            person.name = name;
            person.age = stoi(age_str);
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
        }
    }
    
    cout << "Loaded " << people.size() << " people from file." << endl;
}

int main() {
    cout << "Seating plan (pls work)" << endl;
    //Read in peoples data
    read("people.txt");

    cout << "How many tables are there: " << endl;
    cin >> tr;
    cout << "How many people will be sat at each table: " << endl;
    cin >> tc;

    plan.resize(tr, vector<string>(tc, ""));

    cout << "\nPeople information" << endl;
    for(const person& person : people) {
        cout << person.name << "," << person.age << endl;
    }
}
