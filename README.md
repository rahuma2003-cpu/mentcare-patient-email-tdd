# Mentcare – Assignment 10: TDD cycle (Red – Green – Refactor) in C++

**Patient email validation (function + regex)** for the Mentcare hospital system, developed test-first in C++17.

```cpp
bool mentcare::isValidPatientEmail(const std::string& email);
```

## Rules covered by the tests
1. Not empty, maximum 120 characters (boundary: 120 accepted, 121 rejected)
2. Exactly one `@`
3. Name not empty; only letters, digits, `.` `_` `-`
4. Domain parts separated by dots, no empty part
5. Extension: letters only, 2 to 6 letters (boundaries 1/2/6/7)
6. No spaces or symbols such as `!`

## TDD phases (documented in the report with code and test results)
| Step | Phase | Result |
|---|---|---|
| 1 | RED – 13 tests written first, no logic in the code | 13 failed |
| 2 | GREEN – simplest code that makes every test pass | 13 passed |
| 3 | REFACTOR – manual parsing replaced by one std::regex + named length constant; tests unchanged | 13 passed |

## Files
```
PatientEmail.h          interface
PatientEmail.cpp        production code (final version after refactoring)
PatientEmailTest.cpp    unit tests (Setup -> Call -> Assert)
mini_test.h             small JUnit-style test harness (SetUp = @Before, TearDown = @After)
run_tests.bat / .sh     compile and run
```

## Run
Windows: double-click `run_tests.bat` (needs g++ from MinGW / Code::Blocks / Dev-C++)
Linux / macOS: `./run_tests.sh`
