#include "function_storage.hpp"
#include "exceptions.hpp"
#include <string>
#include <string_view>

namespace iris {

void FunctionStorage::add_callback(std::string_view name, int num_args, const CallbackFunction& callback) {
    auto res = function_storage[static_cast<std::string>(name)]
        .signatures
        .insert({num_args, FunctionData {Operation::Callback, callback}});
    if (!res.second) [[unlikely]] {
        throw IrisError(
            "data",
            std::format(
                "Developer error: Failed to register C++ function: a function with the name {} "
                "and {} arguments is already defined",
                name,
                num_args
            ),
            ErrorType::General
        );
    }
}
void FunctionStorage::add_global_macro(
    std::string_view name,
    const std::shared_ptr<MacroStatementNode>& macroNode
) {
    if (macroNode == nullptr) [[unlikely]] {
        throw iris::DataError(
            "add_global_macro got null macroNode"
        );
    }

    auto& funcDef = function_storage[static_cast<std::string>(name)];

    if (funcDef.isBuiltin) [[unlikely]] {
        throw IrisError(
            "data",
            std::format(
                "Failed to register macro globally: {} is a name reserved for builtins",
                name
            ),
            ErrorType::General
        );
    }

    auto res = funcDef.signatures.insert({
        VARIADIC,
        FunctionData {macroNode}
    });
    if (!res.second) [[unlikely]] {
        throw IrisError(
            "data",
            std::format(
                "Failed to register macro globally: a function with the name {} is already defined",
                name
            ),
            ErrorType::General
        );
    }
}

FunctionStorage::FunctionData FunctionStorage::find_function(std::string_view name, int num_args) const {
    auto it = function_storage.find(static_cast<std::string>(name));
    if (it != function_storage.end()) [[likely]] {
        auto& commandDef = it->second.signatures;

        auto it = commandDef.find(num_args);
        if (it != commandDef.end()) {
            return it->second;
        }

        it = commandDef.find(VARIADIC);
        if (it != commandDef.end()) {
            return it->second;
        }
    }

    return FunctionData {Operation::None};
}

}
