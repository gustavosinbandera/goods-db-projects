/**
 * @file clinical_entry.cpp
 */
#include "clinical_entry.hpp"
#include <iostream>

USE_GOODS_NAMESPACE

ClinicalEntry::ClinicalEntry(int4 t, const char* desc, const char* d)
    : object(self_class)
    , type(t)
    , description(String::create(desc ? desc : ""))
    , date(String::create(d ? d : ""))
{}

field_descriptor& ClinicalEntry::describe_components() {
    return FIELD(type), FIELD(description), FIELD(date);
}

const char* ClinicalEntry::getDescription() const {
    return !description.is_nil() ? description->get_text() : "";
}

const char* ClinicalEntry::getDate() const {
    return !date.is_nil() ? date->get_text() : "";
}

void ClinicalEntry::setDescription(const char* desc) {
    if (!description.is_nil()) modify(description)->replace(desc ? desc : "");
    else description = String::create(desc ? desc : "");
}

void ClinicalEntry::setDate(const char* d) {
    if (!date.is_nil()) modify(date)->replace(d ? d : "");
    else date = String::create(d ? d : "");
}

void ClinicalEntry::print() const {
    const char* typeStr = (type == ENTRY_DISEASE) ? "Disease" :
                          (type == ENTRY_MEDICATION) ? "Medication" : "Note";
    std::cout << "    [" << typeStr << "] " << getDescription();
    if (getDate()[0] != '\0') std::cout << " (Date: " << getDate() << ")";
    std::cout << std::endl;
}

REGISTER(ClinicalEntry, object, optimistic_repeatable_read_scheme);
