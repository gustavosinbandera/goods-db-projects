/**
 * @file clinical_record.hpp
 * @brief Clinical history record containing diseases, medications, and notes
 */
#ifndef CLINICAL_RECORD_HPP
#define CLINICAL_RECORD_HPP

#include "goods.h"
#include "dbscls.h"
#include "clinical_entry.hpp"

USE_GOODS_NAMESPACE

class ClinicalRecord : public object {
public:
    ref<ArrayOfObject> entries;

    ClinicalRecord();
    virtual ~ClinicalRecord() = default;

    int getEntryCount() const;
    ref<ClinicalEntry> getEntry(int idx) const;

    void addDisease(const char* desc, const char* date = "");
    void addMedication(const char* desc, const char* date = "");
    void addNote(const char* desc, const char* date = "");
    void addEntry(ref<ClinicalEntry> entry);

    void removeEntry(int idx);
    void listAll() const;
    void listDiseases() const;
    void listMedications() const;

    METACLASS_DECLARATIONS(ClinicalRecord, object);
};

#endif
