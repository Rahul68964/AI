#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

class BackwardChaining {
private:
    set<string> facts;  // Known facts
    map<string, vector<vector<string>>> rules;  // conclusion -> list of premises
    set<string> visited;  // To avoid infinite loops
    
public:
    // Add a fact to the knowledge base
    void addFact(const string& fact) {
        facts.insert(fact);
        cout << "Added fact: " << fact << endl;
    }
    
    // Add a rule: premises -> conclusion
    void addRule(const vector<string>& premises, const string& conclusion) {
        rules[conclusion].push_back(premises);
        cout << "Added rule: IF ";
        for (size_t i = 0; i < premises.size(); i++) {
            cout << premises[i];
            if (i < premises.size() - 1) cout << " AND ";
        }
        cout << " THEN " << conclusion << endl;
    }
    
    // Main backward chaining algorithm
    bool backwardChain(const string& goal, int depth = 0) {
        // Print indentation for visualization
        string indent(depth * 2, ' ');
        cout << indent << "Goal: " << goal << endl;
        
        // Check if already in visited (avoid loops)
        if (visited.find(goal) != visited.end()) {
            cout << indent << "  Already visited, skipping..." << endl;
            return false;
        }
        visited.insert(goal);
        
        // Check if goal is already a known fact
        if (facts.find(goal) != facts.end()) {
            cout << indent << "  ✓ Found as fact!" << endl;
            return true;
        }
        
        // Find rules that conclude the goal
        if (rules.find(goal) == rules.end()) {
            cout << indent << "  ✗ No rules found for this goal" << endl;
            return false;
        }
        
        // Try each rule that can prove the goal
        for (const auto& premises : rules[goal]) {
            cout << indent << "  Trying rule with premises: ";
            for (size_t i = 0; i < premises.size(); i++) {
                cout << premises[i];
                if (i < premises.size() - 1) cout << " AND ";
            }
            cout << endl;
            
            // Check if all premises can be proven
            bool allPremisesTrue = true;
            for (const string& premise : premises) {
                if (!backwardChain(premise, depth + 1)) {
                    allPremisesTrue = false;
                    break;
                }
            }
            
            if (allPremisesTrue) {
                cout << indent << "  ✓ All premises satisfied! Goal proven." << endl;
                facts.insert(goal);  // Add to facts
                return true;
            }
        }
        
        cout << indent << "  ✗ Could not prove goal" << endl;
        return false;
    }
    
    // Solve with backward chaining
    void solve(const string& goal) {
        cout << "\n=== Starting Backward Chaining ===" << endl;
        cout << "Goal to prove: " << goal << endl << endl;
        
        visited.clear();  // Reset visited set
        
        if (backwardChain(goal)) {
            cout << "\n*** SUCCESS! ***" << endl;
            cout << "Goal '" << goal << "' has been proven!" << endl;
        } else {
            cout << "\n*** FAILED ***" << endl;
            cout << "Cannot prove goal '" << goal << "'" << endl;
        }
    }
    
    void displayFacts() {
        cout << "\nKnown Facts:" << endl;
        for (const string& fact : facts) {
            cout << "  - " << fact << endl;
        }
    }
};

int main() {
    cout << "=== Backward Chaining Inference Engine ===" << endl << endl;
    
    BackwardChaining bc;
    
    // Example: Animal Color Identification
    cout << "Setting up Knowledge Base:" << endl;
    cout << "=========================" << endl << endl;
    
    // Add initial facts
    bc.addFact("Fritz croaks");
    bc.addFact("Fritz eats flies");
    
    cout << endl;
    
    // Add rules
    bc.addRule({"Fritz croaks", "Fritz eats flies"}, "Fritz is a frog");
    bc.addRule({"Fritz is a frog"}, "Fritz is green");
    bc.addRule({"Fritz chirps", "Fritz sings"}, "Fritz is a canary");
    bc.addRule({"Fritz is a canary"}, "Fritz is yellow");
    
    // Solve using backward chaining
    bc.solve("Fritz is green");
    
    bc.displayFacts();
    
    cout << "\n\n=== Testing with unreachable goal ===" << endl;
    bc.solve("Fritz is yellow");
    
    return 0;
}
