#include <iostream>
#include <thread>
#include <string>
#include <chrono>

class Account {
public:
    std::string name;
    int balance;

    Account(std::string n, int b) : name(n), balance(b) {}
};

void transfer(Account& from, Account& to, int amount) {
    std::cout << "Transferring from " << from.name << " to " << to.name << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    from.balance -= amount;
    to.balance += amount;
}

int main() {
    Account acc1("Account 1", 1000);
    Account acc2("Account 2", 1000);

    std::thread t1(transfer, std::ref(acc1), std::ref(acc2), 100);
    std::thread t2(transfer, std::ref(acc2), std::ref(acc1), 50);

    t1.join();
    t2.join();

    std::cout << "Final balance:\n";
    std::cout << acc1.name << ": " << acc1.balance << std::endl;
    std::cout << acc2.name << ": " << acc2.balance << std::endl;

    return 0;
}