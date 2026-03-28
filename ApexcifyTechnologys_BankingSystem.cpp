#include <iostream>
#include <vector>
using namespace std;
class Transaction {
public:
	string type;
	float amount;
	Transaction() {};
	Transaction(string t, float a) {
		type = t;
		amount = a;
	}
	void display() {
		cout << " Transaction type: " << type << "\nAmount: " << amount << endl;
	}
};
class Account {
private:
	int accNumber;
	float balance;
	vector<Transaction> History;
public:
	Account(int an) {
		accNumber = an;
	};
	int getAccNumber() {
		return accNumber;
	}
	int getBalance() {
		return balance;
	}
	void deposit(float amount) {
		balance += amount;
		History.push_back(Transaction("Deposit", amount));
	}
	void withdraw(float amount) {
		if (amount > balance) {
			cout << "Insufficient balance" << endl;
			return;
		}
		balance -= amount;
		History.push_back(Transaction("Withdraw", amount));
	}
	void transfer(Account& receiver, float amount) {
		if (amount > balance) {
			cout << "Insufficient balance" << endl;
			return;
		}
		balance -= amount;
		receiver.balance += amount;
		History.push_back(Transaction("Sent", amount));
		receiver.History.push_back(Transaction("Received", amount));
	}
	void showTrannsaction() {
		cout << "----Transaction History----";
		for (auto t : History) {
			t.display();
		}
	}
	void showAccountInfo() {
		cout << "\n Account Number: " << accNumber << endl;
		cout << "Balance: " << balance << endl;
	}
};
class Customer {
private:
	string name;
	int customerID;
	vector<Account>accounts;
public:
	Customer(string n, int id) {
		name = n;
		customerID = id;
	}
	void createAccount(int accountNo) {
		accounts.push_back(Account(accountNo));
		cout << "Account created successfully!!" << endl;
	}
	Account* getaccount(int accountNo) {
		for (auto& acc : accounts) {
			if (acc.getAccNumber() == accountNo) {
				return &acc;
			}
		}
		return NULL;
	}
	void showCustomerInfo() {
		cout << "Customer Name: " << name << endl;
		cout << "Customer ID: " << customerID << endl;

		for (auto &acc :accounts ) {
			acc.showAccountInfo();
		}
	}
};
int main() {
	Customer c1("Ali", 45673);
	c1.createAccount(1001);
	c1.createAccount(1002);
	Account* a1 = c1.getaccount(1001);
	Account* a2 = c1.getaccount(1002);
	if (a1 && a2) {
		a1->deposit(5000);
		a1->withdraw(1500);
		a1->transfer(*a2, 500);
		a1->showAccountInfo();
		a1->showTrannsaction();
		a2->showTrannsaction();
	}
	c1.showCustomerInfo();
	return 0;
};

