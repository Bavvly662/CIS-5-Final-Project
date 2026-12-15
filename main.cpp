// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Bavly Younan
//
// Write your program in this file. Your program must use variables,
// if/else, a loop, functions, at least one array, a pointer, a
// reference, std::string, a struct, iostream, iomanip (including setw),
// and one additional library from Week 15: fstream, cctype, or rand.
// Classes, the vector container, and images are not allowed.


#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

const int MAX_ACCOUNTS = 5;
const int MAX_HISTORY = 25;
const int MAX_AMOUNT = 1000000; //stored in cents  


struct Account {
  std::string id;
  std::string owner;
  int balanceCents;
};

struct Transaction {
  std::string accountId;
  std::string kind;
  int amountCents;
  int balanceAfterCents;
};




std::string trim(const std::string& text) {
  int start = 0;
  int end = static_cast<int>(text.size()) - 1;
  while (start <= end && std::isspace(static_cast<unsigned char>(text[start]))) start++;
  while (end >= start && std::isspace(static_cast<unsigned char>(text[end]))) end--;
  std::string result = "";
  for (int i = start; i <= end; i++) result += text[i];
  return result;
} 

std::string toUpper(const std::string& text) {
  std::string result = text;
  for (int i = 0; i < static_cast<int>(result.size()); i++) {
    result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
  }
  return result;
}

int parseCents(const std::string& text) {
  int dollars = 0;
  int cents = 0;
  int centDigits = 0;
  bool seenDot = false;
  bool seenDigit = false;
  for (int i = 0; i < static_cast<int>(text.size()); i++) {
    char c = text[i];
    if (c == '$' && i == 0) continue;
    if (c == '.' && !seenDot) {
      seenDot = true;
    } else if (!std::isdigit(static_cast<unsigned char>(c))) {
      return -1;
    } else if (seenDot) {
      if (centDigits == 2) return -1;
      cents = cents * 10 + (c - '0');
      centDigits++;
      seenDigit = true;
    } else {
      if (dollars > MAX_AMOUNT) return -1;  
      dollars = dollars * 10 + (c - '0');
      seenDigit = true;
    }
  }
  if (!seenDigit) return -1;
  if (centDigits == 1) cents = cents * 10;  
  return dollars * 100 + cents;
}


char askMenu() {
  std::string line;
  std::cout << "Choice: ";
  if (!std::getline(std::cin, line)) return 'Q';
  line = trim(line);
  if (line.size() != 1) return '?';
  return static_cast<char>(std::toupper(static_cast<unsigned char>(line[0])));
}

int askAmount(const std::string& prompt) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) return -1;
    int cents = parseCents(trim(line));
    if (cents > 0 && cents <= MAX_AMOUNT) return cents;
    std::cout << "Enter an amount from 0.01 to 10000.00.\n";
  }
}


std::string askName() {
  std::string line;
  while (true) {
    std::cout << "Owner name: ";
    if (!std::getline(std::cin, line)) return "";
    line = trim(line);
    if (line.size() >= 1 && line.size() <= 15) return line;
    std::cout << "Name must be 1 to 15 characters.\n";
  }
}


Account* findAccount(Account list[], int count, const std::string& id) {
  for (int i = 0; i < count; i++) {
    if (list[i].id == id) return &list[i];
  }
  return nullptr;
}

Account* askAccount(Account list[], int count, const std::string& prompt) {
  std::string line;
  std::cout << prompt;
  if (!std::getline(std::cin, line)) return nullptr;
  std::string id = toUpper(trim(line));
  Account* found = findAccount(list, count, id);
  if (found == nullptr) std::cout << "No account with ID \"" << id << "\".\n";
  return found;
}

void deposit(Account& acct, int cents) {
  acct.balanceCents = acct.balanceCents + cents;
}

bool withdraw(Account& acct, int cents) {
  if (cents > acct.balanceCents) {
    std::cout << "Insufficient funds in " << acct.id << ".\n";
    return false;
  }
  acct.balanceCents = acct.balanceCents - cents;
  return true;
}

void record(Transaction history[], int* count, const Account& acct,
            const std::string& kind, int cents) {
  if (*count >= MAX_HISTORY) return;
  history[*count] = {acct.id, kind, cents, acct.balanceCents};
  *count = *count + 1;
}


void printLine(int width) {
  std::cout << std::setfill('-') << std::setw(width) << "" << std::setfill(' ') << "\n";
}

void printMenu() {
  std::cout << "1  Show accounts\n"
            << "2  Open account\n"
            << "3  Deposit\n"
            << "4  Withdraw\n"
            << "5  Transfer\n"
            << "6  Show history\n"
            << "Q  Save statement and quit\n";
}

void printAccounts(const Account list[], int count) {
  int total = 0;
  std::cout << std::left << std::setw(6) << "ID"
            << std::setw(16) << "Owner"
            << std::right << std::setw(14) << "Balance" << "\n";
  printLine(36);
  for (int i = 0; i < count; i++) {
    std::cout << std::left << std::setw(6) << list[i].id
              << std::setw(16) << list[i].owner
              << std::right << std::setw(14) << list[i].balanceCents / 100.0 << "\n";
    total = total + list[i].balanceCents;
  }
  printLine(36);
  std::cout << std::left << std::setw(22) << "Total held"
            << std::right << std::setw(14) << total / 100.0 << "\n";
}

void printHistory(const Transaction history[], int count) {
  if (count == 0) {
    std::cout << "No transactions yet.\n";
    return;
  }
  std::cout << std::right << std::setw(3) << "#" << "  "
            << std::left << std::setw(6) << "ID"
            << std::setw(14) << "Type"
            << std::right << std::setw(12) << "Amount"
            << std::setw(12) << "Balance" << "\n";
  printLine(49);
  for (int i = 0; i < count; i++) {
    std::cout << std::right << std::setw(3) << i + 1 << "  "
              << std::left << std::setw(6) << history[i].accountId
              << std::setw(14) << history[i].kind
              << std::right << std::setw(12) << history[i].amountCents / 100.0
              << std::setw(12) << history[i].balanceAfterCents / 100.0 << "\n";
  }
}


bool writeStatement(const std::string& fileName, const Account list[], int accountCount,
                    const Transaction history[], int historyCount) {
  std::ofstream out(fileName);
  if (!out.is_open()) return false;
  out << std::fixed << std::setprecision(2);

  out << "Mini Bank Statement\n\n";
  out << std::left << std::setw(6) << "ID"
      << std::setw(16) << "Owner"
      << std::right << std::setw(14) << "Balance" << "\n";
  for (int i = 0; i < accountCount; i++) {
    out << std::left << std::setw(6) << list[i].id
        << std::setw(16) << list[i].owner
        << std::right << std::setw(14) << list[i].balanceCents / 100.0 << "\n";
  }

  out << "\n" << std::right << std::setw(3) << "#" << "  "
      << std::left << std::setw(6) << "ID"
      << std::setw(14) << "Type"
      << std::right << std::setw(12) << "Amount"
      << std::setw(12) << "Balance" << "\n";
  for (int i = 0; i < historyCount; i++) {
    out << std::right << std::setw(3) << i + 1 << "  "
        << std::left << std::setw(6) << history[i].accountId
        << std::setw(14) << history[i].kind
        << std::right << std::setw(12) << history[i].amountCents / 100.0
        << std::setw(12) << history[i].balanceAfterCents / 100.0 << "\n";
  }
  out << "\nTransactions: " << historyCount << "\n";

  out.close();
  return true;
}


int main() {
  Account accounts[MAX_ACCOUNTS];
  int accountCount = 2;
  accounts[0] = {"A101", "Maya Ortiz", 125000};  // 1,250.00
  accounts[1] = {"A102", "Jordan Kim", 40050};   // 400.50

  Transaction history[MAX_HISTORY];
  int historyCount = 0;

  std::cout << std::fixed << std::setprecision(2);
  std::cout << "=== Mini Bank ===\n\n";

  bool running = true;
  while (running) {
    printMenu();
    char choice = askMenu();
    std::cout << "\n";

    bool changesMoney = (choice >= '2' && choice <= '5');
    int rowsNeeded = 1;
    if (choice == '5') rowsNeeded = 2;

    if (changesMoney && historyCount + rowsNeeded > MAX_HISTORY) {
      std::cout << "The statement is full. Choose Q to save it.\n";
    } else if (choice == '1') {
      printAccounts(accounts, accountCount);
    } else if (choice == '2') {
      if (accountCount >= MAX_ACCOUNTS) {
        std::cout << "The bank is full (" << MAX_ACCOUNTS << " accounts).\n";
      } else {
        std::string name = askName();
        int cents = -1;
        if (name != "") cents = askAmount("Opening deposit: $");
        if (cents > 0) {
          Account& fresh = accounts[accountCount];  // reference to the next empty slot
          fresh.id = "A10";
          fresh.id += static_cast<char>('1' + accountCount);
          fresh.owner = name;
          fresh.balanceCents = cents;
          accountCount = accountCount + 1;
          record(history, &historyCount, fresh, "Open", cents);
          std::cout << "Opened " << fresh.id << " for " << fresh.owner << ".\n";
        }
      }
    } else if (choice == '3') {
      Account* acct = askAccount(accounts, accountCount, "Account ID: ");
      if (acct != nullptr) {
        int cents = askAmount("Deposit amount: $");
        if (cents > 0) {
          deposit(*acct, cents);
          record(history, &historyCount, *acct, "Deposit", cents);
          std::cout << "New balance for " << acct->id << ": $"
                    << acct->balanceCents / 100.0 << "\n";
        }
      }
    } else if (choice == '4') {
      Account* acct = askAccount(accounts, accountCount, "Account ID: ");
      if (acct != nullptr) {
        int cents = askAmount("Withdraw amount: $");
        if (cents > 0 && withdraw(*acct, cents)) {
          record(history, &historyCount, *acct, "Withdraw", cents);
          std::cout << "New balance for " << acct->id << ": $"
                    << acct->balanceCents / 100.0 << "\n";
        }
      }
    } else if (choice == '5') {
      Account* from = askAccount(accounts, accountCount, "From account ID: ");
      Account* to = nullptr;
      if (from != nullptr) to = askAccount(accounts, accountCount, "To account ID: ");
      if (from != nullptr && to != nullptr) {
        if (from == to) {
          std::cout << "Pick two different accounts.\n";
        } else {
          int cents = askAmount("Transfer amount: $");
          if (cents > 0 && withdraw(*from, cents)) {
            deposit(*to, cents);
            record(history, &historyCount, *from, "Transfer out", cents);
            record(history, &historyCount, *to, "Transfer in", cents);
            std::cout << "Moved $" << cents / 100.0 << " from " << from->id
                      << " to " << to->id << ".\n";
          }
        }
      }
    } else if (choice == '6') {
      printHistory(history, historyCount);
    } else if (choice == 'Q') {
      running = false;
    } else {
      std::cout << "Pick 1 to 6, or Q.\n";
    }
    std::cout << "\n";
  }

  printAccounts(accounts, accountCount);
  if (writeStatement("statement.txt", accounts, accountCount, history, historyCount)) {
    std::cout << "Wrote statement.txt\n";
  } else {
    std::cout << "Could not write statement.txt\n";
  }
  return 0;
}