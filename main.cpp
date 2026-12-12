// HerSafety - C++ OOP console prototype
// Safety & Accessibility track - InnovateHER Hackathon
// Classes: EmergencyNumber, TrustedContact, HerSafetyApp

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

// ---------- Class 1: one emergency number ----------
class EmergencyNumber {
private:
    string name;
    string number;
    string description;
public:
    EmergencyNumber(string n, string num, string d) {
        name = n;
        number = num;
        description = d;
    }
    void display() const {
        cout << "  " << name << " - " << number << "  (" << description << ")" << endl;
    }
};

// ---------- Class 2: trusted contact (saved in a file) ----------
class TrustedContact {
private:
    string name;
    string phone;
public:
    TrustedContact() {
        name = "";
        phone = "";
    }
    void setContact(string n, string p) {
        name = n;
        phone = p;
    }
    bool isSaved() const {
        return phone != "";
    }
    void display() const {
        if (isSaved())
            cout << "  Trusted contact: " << name << " - " << phone << endl;
        else
            cout << "  No trusted contact saved yet." << endl;
    }
    void saveToFile() const {
        ofstream out("contact.txt");
        out << name << endl << phone << endl;
        out.close();
    }
    void loadFromFile() {
        ifstream in("contact.txt");
        if (in) {
            getline(in, name);
            getline(in, phone);
        }
        in.close();
    }
    // Console version of the SOS button: prepares the message
    void sendSOS() const {
        if (!isSaved()) {
            cout << "  Please save a trusted contact first (option 2)." << endl;
            return;
        }
        cout << "\n  *** SOS ALERT ***" << endl;
        cout << "  To: " << name << " (" << phone << ")" << endl;
        cout << "  Message: EMERGENCY! I need help. Please call me now." << endl;
        cout << "  (The website version sends live location on WhatsApp.)" << endl;
    }
};

// ---------- Class 3: the main app ----------
class HerSafetyApp {
private:
    vector<EmergencyNumber> numbers;
    vector<string> harassmentSteps;
    vector<string> checklist;
    vector<bool> done;
    TrustedContact contact;

public:
    HerSafetyApp() {
        numbers.push_back(EmergencyNumber("Police", "15", "Any emergency"));
        numbers.push_back(EmergencyNumber("Rescue 1122", "1122", "Ambulance, fire, rescue"));
        numbers.push_back(EmergencyNumber("Edhi Foundation", "115", "Ambulance and aid"));
        numbers.push_back(EmergencyNumber("Women & Legal Helpline", "1099", "Ministry of Human Rights"));
        numbers.push_back(EmergencyNumber("Punjab Women Helpline", "1043", "Punjab only"));
        numbers.push_back(EmergencyNumber("FIA Cyber Crime", "1991", "Online harassment, blackmail"));

        harassmentSteps.push_back("Do not delete messages or accounts. Keep them as proof.");
        harassmentSteps.push_back("Take screenshots with date, time and username visible.");
        harassmentSteps.push_back("Block and report the account on the app.");
        harassmentSteps.push_back("Complain to FIA Cyber Crime: call 1991 or use the online form.");
        harassmentSteps.push_back("Tell one trusted person. It is not your fault.");

        checklist.push_back("Share live location with a trusted person when travelling");
        checklist.push_back("Keep emergency numbers saved on my phone");
        checklist.push_back("Keep phone charged before going out");
        checklist.push_back("Tell someone where I am going and when I will return");
        checklist.push_back("Use two-step login on social accounts");
        checklist.push_back("Know the nearest police station on my route");
        done.assign(checklist.size(), false);

        contact.loadFromFile();
    }

    void showNumbers() const {
        cout << "\n--- Emergency Numbers (Pakistan) ---" << endl;
        for (size_t i = 0; i < numbers.size(); i++)
            numbers[i].display();
        cout << "  Please verify numbers on official sites." << endl;
    }

    void saveContact() {
        string n, p;
        cout << "\nEnter contact name: ";
        getline(cin, n);
        cout << "Enter phone number: ";
        getline(cin, p);
        contact.setContact(n, p);
        contact.saveToFile();
        cout << "  Contact saved." << endl;
    }

    void showHarassmentSteps() const {
        cout << "\n--- Report Online Harassment ---" << endl;
        for (size_t i = 0; i < harassmentSteps.size(); i++)
            cout << "  " << (i + 1) << ". " << harassmentSteps[i] << endl;
    }

    void showChecklist() {
        cout << "\n--- Safety Checklist ---" << endl;
        for (size_t i = 0; i < checklist.size(); i++)
            cout << "  " << (i + 1) << ". [" << (done[i] ? "x" : " ") << "] " << checklist[i] << endl;
        cout << "Enter item number to tick/untick (0 to go back): ";
        int choice;
        cin >> choice;
        cin.ignore(1000, '\n');
        if (choice >= 1 && choice <= (int)checklist.size()) {
            done[choice - 1] = !done[choice - 1];
            cout << "  Updated." << endl;
        }
    }

    void run() {
        int option = -1;
        while (option != 0) {
            cout << "\n=============================" << endl;
            cout << "        HerSafety" << endl;
            cout << "  Safety help for women in Pakistan" << endl;
            cout << "=============================" << endl;
            cout << "1. SOS alert" << endl;
            cout << "2. Save trusted contact" << endl;
            cout << "3. Emergency numbers" << endl;
            cout << "4. Report online harassment" << endl;
            cout << "5. Safety checklist" << endl;
            cout << "6. View trusted contact" << endl;
            cout << "0. Exit" << endl;
            cout << "Choose: ";
            cin >> option;
            cin.ignore(1000, '\n');

            switch (option) {
                case 1: contact.sendSOS(); break;
                case 2: saveContact(); break;
                case 3: showNumbers(); break;
                case 4: showHarassmentSteps(); break;
                case 5: showChecklist(); break;
                case 6: contact.display(); break;
                case 0: cout << "Stay safe. Goodbye!" << endl; break;
                default: cout << "  Invalid option. Try again." << endl;
            }
        }
    }
};

int main() {
    HerSafetyApp app;
    app.run();
    return 0;
}
