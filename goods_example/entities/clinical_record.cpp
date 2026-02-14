/**
 * @file clinical_record.cpp
 */
#include "clinical_record.hpp"
#include <iostream>

USE_GOODS_NAMESPACE

ClinicalRecord::ClinicalRecord()
    : object(self_class)
    , entries(ArrayOfObject::create())
{}

field_descriptor& ClinicalRecord::describe_components() {
    return FIELD(entries);
}

int ClinicalRecord::getEntryCount() const {
    return (int)entries->length();
}

ref<ClinicalEntry> ClinicalRecord::getEntry(int idx) const {
    if (idx < 0 || idx >= getEntryCount()) return ref<ClinicalEntry>();
    anyref ar = entries->getat(idx);
    return (ref<ClinicalEntry>&)ar;
}

void ClinicalRecord::addDisease(const char* desc, const char* date) {
    ref<ClinicalEntry> e = NEW ClinicalEntry(ENTRY_DISEASE, desc, date);
    modify(entries)->push(anyref(e));
}

void ClinicalRecord::addMedication(const char* desc, const char* date) {
    ref<ClinicalEntry> e = NEW ClinicalEntry(ENTRY_MEDICATION, desc, date);
    modify(entries)->push(anyref(e));
}

void ClinicalRecord::addNote(const char* desc, const char* date) {
    ref<ClinicalEntry> e = NEW ClinicalEntry(ENTRY_NOTE, desc, date);
    modify(entries)->push(anyref(e));
}

void ClinicalRecord::addEntry(ref<ClinicalEntry> entry) {
    if (!entry.is_nil()) modify(entries)->push(anyref(entry));
}

void ClinicalRecord::removeEntry(int idx) {
    if (idx >= 0 && idx < getEntryCount()) {
        modify(entries)->remove(idx);
    }
}

void ClinicalRecord::listAll() const {
    const int n = getEntryCount();
    std::cout << "\n  --- Clinical history (" << n << " entries) ---\n";
    for (int i = 0; i < n; ++i) {
        ref<ClinicalEntry> e = getEntry(i);
        if (!e.is_nil()) {
            std::cout << "  " << (i + 1) << ". ";
            e->print();
        }
    }
    std::cout << "  ------------------------------\n";
}

void ClinicalRecord::listDiseases() const {
    std::cout << "\n  Diseases:\n";
    for (int i = 0; i < getEntryCount(); ++i) {
        ref<ClinicalEntry> e = getEntry(i);
        if (!e.is_nil() && e->getType() == ENTRY_DISEASE) {
            std::cout << "    - " << e->getDescription();
            if (e->getDate()[0]) std::cout << " (" << e->getDate() << ")";
            std::cout << "\n";
        }
    }
}

void ClinicalRecord::listMedications() const {
    std::cout << "\n  Medications:\n";
    for (int i = 0; i < getEntryCount(); ++i) {
        ref<ClinicalEntry> e = getEntry(i);
        if (!e.is_nil() && e->getType() == ENTRY_MEDICATION) {
            std::cout << "    - " << e->getDescription();
            if (e->getDate()[0]) std::cout << " (" << e->getDate() << ")";
            std::cout << "\n";
        }
    }
}

REGISTER(ClinicalRecord, object, optimistic_repeatable_read_scheme);
