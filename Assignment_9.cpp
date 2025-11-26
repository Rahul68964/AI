#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>
#include <sstream>
using namespace std;

class MedicalChatbot {
private:
    string patientName;
    map<string, vector<string>> appointments;  // date -> patient names
    vector<string> symptoms;
    
    // Convert string to lowercase
    string toLower(string str) {
        transform(str.begin(), str.end(), str.begin(), ::tolower);
        return str;
    }
    
    // Check if input contains a keyword
    bool containsKeyword(const string& input, const vector<string>& keywords) {
        string lowerInput = toLower(input);
        for (const string& keyword : keywords) {
            if (lowerInput.find(toLower(keyword)) != string::npos) {
                return true;
            }
        }
        return false;
    }
    
    // Get current date/time as string
    string getCurrentTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        return string(dt);
    }
    
    // Greet based on time of day
    string getGreeting() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        int hour = ltm->tm_hour;
        
        if (hour < 12) return "Good morning";
        else if (hour < 17) return "Good afternoon";
        else return "Good evening";
    }
    
public:
    MedicalChatbot() {
        cout << "=== HealthCare Assistant Chatbot ===" << endl;
        cout << "=== Your Virtual Medical Assistant ===" << endl << endl;
    }
    
    void run() {
        cout << getGreeting() << "! Welcome to MediCare Clinic." << endl;
        cout << "I'm your virtual assistant. How may I help you today?" << endl;
        cout << "\nYou can ask me about:" << endl;
        cout << "  - Booking appointments" << endl;
        cout << "  - Checking symptoms" << endl;
        cout << "  - Clinic hours and location" << endl;
        cout << "  - Emergency contacts" << endl;
        cout << "  - General health information" << endl;
        cout << "\nType 'bye' or 'exit' to end the conversation." << endl;
        cout << string(50, '-') << endl << endl;
        
        string input;
        bool firstInteraction = true;
        
        while (true) {
            cout << "You: ";
            getline(cin, input);
            
            if (input.empty()) continue;
            
            // Exit conditions
            vector<string> exitKeywords = {"bye", "exit", "quit", "goodbye"};
            if (containsKeyword(input, exitKeywords)) {
                handleExit();
                break;
            }
            
            // Get patient name on first interaction
            if (firstInteraction && patientName.empty()) {
                cout << "\nBot: Before we begin, may I know your name?" << endl;
                cout << "You: ";
                getline(cin, patientName);
                cout << "\nBot: Nice to meet you, " << patientName 
                     << "! How can I assist you today?" << endl;
                firstInteraction = false;
                continue;
            }
            
            // Process user input
            processInput(input);
        }
    }
    
    void processInput(const string& input) {
        // Greeting
        vector<string> greetings = {"hi", "hello", "hey", "good morning", "good afternoon"};
        if (containsKeyword(input, greetings)) {
            handleGreeting();
            return;
        }
        
        // Appointment booking
        vector<string> appointmentKeywords = {"appointment", "book", "schedule", "visit", "consultation"};
        if (containsKeyword(input, appointmentKeywords)) {
            handleAppointment();
            return;
        }
        
        // Symptom checking
        vector<string> symptomKeywords = {"symptom", "sick", "pain", "fever", "cough", "cold", "headache", "feeling"};
        if (containsKeyword(input, symptomKeywords)) {
            handleSymptoms();
            return;
        }
        
        // Clinic hours
        vector<string> hoursKeywords = {"hours", "open", "close", "timing", "time"};
        if (containsKeyword(input, hoursKeywords)) {
            handleClinicHours();
            return;
        }
        
        // Location
        vector<string> locationKeywords = {"location", "address", "where", "direction"};
        if (containsKeyword(input, locationKeywords)) {
            handleLocation();
            return;
        }
        
        // Emergency
        vector<string> emergencyKeywords = {"emergency", "urgent", "serious", "ambulance", "critical"};
        if (containsKeyword(input, emergencyKeywords)) {
            handleEmergency();
            return;
        }
        
        // Doctors
        vector<string> doctorKeywords = {"doctor", "specialist", "physician"};
        if (containsKeyword(input, doctorKeywords)) {
            handleDoctors();
            return;
        }
        
        // Help
        vector<string> helpKeywords = {"help", "what can you do", "options", "menu"};
        if (containsKeyword(input, helpKeywords)) {
            handleHelp();
            return;
        }
        
        // Default response
        handleDefault();
    }
    
    void handleGreeting() {
        vector<string> responses = {
            "Hello! How can I assist you with your healthcare needs today?",
            "Hi there! What can I help you with?",
            "Greetings! I'm here to help. What do you need?"
        };
        cout << "\nBot: " << responses[rand() % responses.size()] << endl << endl;
    }
    
    void handleAppointment() {
        cout << "\nBot: I'd be happy to help you book an appointment!" << endl;
        cout << "We have the following specialists available:" << endl;
        cout << "  1. General Physician" << endl;
        cout << "  2. Cardiologist" << endl;
        cout << "  3. Dermatologist" << endl;
        cout << "  4. Pediatrician" << endl;
        cout << "  5. Orthopedic" << endl;
        
        cout << "\nWhich specialist would you like to see? (Enter number): ";
        int choice;
        cin >> choice;
        cin.ignore();
        
        string specialists[] = {"", "General Physician", "Cardiologist", 
                               "Dermatologist", "Pediatrician", "Orthopedic"};
        
        if (choice >= 1 && choice <= 5) {
            cout << "\nBot: Great! You've selected " << specialists[choice] << endl;
            cout << "Available dates:" << endl;
            cout << "  1. Tomorrow (Oct 14, 2025)" << endl;
            cout << "  2. Oct 15, 2025" << endl;
            cout << "  3. Oct 16, 2025" << endl;
            
            cout << "\nWhich date would you prefer? (Enter number): ";
            int dateChoice;
            cin >> dateChoice;
            cin.ignore();
            
            if (dateChoice >= 1 && dateChoice <= 3) {
                string dates[] = {"", "Oct 14, 2025", "Oct 15, 2025", "Oct 16, 2025"};
                appointments[dates[dateChoice]].push_back(patientName);
                
                cout << "\n✓ Appointment booked successfully!" << endl;
                cout << "Details:" << endl;
                cout << "  Patient: " << patientName << endl;
                cout << "  Specialist: " << specialists[choice] << endl;
                cout << "  Date: " << dates[dateChoice] << endl;
                cout << "  Time: 10:00 AM" << endl;
                cout << "\nYou will receive a confirmation SMS shortly." << endl << endl;
            } else {
                cout << "\nBot: Invalid date selection. Please try again." << endl << endl;
            }
        } else {
            cout << "\nBot: Invalid selection. Please try again." << endl << endl;
        }
    }
    
    void handleSymptoms() {
        cout << "\nBot: I'm here to help assess your symptoms." << endl;
        cout << "Please note: This is for informational purposes only." << endl;
        cout << "For serious concerns, please visit the emergency room." << endl;
        
        cout << "\nWhat symptoms are you experiencing?" << endl;
        cout << "Common symptoms:" << endl;
        cout << "  1. Fever" << endl;
        cout << "  2. Cough" << endl;
        cout << "  3. Headache" << endl;
        cout << "  4. Body ache" << endl;
        cout << "  5. Sore throat" << endl;
        
        cout << "\nSelect symptoms (comma-separated numbers): ";
        string symptomInput;
        getline(cin, symptomInput);
        
        cout << "\nBot: Based on your symptoms, here are some recommendations:" << endl;
        
        if (symptomInput.find("1") != string::npos && symptomInput.find("2") != string::npos) {
            cout << "  • You may have a common cold or flu" << endl;
            cout << "  • Recommendation: Rest, drink fluids, monitor temperature" << endl;
            cout << "  • Consider booking an appointment if symptoms persist for 3+ days" << endl;
        } else if (symptomInput.find("3") != string::npos) {
            cout << "  • Headaches can have various causes" << endl;
            cout << "  • Recommendation: Rest in a dark room, stay hydrated" << endl;
            cout << "  • If severe or persistent, please consult a doctor" << endl;
        } else {
            cout << "  • Monitor your symptoms" << endl;
            cout << "  • Rest and stay hydrated" << endl;
            cout << "  • If symptoms worsen, book an appointment" << endl;
        }
        
        cout << "\nWould you like to book an appointment with a doctor? (yes/no): ";
        string response;
        getline(cin, response);
        
        if (toLower(response).find("yes") != string::npos) {
            handleAppointment();
        } else {
            cout << "\nBot: Take care! Feel free to reach out if you need anything." << endl << endl;
        }
    }
    
    void handleClinicHours() {
        cout << "\nBot: Our clinic hours are:" << endl;
        cout << "  Monday - Friday: 8:00 AM - 8:00 PM" << endl;
        cout << "  Saturday: 9:00 AM - 6:00 PM" << endl;
        cout << "  Sunday: 10:00 AM - 4:00 PM" << endl;
        cout << "  Emergency services: 24/7" << endl << endl;
    }
    
    void handleLocation() {
        cout << "\nBot: Our clinic location:" << endl;
        cout << "  MediCare Clinic" << endl;
        cout << "  123 Healthcare Avenue" << endl;
        cout << "  Medical District" << endl;
        cout << "  Mumbai, Maharashtra 400001" << endl;
        cout << "  Phone: +91-22-1234-5678" << endl;
        cout << "\nWe're located near the City Hospital, next to ABC Pharmacy." << endl << endl;
    }
    
    void handleEmergency() {
        cout << "\n!!! EMERGENCY PROTOCOL !!!" << endl;
        cout << "If this is a medical emergency, please:" << endl;
        cout << "  1. Call emergency services: 108 (India)" << endl;
        cout << "  2. Our emergency hotline: +91-22-1234-9999" << endl;
        cout << "  3. Visit nearest emergency room immediately" << endl;
        cout << "\nFor non-life-threatening urgent care:" << endl;
        cout << "  Walk-in hours: 24/7 at our clinic" << endl;
        cout << "  Address: 123 Healthcare Avenue, Mumbai" << endl << endl;
    }
    
    void handleDoctors() {
        cout << "\nBot: Our medical team includes:" << endl;
        cout << "  • Dr. Sharma - General Physician (15 years exp.)" << endl;
        cout << "  • Dr. Patel - Cardiologist (20 years exp.)" << endl;
        cout << "  • Dr. Reddy - Dermatologist (12 years exp.)" << endl;
        cout << "  • Dr. Kumar - Pediatrician (18 years exp.)" << endl;
        cout << "  • Dr. Singh - Orthopedic (10 years exp.)" << endl;
        cout << "\nWould you like to book an appointment? (yes/no): ";
        
        string response;
        getline(cin, response);
        
        if (toLower(response).find("yes") != string::npos) {
            handleAppointment();
        } else {
            cout << "\nBot: Feel free to ask if you need more information!" << endl << endl;
        }
    }
    
    void handleHelp() {
        cout << "\nBot: Here's what I can help you with:" << endl;
        cout << "  1. Book appointments with specialists" << endl;
        cout << "  2. Assess symptoms and provide recommendations" << endl;
        cout << "  3. Provide clinic hours and location information" << endl;
        cout << "  4. Give emergency contact information" << endl;
        cout << "  5. List available doctors and specialties" << endl;
        cout << "\nJust type naturally what you need help with!" << endl << endl;
    }
    
    void handleDefault() {
        vector<string> responses = {
            "I'm not sure I understand. Could you rephrase that?",
            "I'm here to help with appointments, symptoms, and clinic information. What do you need?",
            "Sorry, I didn't catch that. Try asking about appointments, symptoms, or our services.",
            "I'm still learning! Can you ask about appointments, clinic hours, or symptoms?"
        };
        cout << "\nBot: " << responses[rand() % responses.size()] << endl << endl;
    }
    
    void handleExit() {
        cout << "\nBot: Thank you for using MediCare Assistant, " << patientName << "!" << endl;
        cout << "Stay healthy and take care! 🏥" << endl;
        cout << "Feel free to come back anytime." << endl;
        cout << "Goodbye!" << endl;
    }
};

int main() {
    srand(time(0));  // Initialize random seed
    
    MedicalChatbot chatbot;
    chatbot.run();
    
    return 0;
}
