/**
 * @file user.hpp
 * @brief Persistent User entity for GOODS (name, phone, email)
 */
#ifndef USER_HPP
#define USER_HPP

#include "goods.h"
#include "dbscls.h"

USE_GOODS_NAMESPACE

class ClinicalRecord;

class User : public object {
public:
    ref<String> name;
    ref<String> phone;
    ref<String> email;
    ref<ClinicalRecord> clinicalRecord;

    User(const char* n, const char* ph, const char* e);
    virtual ~User() = default;

    const char* getName() const;
    const char* getPhone() const;
    const char* getEmail() const;

    void setName(const char* n);
    void setPhone(const char* ph);
    void setEmail(const char* e);

    void print() const;

    METACLASS_DECLARATIONS(User, object);
};

#endif
