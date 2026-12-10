#include <cstdio>
#include <iostream>
#include <unordered_map>

// INTERFACES
struct Logger{
	virtual ~Logger() = default; 
	virtual void log_transfer(long from, long to, double amount) = 0; 
};

struct AccountDatabase {
	virtual bool withdraw(long id, double amount) = 0;
	virtual bool deposit(long id, double amount) = 0;
	virtual bool transfer(long from, long to, double amount) = 0;
	virtual bool doesIDExist(long id) = 0;
	virtual bool createNewID(long id) = 0;
};

// ACCOUNT DATABASES
struct InMemoryAccountDatabase : AccountDatabase {
	bool withdraw(long id, double amount) override{
		if (!doesIDExist(id)) {
			return false;
		}
		if (database[id] < amount) {
			return false;
		}
		database[id] -= amount;
		return true;
	}
	bool deposit(long id, double amount) override{
		if (!doesIDExist(id)) {
			return false;
		}
		database[id] += amount;
		return true;
	}
	bool transfer(long from, long to, double amount) override {
		if (!(doesIDExist(from) && doesIDExist(to))){
			return false;
		}
		if (database[from] < amount) {
			return false;
		}
		database[to] += amount;
		database[from] -= amount;
		return true;
	}

	bool doesIDExist(long id) override {
		if (database.find(id) != database.end()) {
			return true;
		}
		return false;
	}

	bool createNewID(long id) override {
		if (doesIDExist(id)) {
			return false;
		}
		else {
			database[id] = 0;
			return true;
		}
	}
private:
	std::unordered_map<long, double> database;
};
// LOGGERS
struct ConsoleLogger : Logger {
	void log_transfer(long from, long to, double amount) override {
		printf("[cons] %ld -> %ld: %f\n", from, to, amount);
	}
};
struct FileLogger : Logger  {
	void log_transfer(long from, long to, double amount) override  {
		printf("[file] %ld,%ld,%f\n", from, to, amount);
	}
};

// BANK
struct Bank {
	Bank(Logger& logger, AccountDatabase& accountDatabase) : logger(logger), accountDatabase(accountDatabase) {}

	void make_transfer(long from, long to, double amount) {
		if (accountDatabase.transfer(from, to, amount)) {
			logger.log_transfer(from, to, amount);
		}
		else {
			printf("TRANSFER UNSUCCESSFULL!");
		}
	}
	void deposit(long id, double amount) {
		if (accountDatabase.doesIDExist(id)) {
			accountDatabase.deposit(id, amount);
		}
		else {
			printf("ID NOT FOUND! DEPOSIT UNSUCCESSFULL!");
		}
	}
	void createAccount(long id) {
		accountDatabase.createNewID(id);
	}
private:
	Logger& logger;
	AccountDatabase& accountDatabase;
};

int main() {
	ConsoleLogger logger;
	InMemoryAccountDatabase accountDatabase;
	Bank bank{ logger, accountDatabase }; 
	bank.createAccount(1000);
	bank.createAccount(2000);
	bank.createAccount(3000);
	bank.createAccount(4000);

	bank.deposit(1000, 1000);
	bank.deposit(2000, 1000);

	bank.make_transfer(1000, 2000, 49.95);
	bank.make_transfer(2000, 4000, 20.00);
}