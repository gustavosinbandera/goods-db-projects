/**
 * @file clinical_entry.hpp
 * @brief Single clinical history entry (disease, medication, or note)
 */
#ifndef CLINICAL_ENTRY_HPP
#define CLINICAL_ENTRY_HPP

#include "goods.h"
#include "dbscls.h"

USE_GOODS_NAMESPACE

/** Type of clinical entry */
enum ClinicalEntryType {
    ENTRY_DISEASE = 0,
    ENTRY_MEDICATION = 1,
    ENTRY_NOTE = 2
};

class ClinicalEntry : public object {
public:
    int4 type;           /**< ENTRY_DISEASE, ENTRY_MEDICATION, or ENTRY_NOTE */
    ref<String> description;
    ref<String> date;    /**< Optional date string */

    ClinicalEntry(int4 t, const char* desc, const char* d = "");
    virtual ~ClinicalEntry() = default;

    int4 getType() const { return type; }
    const char* getDescription() const;
    const char* getDate() const;

    void setDescription(const char* desc);
    void setDate(const char* d);

    void print() const;

    METACLASS_DECLARATIONS(ClinicalEntry, object);
};

#endif
