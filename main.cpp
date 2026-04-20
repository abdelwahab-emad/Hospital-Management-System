#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include <queue>
#include <algorithm>

using namespace std;

// ==========================================
// Patient Issue
// ==========================================
class PatientIssue {
private:
    string description;
    string department;

public:
    PatientIssue(string desc = "None", string dept = "General")
            : description(desc), department(dept) {}

    void showIssue() const {
        cout << "[Issue: " << description << " | Dept: " << department << "]";
    }
};

// ==========================================
// Patient Base Class
// ==========================================
class Patient {
protected:
    int id;
    string name;
    int age;
    string address;
    PatientIssue issue;
    double baseBill;

public:
    Patient(int id, string n, int a, string addr, string desc, string dept, double b)
            : id(id), name(n), age(a), address(addr), issue(desc, dept), baseBill(b) {}

    int getId() const { return id; }
    string getName() const { return name; }

    virtual string getType() const = 0;
    virtual double calculateBill() const = 0;

    virtual void displayInfo() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Age: " << age
             << " | Address: " << address << " ";
        issue.showIssue();
    }

    virtual ~Patient() {}
};

// ==========================================
// Inpatient
// ==========================================
class Inpatient : public Patient {
private:
    int roomNumber;
    int stayDays;
    double dailyRate;

public:
    Inpatient(int id, string n, int a, string addr, string desc, string dept,
              double b, int room, int days, double rate)
            : Patient(id, n, a, addr, desc, dept, b),
              roomNumber(room), stayDays(days), dailyRate(rate) {}

    string getType() const override { return "Inpatient"; }

    double calculateBill() const override {
        return baseBill + (stayDays * dailyRate);
    }

    void displayInfo() const override {
        Patient::displayInfo();
        cout << "\nType: Inpatient"
             << " | Room: " << roomNumber
             << " | Bill: " << calculateBill() << " EGP" << endl;
    }
};

// ==========================================
// Outpatient
// ==========================================
class Outpatient : public Patient {
private:
    string apptTime;
    double consultationFee;

public:
    Outpatient(int id, string n, int a, string addr, string desc, string dept,
               double b, string time, double fee)
            : Patient(id, n, a, addr, desc, dept, b),
              apptTime(time), consultationFee(fee) {}

    string getType() const override { return "Outpatient"; }

    double calculateBill() const override {
        return baseBill + consultationFee;
    }

    void displayInfo() const override {
        Patient::displayInfo();
        cout << "\nType: Outpatient"
             << " | Time: " << apptTime
             << " | Bill: " << calculateBill() << " EGP" << endl;
    }
};

// ==========================================
// Trie (Name Search)
// ==========================================
class TrieNode {
public:
    unordered_map<char, TrieNode*> children;
    int patientId = -1;
};

class NameSearchEngine {
private:
    TrieNode* root;

public:
    NameSearchEngine() { root = new TrieNode(); }

    void addName(string name, int id) {
        TrieNode* cur = root;
        for (char ch : name) {
            ch = tolower(ch);
            if (!cur->children.count(ch))
                cur->children[ch] = new TrieNode();
            cur = cur->children[ch];
        }
        cur->patientId = id;
    }

    int findIdByName(string name) {
        TrieNode* cur = root;
        for (char ch : name) {
            ch = tolower(ch);
            if (!cur->children.count(ch)) return -1;
            cur = cur->children[ch];
        }
        return cur->patientId;
    }
};

// ==========================================
// Doctor
// ==========================================
class Doctor {
private:
    int id;
    string name;
    map<string, vector<pair<int,int>>> schedule;

public:
    Doctor(int id = 0, string name = "")
            : id(id), name(name) {}

    int getId() const { return id; }
    string getName() const { return name; }

    void addSchedule(string day, int start, int end) {
        schedule[day].push_back({start, end});
    }

    bool isWorkingAt(string day, int hour) const {
        auto it = schedule.find(day);
        if (it == schedule.end()) return false;

        for (auto &s : it->second)
            if (hour >= s.first && hour < s.second)
                return true;

        return false;
    }
};

// ==========================================
// Appointment
// ==========================================
struct Appointment {
    int patientId, doctorId, hour;
    string day;

    Appointment(int p, int d, string dy, int h)
            : patientId(p), doctorId(d), day(dy), hour(h) {}
};

// ==========================================
// Hospital System
// ==========================================
class HospitalSystem {
private:
    unordered_map<int, Patient*> patients;
    unordered_map<int, Doctor> doctors;
    vector<Appointment> appointments;
    priority_queue<pair<int, int>> emergencyQueue; // Priority, PatientID
    NameSearchEngine index;
    map<int,int> rooms;
    int currentDay = 1;

public:
    HospitalSystem() {
        for (int i = 101; i <= 110; i++)
            rooms[i] = 0;
    }

    int findRoom() {
        for (auto &r : rooms)
            if (r.second <= currentDay)
                return r.first;
        return -1;
    }

    void updateRoom(int room, int days) {
        rooms[room] = currentDay + days;
    }

    void addPatient(Patient* p) {
        patients[p->getId()] = p;
        index.addName(p->getName(), p->getId());
        cout << "[OK] Patient added\n";
    }

    void addDoctor(Doctor d) {
        doctors[d.getId()] = d;
        cout << "[OK] Doctor added\n";
    }

    void bookAppointment(int pid, int did, string day, int hour) {
        if (doctors.count(did) && doctors[did].isWorkingAt(day, hour)) {
            appointments.push_back(Appointment(pid, did, day, hour));
            cout << "[OK] Appointment booked\n";
        } else {
            cout << "[ERROR] Doctor not available at this time\n";
        }
    }

    void addEmergency(int priority, int pid) {
        if (!patients.count(pid)) {
            // Create temp profile if patient not registered
            addPatient(new Outpatient(pid, "Emergency_Patient", 0, "Unknown", "Critical", "ER", 0, "Now", 0));
        }
        emergencyQueue.push({priority, pid});
        cout << "[OK] Added to Emergency Queue\n";
    }

    void processEmergency() {
        if (emergencyQueue.empty()) {
            cout << "No emergencies to process\n";
            return;
        }
        int pid = emergencyQueue.top().second;
        emergencyQueue.pop();
        cout << ">> Processing Patient: " << patients[pid]->getName() << endl;
    }

    void showEmergencyQueue() {
        if (emergencyQueue.empty()) {
            cout << "Queue empty\n"; return;
        }
        auto temp = emergencyQueue;
        cout << "--- Emergency Queue ---\n";
        while(!temp.empty()) {
            cout << "Priority: " << temp.top().first << " | Patient: " << patients[temp.top().second]->getName() << endl;
            temp.pop();
        }
    }

    void search(string name) {
        int id = index.findIdByName(name);
        if (id != -1)
            patients[id]->displayInfo();
        else
            cout << "Not found\n";
    }

    void passDays(int d) {
        currentDay += d;
        cout << "[SYSTEM] " << d << " days passed. Current day: " << currentDay << endl;
    }

    ~HospitalSystem() {
        for (auto &p : patients) delete p.second;
    }
};

// ==========================================
// MAIN
// ==========================================
int main() {
    HospitalSystem hms;
    int choice;

    while (true) {
        cout << "\n=====================================\n";
        cout << "     HOSPITAL MANAGEMENT SYSTEM (DAY " << ")\n";
        cout << "=====================================\n";
        cout << "1. Add Inpatient\n2. Add Outpatient\n3. Add Doctor\n4. Book Appointment\n";
        cout << "5. Add Emergency\n6. Process Emergency\n7. Show Emergency Queue\n";
        cout << "8. Search Patient by Name\n9. Pass Days\n0. Exit\n-------------------------------------\n";
        cout << "Enter choice: ";

        cin >> choice;


        if (choice == 1) {
            int id, age, days;
            string name, address, issue, dept;
            double rate;

            int room = hms.findRoom();
            if (room == -1) {
                cout << "No rooms available\n";
                continue;
            }

            cout << "Enter ID: "; cin >> id;
            cin.ignore();
            cout << "Enter Name: "; getline(cin, name);
            cout << "Enter Age: "; cin >> age; cin.ignore();
            cout << "Enter Address: "; getline(cin, address);
            cout << "Enter Issue Description: "; getline(cin, issue);
            cout << "Enter Department: "; getline(cin, dept);
            cout << "Enter Stay Days: "; cin >> days;
            cout << "Enter Daily Rate: "; cin >> rate;

            hms.updateRoom(room, days);
            hms.addPatient(new Inpatient(id, name, age, address, issue, dept, 0, room, days, rate));
            cout << "Assigned Room: " << room << endl;
        }
        else if (choice == 2) {
            int id, age;
            string name, address, issue, dept;
            cout << "Enter ID: "; cin >> id; cin.ignore();
            cout << "Enter Name: "; getline(cin, name);
            cout << "Enter Age: "; cin >> age; cin.ignore();
            cout << "Enter Address: "; getline(cin, address);
            cout << "Enter Issue Description: "; getline(cin, issue);
            cout << "Enter Department: "; getline(cin, dept);

            hms.addPatient(new Outpatient(id, name, age, address, issue, dept, 0, "10AM", 50));
        }
        else if (choice == 3) {
            int id; string name;
            cout << "Enter Doctor ID: "; cin >> id; cin.ignore();
            cout << "Enter Doctor Name: "; getline(cin, name);
            Doctor d(id, name);
            d.addSchedule("Mon", 9, 17);
            hms.addDoctor(d);
        }
        else if (choice == 4) {
            int pid, did, hour; string day;
            cout << "Enter Patient ID: "; cin >> pid;
            cout << "Enter Doctor ID: "; cin >> did;
            cin.ignore();
            cout << "Enter Day (e.g. Mon): "; getline(cin, day);
            cout << "Enter Hour (9-17): "; cin >> hour;
            hms.bookAppointment(pid, did, day, hour);
        }
        else if (choice == 5) {
            int priority, pid;
            cout << "Enter Priority (High number = High priority): "; cin >> priority;
            cout << "Enter Patient ID: "; cin >> pid;
            hms.addEmergency(priority, pid);
        }
        else if (choice == 6) hms.processEmergency();
        else if (choice == 7) hms.showEmergencyQueue();
        else if (choice == 8) {
            string name; cin.ignore();
            cout << "Enter Patient Name: "; getline(cin, name);
            hms.search(name);
        }
        else if (choice == 9) {
            int d; cout << "Enter number of days: "; cin >> d;
            hms.passDays(d);
        }
    }
    return 0;
}