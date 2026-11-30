// mini_test.h - A tiny unit-testing harness (JUnit / GoogleTest style)
// No installation needed: just include this header and compile with g++.
//
//   JUnit (lecture)        ->  this harness
//   @Before  setUp()       ->  void SetUp()    override
//   @After   tearDown()    ->  void TearDown() override
//   @Test                  ->  TEST_F(Fixture, TestName)
//   assertTrue / assertFalse / assertEquals
//                          ->  EXPECT_TRUE / EXPECT_FALSE / EXPECT_EQ
#ifndef MINI_TEST_H
#define MINI_TEST_H

#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace minitest {

struct Fixture {                 // base class for every test fixture
    virtual ~Fixture() = default;
    virtual void SetUp() {}      // runs BEFORE each test (@Before)
    virtual void TearDown() {}   // runs AFTER  each test (@After)
    bool failed = false;
};

struct TestCase {
    std::string name;
    std::function<Fixture*()> create;
    std::function<void(Fixture*)> body;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const std::string& name, std::function<Fixture*()> create,
              std::function<void(Fixture*)> body) {
        registry().push_back({name, create, body});
    }
};

inline void reportFailure(Fixture* f, const char* file, int line, const std::string& msg) {
    f->failed = true;
    std::cout << "    FAILED at " << file << ":" << line << " -> " << msg << "\n";
}

inline int runAllTests() {
    int passed = 0, failed = 0;
    std::cout << "[==========] Running " << registry().size() << " tests\n";
    for (auto& t : registry()) {
        Fixture* f = t.create();
        try {
            f->SetUp();                       // Setup
            t.body(f);                        // Call + Assert
            f->TearDown();                    // Teardown
        } catch (const std::exception& e) {
            f->failed = true;
            std::cout << "    EXCEPTION: " << e.what() << "\n";
        }
        std::cout << (f->failed ? "[  FAILED  ] " : "[       OK ] ") << t.name << "\n";
        f->failed ? ++failed : ++passed;
        delete f;
    }
    std::cout << "[==========] " << registry().size() << " tests ran\n";
    std::cout << "[  PASSED  ] " << passed << " tests\n";
    if (failed) std::cout << "[  FAILED  ] " << failed << " tests\n";
    return failed == 0 ? 0 : 1;
}

}  // namespace minitest

#define TEST_F(FIXTURE, NAME)                                                   \
    struct FIXTURE##_##NAME : FIXTURE { void Run(); };                          \
    static minitest::Registrar reg_##FIXTURE##_##NAME(                          \
        #FIXTURE "." #NAME,                                                     \
        [] { return static_cast<minitest::Fixture*>(new FIXTURE##_##NAME()); }, \
        [](minitest::Fixture* f) { static_cast<FIXTURE##_##NAME*>(f)->Run(); });\
    void FIXTURE##_##NAME::Run()

#define EXPECT_TRUE(cond) \
    if (!(cond)) minitest::reportFailure(this, __FILE__, __LINE__, "expected true: " #cond)
#define EXPECT_FALSE(cond) \
    if (cond) minitest::reportFailure(this, __FILE__, __LINE__, "expected false: " #cond)
#define EXPECT_EQ(expected, actual) \
    if (!((expected) == (actual))) minitest::reportFailure(this, __FILE__, __LINE__, \
        "expected " #expected " == " #actual)

#endif  // MINI_TEST_H
