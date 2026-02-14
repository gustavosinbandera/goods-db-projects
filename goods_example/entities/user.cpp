/**
 * @file user.cpp
 */
#include "user.hpp"
#include "clinical_record.hpp"
#include <iostream>

USE_GOODS_NAMESPACE

User::User(const char* n, const char* ph, const char* e)
    : object(self_class)
    , name(String::create(n ? n : ""))
    , phone(String::create(ph ? ph : ""))
    , email(String::create(e ? e : ""))
    , clinicalRecord(NEW ClinicalRecord)
{}

field_descriptor& User::describe_components() {
    return FIELD(name), FIELD(phone), FIELD(email), FIELD(clinicalRecord);
}

const char* User::getName() const {
    return !name.is_nil() ? name->get_text() : "";
}

const char* User::getPhone() const {
    return !phone.is_nil() ? phone->get_text() : "";
}

const char* User::getEmail() const {
    return !email.is_nil() ? email->get_text() : "";
}

void User::setName(const char* n) {
    if (!name.is_nil()) modify(name)->replace(n ? n : "");
    else name = String::create(n ? n : "");
}

void User::setPhone(const char* ph) {
    if (!phone.is_nil()) modify(phone)->replace(ph ? ph : "");
    else phone = String::create(ph ? ph : "");
}

void User::setEmail(const char* e) {
    if (!email.is_nil()) modify(email)->replace(e ? e : "");
    else email = String::create(e ? e : "");
}

void User::print() const {
    std::cout << "  [User] " << getName()
              << " | " << getPhone()
              << " | " << getEmail() << std::endl;
}

REGISTER(User, object, optimistic_repeatable_read_scheme);
