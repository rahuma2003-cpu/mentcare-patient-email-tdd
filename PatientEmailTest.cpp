// Mentcare Hospital System - Unit tests for patient email validation.
// TDD - Assignment 10: these tests were written first (Red phase).
// Each test: Setup (prepare data) -> Call (run the function) -> Assert (check result).
#include <string>

#include "../src/PatientEmail.h"
#include "mini_test.h"

using mentcare::isValidPatientEmail;

class PatientEmailTest : public minitest::Fixture {
protected:
    std::string validEmail;        // a known-good address reused by tests

    void SetUp() override {        // @Before
        validEmail = "patient.ali@mentcare.ly";
    }
    void TearDown() override {     // @After
        validEmail.clear();
    }
};

// ----- Valid addresses -----

TEST_F(PatientEmailTest, BaseEmailIsValid) {
    // Call
    bool valid = isValidPatientEmail(validEmail);
    // Assert
    EXPECT_TRUE(valid);
}

TEST_F(PatientEmailTest, SubdomainEmailIsValid) {
    EXPECT_TRUE(isValidPatientEmail("p_01@records.mentcare.com"));
}

// ----- Missing parts -----

TEST_F(PatientEmailTest, EmptyEmailIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail(""));
}

TEST_F(PatientEmailTest, EmailWithoutAtIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail("patient.alimentcare.ly"));
}

TEST_F(PatientEmailTest, EmailWithTwoAtSignsIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail("patient@ali@mentcare.ly"));
}

TEST_F(PatientEmailTest, EmailWithEmptyNameIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail("@mentcare.ly"));
}

// ----- Characters -----

TEST_F(PatientEmailTest, EmailWithSpaceIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail("patient ali@mentcare.ly"));
}

TEST_F(PatientEmailTest, EmailWithForbiddenSymbolIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail("patient!ali@mentcare.ly"));
}

// ----- Domain parts -----

TEST_F(PatientEmailTest, DomainWithEmptyPartIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail("patient.ali@mentcare..ly"));
}

TEST_F(PatientEmailTest, ExtensionWithDigitsIsInvalid) {
    EXPECT_FALSE(isValidPatientEmail("patient.ali@mentcare.l1"));
}

// ----- Boundary values: extension length from 2 to 6 letters -----

TEST_F(PatientEmailTest, ExtensionBoundaries) {
    EXPECT_FALSE(isValidPatientEmail("patient.ali@mentcare.l"));        // 1 letter  (Min - 1)
    EXPECT_TRUE(isValidPatientEmail("patient.ali@mentcare.ly"));        // 2 letters (Min)
    EXPECT_TRUE(isValidPatientEmail("patient.ali@mentcare.health"));    // 6 letters (Max)
    EXPECT_FALSE(isValidPatientEmail("patient.ali@mentcare.medical"));  // 7 letters (Max + 1)
}

// ----- Boundary values: total length up to 120 characters -----

TEST_F(PatientEmailTest, EmailOf120CharactersIsValid) {
    // Setup
    std::string email = std::string(108, 'p') + "@mentcare.ly";
    EXPECT_EQ(120u, email.size());
    // Call + Assert
    EXPECT_TRUE(isValidPatientEmail(email));
}

TEST_F(PatientEmailTest, EmailOf121CharactersIsInvalid) {
    std::string email = std::string(109, 'p') + "@mentcare.ly";
    EXPECT_EQ(121u, email.size());
    EXPECT_FALSE(isValidPatientEmail(email));
}

int main() {
    return minitest::runAllTests();
}
