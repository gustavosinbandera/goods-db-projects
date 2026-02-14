/**
 * @file app_database.hpp
 * @brief Root database object - holds all users and provides CRUD operations
 */
#ifndef APP_DATABASE_HPP
#define APP_DATABASE_HPP

#include "goods.h"
#include "dbscls.h"
#include "../entities/user.hpp"

USE_GOODS_NAMESPACE

class AppDatabase : public object {
public:
    ref<ArrayOfObject> users;

    AppDatabase();
    virtual ~AppDatabase() = default;

    void initialize() const;

    void addUser(ref<User> u);
    void listUsers() const;
    int getUserCount() const;
    ref<User> getUser(int idx) const;
    void removeUser(int idx);
    void clear();

    METACLASS_DECLARATIONS(AppDatabase, object);
};

#endif
