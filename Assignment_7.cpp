#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
using namespace std;

class ForwardChaining {
private:
    set<string> facts;  // Known facts
    vector<pair<vector<string>, string>> rules;  // Rules: (premises, conclusion)
    
public:
    // Add a fact to the knowledge base
    void addFact(const string& fact) {
        facts.insert(fact);
        cout << "Added fact: " << fact << endl;
    }
    
    // Add a rule to the knowledge base
    void addRule(const vector<string>& premises, const string& conclusion) {
        rules.push_back({premises, conclusion});
        cout << "Added rule: IF ";
        for (size_t i = 0; i < premises.size(); i++) {
            cout << premises[i];
            if (i < premises.size() - 1) cout << " AND ";
        }
        cout << " THEN " << conclusion << endl;
    }
    
    // Check if all premises of a rule are satisfied
    bool checkPremises(const vector<string>& premises) {
        for (const string& premise : premises) {
            if (facts.find(premise) == facts.end()) {
                return false;
            }
        }
        return true;
    }
    
    // Perform forward chaining
    void forwardChain(const string& goal) {
        cout << "\n=== Starting Forward Chaining ===" << endl;
        cout << "Goal: " << goal << endl << endl;
        
        bool newFactAdded = true;
        int iteration = 1;
        
        while (newFactAdded) {
            newFactAdded = false;
            cout << "Iteration " << iteration++ << ":" << endl;
            
            for (auto& rule : rules) {
                vector<string> premises = rule.first;
                string conclusion = rule.second;
                
                // If conclusion already in facts, skip
                if (facts.find(conclusion) != facts.end()) {
                    continue;
                }
                
                // Check if all premises are satisfied
                if (checkPremises(premises)) {
                    facts.insert(conclusion);
                    cout << "  Applied rule: Concluded " << conclusion << endl;
                    newFactAdded = true;
                    
                    // Check if goal is reached
                    if (conclusion == goal) {
                        cout << "\n*** Goal Reached! ***" << endl;
                        cout << "Conclusion: " << goal << " is TRUE" << endl;
                        return;
                    }
                }
            }
            
            if (!newFactAdded) {
                cout << "  No new facts derived." << endl;
            }
            cout << endl;
        }
        
        // Check if goal was reached
        if (facts.find(goal) != facts.end()) {
            cout << "*** Goal Reached! ***" << endl;
            cout << "Conclusion: " << goal << " is TRUE" << endl;
        } else {
            cout << "*** Goal NOT Reached ***" << endl;
            cout << "Cannot prove: " << goal << endl;
        }
    }
    
    // Display all current facts
    void displayFacts() {
        cout << "\nCurrent Facts in Knowledge Base:" << endl;
        for (const string& fact : facts) {
            cout << "  - " << fact << endl;
        }
    }
};

int main() {
    ForwardChaining fc;
    
    cout << "=== Forward Chaining Inference Engine ===" << endl << endl;
    
    // Example 1: Animal Identification
    cout << "Example 1: Animal Color Identification" << endl;
    cout << "======================================" << endl << endl;
    
    // Add initial facts
    fc.addFact("Fritz croaks");
    fc.addFact("Fritz eats flies");
    
    // Add rules
    fc.addRule({"Fritz croaks", "Fritz eats flies"}, "Fritz is a frog");
    fc.addRule({"Fritz is a frog"}, "Fritz is green");
    fc.addRule({"Fritz chirps", "Fritz sings"}, "Fritz is a canary");
    fc.addRule({"Fritz is a canary"}, "Fritz is yellow");
    
    // Perform forward chaining
    fc.forwardChain("Fritz is green");
    fc.displayFacts();
    
    return 0;
}
