#include <iostream>
using namespace std;

struct Transaction {
    string date;
    double amount;
    string note;
};

struct Person {
    string name;
    string contact;
    vector<Transaction> history;
};

class CashflowManager {
private:
    vector<Person> persons;

public:
    void addPerson(string name, string contact) {
        Person p;
        p.name     = name;
        p.contact  = contact;
        persons.push_back(p);
        cout << "\nPerson added successfully!\n";
    }

    int findPerson(string name) {
        for(int i=0;i<persons.size();i++){
            if(persons[i].name == name) return i;
        }
        return -1;
    }

    void addTransaction(string personName, string date, double amount, string note) {
        int index = findPerson(personName);
        if(index == -1){
            cout << "\nPerson not found!\n";
            return;
        }
        Transaction t{date,amount,note};
        persons[index].history.push_back(t);
        cout << "\nTransaction added!\n";
    }

    void showPersonHistory(string personName) {
        int index = findPerson(personName);
        if(index == -1){
            cout << "\nPerson not found!\n";
            return;
        }

        cout << "\n--- Transaction History of " << personName << " ---\n";
        for(auto &t : persons[index].history){
            cout << t.date << "  | Rs." << t.amount << " | " << t.note << "\n";
        }
    }

    void listAllPersons() {
        cout << "\n--- Persons Saved ---\n";
        for(auto &p : persons){
            cout << p.name << "   | Contact: " << p.contact << "\n";
        }
    }
};


int main(){
    CashflowManager cfm;
    int choice;
    string name, contact, date, note;
    double amt;

    while(true){
        cout << "\n===== CASHFLOW MANAGER =====\n";
        cout << "1. Add Person\n";
        cout << "2. Add Transaction\n";
        cout << "3. Show Transaction History\n";
        cout << "4. View all Persons\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice){
        case 1:
            cout << "Enter person name: ";
            cin >> name;
            cout << "Enter contact: ";
            cin >> contact;
            cfm.addPerson(name,contact);
            break;

        case 2:
            cout << "Enter person name: ";
            cin >> name;
            cout << "Transaction date (dd/mm/yyyy): ";
            cin >> date;
            cout << "Amount: ";
            cin >> amt;
            cout << "Note: ";
            cin >> note;
            cfm.addTransaction(name,date,amt,note);
            break;

        case 3:
            cout << "Enter person name: ";
            cin >> name;
            cfm.showPersonHistory(name);
            break;

        case 4:
            cfm.listAllPersons();
            break;

        case 5:
            return 0;
        }
    }
}
