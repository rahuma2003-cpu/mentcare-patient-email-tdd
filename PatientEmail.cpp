// Mentcare Hospital System - Patient email validation.
// REFACTOR phase: the manual parsing (about 40 lines) is replaced by one
// regular expression that states the whole rule in a single place.
//
//   name   : letters, digits, '.', '_', '-'   (at least one)
//   domain : one or more parts "xxx." made of letters, digits, '-'
//   ext    : 2 to 6 letters
//
// The length limit stays a separate, named constant. Tests are unchanged.
#include "PatientEmail.h"

#include <regex>

namespace mentcare {

namespace {
const std::size_t MAX_EMAIL_LENGTH = 120;
const std::regex EMAIL_PATTERN(R"(^[A-Za-z0-9._-]+@([A-Za-z0-9-]+\.)+[A-Za-z]{2,6}$)");
}  // namespace

bool isValidPatientEmail(const std::string& email) {
    return email.size() <= MAX_EMAIL_LENGTH && std::regex_match(email, EMAIL_PATTERN);
}

}  // namespace mentcare
