#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string> 
#include <algorithm>
#include <map>
#include <set>


//Taken inspiration on syntax and general structure from: https://github.com/Sushumna09/Seating_Arrangement
//Written by StanleyClark06

using namespace std;

//Test
template<typename T1>
std::ostream& operator <<( std::ostream& out, const std::vector<T1>& object )
{
    out << "[";
    if ( !object.empty() )
    {
        //std::copy( object.begin(), --object.end(), std::ostream_iterator<T1>( out, ", " ) );
        for(typename std::vector<T1>::const_iterator t = object.begin(); t != object.end() - 1; ++t) {
        	out << *t << ", ";
        }
        out << *--object.end(); // print the last element separately to avoid the extra characters following it.
    }
    out << "]";
    return out;
}

vector<vector<string>> plan;
vector<vector<string>> test;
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
            preferences.push_back("");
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

vector<person> people;

void joinppl(person p1, person p2, int tr, int tc) {
    for(int i = 0; i < tr; i++) {
        for(int j = 0; j < tc; j++) {
            if((plan[i][j].empty() || plan[i][j] == (p1.name) || plan[i][j] == (p2.name)) && (p1).comp(p2)) {
            /*
            plan[i][j] = p1.name;
            plan[i][j+1] = p2.name;
            */
            plan[i][j] = "hi";
            plan[i][j+1] = "he";
            } else {
                plan[i][j] = p1.name;
            }
        }
    }
}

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
        string name, age_str,pref_str;

        if (iss >> name >> age_str >> pref_str) {
            person person;
            person.name = name;
            person.age = stoi(age_str);
            person.assigned = false;

            // Parse preferences
            if (pref_str != "none") {
                string pref = pref_str.substr(1, pref_str.length() - 2);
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

    cout << "\nPeople information:" << endl;
    for(const person& person : people) {
        cout << person.name << " - " << person.age; 
        if(!person.preferences.empty()) {
            cout << " - Prefers:";
            for(const string& pref : person.preferences) {
                cout << pref << " ";
            }
        }
        cout << "\n" << endl;  
    }

    cout << "Got people info" << endl;
    for(const person& p1 : people) {
        for(const person& p2 : people) {
           joinppl(p1, p2, tr, tc);
        }
    }
    cout << "Joined people together" << endl;
    
    cout << plan << endl;
}
