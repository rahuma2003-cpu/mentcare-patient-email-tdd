// Mentcare Hospital System - Patient email validation (interface).
#ifndef PATIENT_EMAIL_H
#define PATIENT_EMAIL_H

#include <string>

namespace mentcare {

// Returns true if the email entered in a patient record is valid.
bool isValidPatientEmail(const std::string& email);

}  // namespace mentcare

#endif  // PATIENT_EMAIL_H
