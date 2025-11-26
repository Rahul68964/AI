#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

struct Person {
    string name;
    string gender;
    string father;
    string mother;
    
    Person() : father(""), mother("") {}
    Person(string n, string g) : name(n), gender(g), father(""), mother("") {}
};


class FamilyTreeKB {
private:
    map<string, Person> people;
    
public:
    // Add person to knowledge base
    void addPerson(string name, string gender) {
        people[name] = Person(name, gender);
        cout << "Added: " << name << " (" << gender << ")" << endl;
    }
    
    // Add parent relationship (fact)
    void addParent(string parentName, string childName) {
        if (people[parentName].gender == "male") {
            people[childName].father = parentName;
        } else {
            people[childName].mother = parentName;
        }
        cout << "Relation: " << parentName << " -> " << childName << endl;
    }
    
    // Query: Get father
    string getFather(string personName) {
        return people[personName].father;
    }
    
    // Query: Get mother
    string getMother(string personName) {
        return people[personName].mother;
    }
    
    // Query: Get grandfather (inference)
    vector<string> getGrandfather(string personName) {
        vector<string> result;
        
        string father = people[personName].father;
        if (!father.empty()) {
            string grandfather = people[father].father;
            if (!grandfather.empty()) {
                result.push_back(grandfather);
            }
        }
        
        string mother = people[personName].mother;
        if (!mother.empty()) {
            string grandfather = people[mother].father;
            if (!grandfather.empty()) {
                result.push_back(grandfather);
            }
        }
        
        return result;
    }
    
    // Query: Get grandmother (inference)
    vector<string> getGrandmother(string personName) {
        vector<string> result;
        
        string father = people[personName].father;
        if (!father.empty()) {
            string grandmother = people[father].mother;
            if (!grandmother.empty()) {
                result.push_back(grandmother);
            }
        }
        
        string mother = people[personName].mother;
        if (!mother.empty()) {
            string grandmother = people[mother].mother;
            if (!grandmother.empty()) {
                result.push_back(grandmother);
            }
        }
        
        return result;
    }
    
    // Query: Get siblings (inference)
    vector<string> getSiblings(string personName) {
        vector<string> siblings;
        string myFather = people[personName].father;
        string myMother = people[personName].mother;
        
        // Check all people for same parents
        for (auto& p : people) {
            if (p.first != personName) {
                if (p.second.father == myFather && !myFather.empty()) {
                    siblings.push_back(p.first);
                } else if (p.second.mother == myMother && !myMother.empty()) {
                    // Check if not already added
                    bool found = false;
                    for (string s : siblings) {
                        if (s == p.first) found = true;
                    }
                    if (!found) siblings.push_back(p.first);
                }
            }
        }
        
        return siblings;
    }
    
    // Display knowledge base
    void display() {
        cout << "\n===== KNOWLEDGE BASE =====" << endl;
        for (auto& p : people) {
            cout << p.second.name << " (" << p.second.gender << ")" << endl;
            cout << "  Father: " << (p.second.father.empty() ? "None" : p.second.father) << endl;
            cout << "  Mother: " << (p.second.mother.empty() ? "None" : p.second.mother) << endl;
        }
        cout << "=========================\n" << endl;
    }
    
    // Print query result
    void printResult(string query, vector<string> results) {
        cout << query << ": ";
        if (results.empty()) {
            cout << "None";
        } else {
            for (int i = 0; i < results.size(); i++) {
                cout << results[i];
                if (i < results.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
};

int main() {
    FamilyTreeKB kb;
    
    cout << "================================" << endl;
    cout << "  SIMPLE FAMILY TREE SYSTEM" << endl;
    cout << "  AI Knowledge Base Assignment" << endl;
    cout << "================================\n" << endl;
    
    // Building knowledge base with facts
    cout << "Adding people to knowledge base..." << endl;
    kb.addPerson("John", "male");
    kb.addPerson("Mary", "female");
    kb.addPerson("Tom", "male");
    kb.addPerson("Sarah", "female");
    kb.addPerson("Chris", "male");
    kb.addPerson("Anna", "female");
    
    cout << "\nAdding relationships..." << endl;
    // John and Mary are parents of Tom and Sarah
    kb.addParent("John", "Tom");
    kb.addParent("Mary", "Tom");
    kb.addParent("John", "Sarah");
    kb.addParent("Mary", "Sarah");
    
    // Tom and Sarah are parents of Chris and Anna
    kb.addParent("Tom", "Chris");
    kb.addParent("Sarah", "Anna");
    
    // Display knowledge base
    kb.display();
    
    // Performing queries
    cout << "===== QUERIES (INFERENCE) =====" << endl;
    
    // Direct queries
    cout << "1. Father of Tom: " << kb.getFather("Tom") << endl;
    cout << "2. Mother of Tom: " << kb.getMother("Tom") << endl;
    
    // Inference queries
    kb.printResult("\n3. Grandfathers of Chris", kb.getGrandfather("Chris"));
    kb.printResult("4. Grandmothers of Chris", kb.getGrandmother("Chris"));
    kb.printResult("5. Siblings of Tom", kb.getSiblings("Tom"));
    
    cout << "\n================================" << endl;
    
    return 0;
}
