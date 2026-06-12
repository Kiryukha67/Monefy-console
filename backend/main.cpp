#include <iostream>
#include "models/Account.h"
#include "models/Category.h"
#include "storage/AccountStorage.h"
#include "storage/CategoryStorage.h"
#include "services/TransactionService.h"
#include "services/AuthService.h"
#include <windows.h>
using namespace std;

void printMainMenu() {
    cout << "\n===============================" << endl;
    cout << "       💰 MONEFY APP 💰      " << endl;
    cout << "===============================" << endl;
    cout << "1. Додати дохід" << endl;
    cout << "2. Додати витрату" << endl;
    cout << "3. Показати аналітику витрат" << endl;
    cout << "4. Показати історію транзакцій" << endl;
    cout << "0. Вийти" << endl;
    cout << "===============================" << endl;
    cout << "Оберіть дію: ";
}

void printAuthMenu() {
    cout << "\n===============================" << endl;
    cout << "    ВХІД У СИСТЕМУ MONEFY      " << endl;
    cout << "===============================" << endl;
    cout << "1. Увійти" << endl;
    cout << "2. Реєстрація" << endl;
    cout << "0. Вийти" << endl;
    cout << "===============================" << endl;
    cout << "Оберіть дію: ";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);  

    AuthService authService;
    AccountStorage accountStorage;
    CategoryStorage categoryStorage;
    TransactionService txService;

    int authChoice;
    bool isAuthenticated = false;

    do {
        printAuthMenu();
        cin >> authChoice;

        if (authChoice >= 1 && authChoice <= 2) {
            string username, password, secretWord;
            cout << "Логін: ";
            cin >> username;

            if (authChoice == 1) {
                cout << "Пароль: ";
                cin >> password;
                if (authService.login(username.c_str(), password.c_str())) {
                    cout << "[УСПІХ] Вітаємо, " << authService.getCurrentUser()->username << "!" << endl;
                    isAuthenticated = true;
                } else {
                    cout << "[ПОМИЛКА] Невірний логін або пароль." << endl;
                }
            } else if (authChoice == 2) {
                cout << "Придумайте пароль: ";
                cin >> password;
                cout << "Введіть секретне слово (для відновлення пароля): ";
                cin >> secretWord;
                if (authService.registerUser(username.c_str(), password.c_str(), secretWord.c_str())) {
                    cout << "[УСПІХ] Користувача зареєстровано! Тепер увійдіть." << endl;
                } else {
                    cout << "[ПОМИЛКА] Такий логін вже зайнятий." << endl;
                }
            }
        } else if (authChoice == 0) {
            cout << "Програма завершена." << endl;
            return 0;
        }
    } while (!isAuthenticated);

    Account defaultAcc;
    if (!accountStorage.getAccountById(1, defaultAcc)) {
        defaultAcc = {1, "Main Card", 5000.0}; 
        accountStorage.addAccount(defaultAcc);
    }

    Category incomeCat, expenseCat;
    if (!categoryStorage.getCategoryById(1, incomeCat)) {
        incomeCat = {1, "Salary", true};
        categoryStorage.addCategory(incomeCat);
    }
    if (!categoryStorage.getCategoryById(2, expenseCat)) {
        expenseCat = {2, "Food", false};
        categoryStorage.addCategory(expenseCat);
    }

    int choice;
    do {
        printMainMenu();
        cin >> choice;

        if (choice == 1 || choice == 2) {
            double amount;
            char date[20];

            do {
                cout << "Введіть суму (позитивне число): ";
                cin >> amount;
                if (amount <= 0) {
                    cout << "[ПОМИЛКА] Сума повинна бути більшою за нуль!" << endl;
                }
            } while (amount <= 0);

            cout << "Введіть дату (наприклад, 22-03-2026): ";
            cin >> date;

            bool isIncome = (choice == 1);
            int categoryId = isIncome ? 1 : 2; 
            int accountId = 1;

            if (txService.addTransaction(amount, isIncome, (const char*)date, categoryId, accountId)) {
                cout << "[УСПІХ] Транзакцію збережено!" << endl;
            } else {
                cout << "[ПОМИЛКА] Не вдалося зберегти (можливо, недостатньо коштів на рахунку)." << endl;
            }
        } 
        else if (choice == 3) {
            CategoryTotal totals[10];
            int count = 0;
            cout << "\n--- Аналітика витрат ---" << endl;
            txService.getAnalytics(false, totals, count, 10);
            
            if (count == 0) cout << "Витрат ще немає." << endl;
            for (int i = 0; i < count; i++) {
                cout << "Категорія ID " << totals[i].categoryId << " | Всього витрачено: " << totals[i].totalAmount << " UAH" << endl;
            }
        }
        else if (choice == 4) {
            Transaction history[100];
            int count = 0;
            cout << "\n--- Історія транзакцій ---" << endl;
            txService.getTransactionHistory(history, count, 100);
            
            if (count == 0) cout << "Історія порожня." << endl;
            for (int i = 0; i < count; i++) {
                cout << "ID: " << history[i].id << " | Дата: " << history[i].date << " | Сума: " 
                     << (history[i].isIncome ? "+" : "-") << history[i].amount << " UAH" << endl;
            }
        }
    } while (choice != 0);

    cout << "Програма завершена. Гарного дня!" << endl;
    return 0;
}