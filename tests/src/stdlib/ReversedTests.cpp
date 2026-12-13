#include <catch2/catch_test_macros.hpp>

#include "fixtures/EnvironmentFixture.hpp"

TEST_CASE_METHOD(tests::EnvironmentFixture, "The reversed() builtin") {
    REQUIRE(
        render(R"({%- set list = [1, 2, 3] -%}
{{ list }}
{{ reversed(list) }}
{{ list }})")
        ==
        R"([1,2,3]
[3,2,1]
[1,2,3])"
    );

}
