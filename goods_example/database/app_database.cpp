/**
 * @file app_database.cpp
 */
#include "app_database.hpp"
#include <iostream>

USE_GOODS_NAMESPACE

AppDatabase::AppDatabase()
    : object(self_class)
    , users(ArrayOfObject::create())
{}

void AppDatabase::initialize() const {
    if (is_abstract_root()) {
        ref<AppDatabase> root = this;
        modify(root)->become(NEW AppDatabase);
    }
}

field_descriptor& AppDatabase::describe_components() {
    return FIELD(users);
}

void AppDatabase::addUser(ref<User> u) {
    if (!u.is_nil()) modify(users)->push(anyref(u));
}

void AppDatabase::listUsers() const {
    const int n = (int)users->length();
    std::cout << "\n--- Registered users (" << n << ") ---\n";
    for (int i = 0; i < n; ++i) {
        anyref ar = users->getat(i);
        ref<User> u = (ref<User>&)ar;
        if (!u.is_nil()) {
            std::cout << (i + 1) << ". ";
            u->print();
        }
    }
    std::cout << "---------------------------------\n\n";
}

int AppDatabase::getUserCount() const {
    return (int)users->length();
}

ref<User> AppDatabase::getUser(int idx) const {
    if (idx < 0 || idx >= getUserCount()) return ref<User>();
    anyref ar = users->getat(idx);
    return (ref<User>&)ar;
}

void AppDatabase::removeUser(int idx) {
    if (idx >= 0 && idx < getUserCount()) {
        modify(users)->remove(idx);
    }
}

void AppDatabase::clear() {
    modify(this)->users = ArrayOfObject::create();
}

REGISTER(AppDatabase, object, optimistic_repeatable_read_scheme);
