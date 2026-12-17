#pragma once

#include "catch2/catch_test_macros.hpp"
#include "fixtures/EnvironmentFixture.hpp"
#include "iris/data/DataObject.hpp"
#include "iris/exceptions.hpp"
#include <iris/iris.hpp>

namespace tests {

struct FunctionFixture : public EnvironmentFixture {

    FunctionFixture() {
        env.add_callback("add", 2, [](iris::Arguments& args) {
            REQUIRE(args.size() == 2);

            return iris::DataObject(
                args.at(0)->get<iris::Int>() +
                args.at(1)->get<iris::Int>()
            );
        });
        env.add_callback("sub", 2, [](iris::Arguments& args) {
            REQUIRE(args.size() == 2);

            return iris::DataObject(
                args.at(0)->get<iris::Int>() - args.at(1)->get<iris::Int>()
            );
        });
        env.add_void_callback("throw", 1, [](const iris::Arguments& args) {
            const auto& type = args.at(0)->get<iris::String>();

            if (type == "callback") {
                throw iris::CallbackError("This is a CallbackError");
            }
        });
        env.add_callback("getArgs", [](iris::Arguments& args) {
            iris::Array out;

            out.reserve(args.size());
            for (auto& arg : args) {
                out.push_back(*arg);
            }

            return out;
        });
    }
};

}
