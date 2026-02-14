/**
 * @file main.cpp
 * @brief Clinical records app - User registration and clinical history management
 */
#include "goods.h"
#include "dbscls.h"
#include "../entities/user.hpp"
#include "../entities/clinical_record.hpp"
#include "../entities/clinical_entry.hpp"
#include "../database/app_database.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <limits>

USE_GOODS_NAMESPACE

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static void showMainMenu() {
    std::cout << "\n=== Clinical Records - Main Menu ===\n";
    std::cout << "1. List users\n";
    std::cout << "2. Add user\n";
    std::cout << "3. Edit user\n";
    std::cout << "4. Delete user\n";
    std::cout << "5. Manage clinical history\n";
    std::cout << "6. Clear database\n";
    std::cout << "7. Exit\n";
    std::cout << "Option: ";
}

static void showClinicalMenu() {
    std::cout << "\n--- Clinical History ---\n";
    std::cout << "1. Add disease\n";
    std::cout << "2. Add medication\n";
    std::cout << "3. Add note\n";
    std::cout << "4. List all entries\n";
    std::cout << "5. Remove entry\n";
    std::cout << "6. Back to main menu\n";
    std::cout << "Option: ";
}

static void addUser(ref<AppDatabase> db) {
    std::string name, phone, email;
    clearInput();
    std::cout << "Name: ";
    std::getline(std::cin, name);
    std::cout << "Phone: ";
    std::getline(std::cin, phone);
    std::cout << "Email: ";
    std::getline(std::cin, email);
    ref<User> u = NEW User(name.c_str(), phone.c_str(), email.c_str());
    modify(db)->addUser(u);
    std::cout << "[OK] User added.\n";
}

static void editUser(ref<AppDatabase> db) {
    int n = db->getUserCount();
    if (n == 0) {
        std::cout << "[Info] No users to edit.\n";
        return;
    }
    db->listUsers();
    std::cout << "User index to edit (1-" << n << "): ";
    int idx;
    std::cin >> idx;
    if (std::cin.fail() || idx < 1 || idx > n) {
        std::cout << "[Error] Invalid index.\n";
        return;
    }
    ref<User> u = db->getUser(idx - 1);
    if (u.is_nil()) return;
    std::string name, phone, email;
    clearInput();
    std::cout << "New name [" << u->getName() << "]: ";
    std::getline(std::cin, name);
    std::cout << "New phone [" << u->getPhone() << "]: ";
    std::getline(std::cin, phone);
    std::cout << "New email [" << u->getEmail() << "]: ";
    std::getline(std::cin, email);
    if (!name.empty()) modify(u)->setName(name.c_str());
    if (!phone.empty()) modify(u)->setPhone(phone.c_str());
    if (!email.empty()) modify(u)->setEmail(email.c_str());
    std::cout << "[OK] User updated.\n";
}

static void deleteUser(ref<AppDatabase> db) {
    int n = db->getUserCount();
    if (n == 0) {
        std::cout << "[Info] No users to delete.\n";
        return;
    }
    db->listUsers();
    std::cout << "User index to delete (1-" << n << "): ";
    int idx;
    std::cin >> idx;
    if (std::cin.fail() || idx < 1 || idx > n) {
        std::cout << "[Error] Invalid index.\n";
        return;
    }
    modify(db)->removeUser(idx - 1);
    std::cout << "[OK] User deleted.\n";
}

static void manageClinicalHistory(database& dbConn, ref<AppDatabase> appDb) {
    int n = appDb->getUserCount();
    if (n == 0) {
        std::cout << "[Info] No users. Add a user first.\n";
        return;
    }
    appDb->listUsers();
    std::cout << "Select user index (1-" << n << "): ";
    int idx;
    std::cin >> idx;
    if (std::cin.fail() || idx < 1 || idx > n) {
        std::cout << "[Error] Invalid index.\n";
        return;
    }

    int opt;
    do {
        dbConn.get_root(appDb);
        ref<User> u = appDb->getUser(idx - 1);
        if (u.is_nil()) {
            std::cout << "[Error] User no longer exists.\n";
            break;
        }
        ref<ClinicalRecord> rec = u->clinicalRecord;
        if (rec.is_nil()) break;

        std::cout << "\n--- Clinical history for: " << u->getName() << " ---\n";
        showClinicalMenu();
        std::cin >> opt;
        if (std::cin.fail()) {
            clearInput();
            opt = 0;
        }

        switch (opt) {
            case 1: {
                std::string desc, date;
                clearInput();
                std::cout << "Disease description: ";
                std::getline(std::cin, desc);
                std::cout << "Date (optional): ";
                std::getline(std::cin, date);
                modify(rec)->addDisease(desc.c_str(), date.c_str());
                std::cout << "[OK] Disease added.\n";
                break;
            }
            case 2: {
                std::string desc, date;
                clearInput();
                std::cout << "Medication description: ";
                std::getline(std::cin, desc);
                std::cout << "Date (optional): ";
                std::getline(std::cin, date);
                modify(rec)->addMedication(desc.c_str(), date.c_str());
                std::cout << "[OK] Medication added.\n";
                break;
            }
            case 3: {
                std::string desc, date;
                clearInput();
                std::cout << "Note: ";
                std::getline(std::cin, desc);
                std::cout << "Date (optional): ";
                std::getline(std::cin, date);
                modify(rec)->addNote(desc.c_str(), date.c_str());
                std::cout << "[OK] Note added.\n";
                break;
            }
            case 4:
                rec->listAll();
                break;
            case 5: {
                int cnt = rec->getEntryCount();
                if (cnt == 0) {
                    std::cout << "[Info] No entries to remove.\n";
                    break;
                }
                rec->listAll();
                std::cout << "Entry index to remove (1-" << cnt << "): ";
                int ei;
                std::cin >> ei;
                if (std::cin.fail() || ei < 1 || ei > cnt) {
                    std::cout << "[Error] Invalid index.\n";
                    break;
                }
                modify(rec)->removeEntry(ei - 1);
                std::cout << "[OK] Entry removed.\n";
                break;
            }
            case 6:
                break;
            default:
                std::cout << "Invalid option.\n";
        }
    } while (opt != 6);
}

static void clearDatabase(ref<AppDatabase> db) {
    std::cout << "Are you sure you want to clear the database? (y/n): ";
    char c;
    std::cin >> c;
    if (c == 'y' || c == 'Y') {
        modify(db)->clear();
        std::cout << "[OK] Database cleared.\n";
    } else {
        std::cout << "Operation cancelled.\n";
    }
}

int main(int argc, char* argv[]) {
    task::initialize(task::huge_stack);

    const char* cfg = (argc >= 2) ? argv[1] : "config/database.cfg";
    database db;

    if (!db.open(cfg)) {
        std::cerr << "[Error] Could not connect to database.\n";
        std::cerr << "Ensure GOODS server (goodsrv) is running:\n";
        std::cerr << "  goodsrv config/database.cfg\n";
        return 1;
    }

    try {
        storage_root::self_class.mop = &optimistic_repeatable_read_scheme;

        ref<AppDatabase> appDb;
        db.get_root(appDb);
        appDb->initialize();

        int option;
        do {
            db.get_root(appDb);
            showMainMenu();
            std::cin >> option;
            if (std::cin.fail()) {
                clearInput();
                option = 0;
            }
            switch (option) {
                case 1: appDb->listUsers(); break;
                case 2: addUser(appDb); break;
                case 3: editUser(appDb); break;
                case 4: deleteUser(appDb); break;
                case 5: manageClinicalHistory(db, appDb); break;
                case 6: clearDatabase(appDb); break;
                case 7: std::cout << "Goodbye.\n"; break;
                default: std::cout << "Invalid option.\n";
            }
        } while (option != 7);

        db.close();
        return 0;
    }
    catch (QueryException& e) {
        std::cerr << "\n[Error] " << e.msg << "\n";
        return 1;
    }
    catch (dbException&) {
        std::cerr << "\n[Error] Database exception\n";
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "\n[Unexpected error] " << e.what() << "\n";
        return 1;
    }
}
