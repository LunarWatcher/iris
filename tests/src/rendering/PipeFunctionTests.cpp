#include <catch2/catch_test_macros.hpp>

#include <fixtures/FunctionFixture.hpp>

TEST_CASE_METHOD(
    tests::FunctionFixture,
    "Pipe syntax for function invocation"
) {
    SECTION("Single call") {
        REQUIRE(
            render("{{ 1 | getArgs(4) }}")
            ==
            "[1,4]"
        );
        REQUIRE(
            render("{{ 1 | add(4) }}")
            ==
            "5"
        );
        REQUIRE(
            render("{{ 1 | sub(4) }}")
            ==
            "-3"
        );
        REQUIRE(
            render("{{ 4 | sub(1) }}")
            ==
            "3"
        );
    }

    SECTION("Chained calls") {
        REQUIRE(
            // 4 + 3 - 6 - (-2)
            render("{{ 4 | add(3) | sub(6) | sub(-2)}}")
            ==
            "3"
        );
        REQUIRE(
            render("{{ 4 | add(3) | sub(6) | getArgs(-2) }}")
            ==
            "[1,-2]"
        );
    }

    SECTION("Documentation examples") {
        // If any of the tests here fail (and fail correctly due to design changes), pipe-syntax.md must be updated.
        REQUIRE(
            render("{{ [ 3, 2, 1 ] | sort }}")
            ==
            "[1,2,3]"
        );
        REQUIRE(
            render(R"({{ { "k": "v"} | existsIn("k") }})")
            ==
            "true"
        );
    }
}
