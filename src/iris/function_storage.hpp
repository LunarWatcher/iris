#pragma once

#include "iris/data/DataObject.hpp"
#include <functional>
#include <unordered_map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace iris {

using Arguments = std::vector<const DataObject*>;
using CallbackFunction = std::function<DataObject(Arguments& args, void*)>;
using VoidCallbackFunction = std::function<void(Arguments& args, void*)>;
class MacroStatementNode;


/*!
 * \brief Class for builtin functions and user-defined callbacks.
 */
class FunctionStorage {
public:
    enum class Operation {
        Not,
        And,
        Or,
        In,
        Equal,
        NotEqual,
        Greater,
        GreaterEqual,
        Less,
        LessEqual,
        Add,
        Subtract,
        Multiplication,
        Division,
        Power,
        Modulo,
        AtId,
        At,
        Capitalize,
        Default,
        DivisibleBy,
        Even,
        Exists,
        ExistsInObject,
        First,
        Float,
        Int,
        IsArray,
        IsBoolean,
        IsFloat,
        IsInteger,
        IsNumber,
        IsObject,
        IsString,
        Last,
        Length,
        Lower,
        Max,
        Min,
        Odd,
        Range,
        Replace,
        Round,
        Sort,
        Upper,
        Super,
        Join,
        Append,
        Reversed,
        Callback,
        Macro,
        None,
    };

    struct FunctionData {
        const Operation operation;
        const CallbackFunction callback;
        const std::shared_ptr<MacroStatementNode> macroCallback;

        explicit FunctionData(const Operation& op, const CallbackFunction& cb = CallbackFunction{})
            : operation(op), callback(cb), macroCallback(nullptr) {}

        explicit FunctionData(const std::shared_ptr<MacroStatementNode>& macroCallback)
            : operation(Operation::Macro), callback(nullptr), macroCallback(macroCallback) {}
    };

    using FuncMap = std::unordered_map<int, FunctionData>;
    struct FunctionDef {
        FuncMap signatures;
        const bool isBuiltin;

        FunctionDef()
            : isBuiltin(false) {}
        FunctionDef(
            std::unordered_map<int, FunctionData>&& signatures
        ) : signatures(std::move(signatures)), isBuiltin(true) {}
    };

private:
    const int VARIADIC {-1};

    std::unordered_map<std::string, FunctionDef> function_storage = {
        {"at", FuncMap {
                { 2, FunctionData {Operation::At} }
            }
        },
        {"capitalize", FuncMap {
                { 1, FunctionData {Operation::Capitalize} }
            }
        },
        {"default", FuncMap {
                { 2, FunctionData {Operation::Default} }
            }
        },
        {"divisibleBy", FuncMap {
                { 2, FunctionData {Operation::DivisibleBy} }
            }
        },
        {"even", FuncMap {
                { 1, FunctionData {Operation::Even} }
            }
        },
        {"exists", FuncMap {
                { 1, FunctionData {Operation::Exists} }
            }
        },
        {"existsIn", FuncMap {
                { 2, FunctionData {Operation::ExistsInObject} }
            }
        },
        {"first", FuncMap {
                { 1, FunctionData {Operation::First} }
            }
        },
        {"float", FuncMap {
                { 1, FunctionData {Operation::Float} }
            }
        },
        {"int", FuncMap {
                { 1, FunctionData {Operation::Int} }
            }
        },
        {"isArray", FuncMap {
                { 1, FunctionData {Operation::IsArray} }
            }
        },
        {"isBoolean", FuncMap {
                { 1, FunctionData {Operation::IsBoolean} }
            }
        },
        {"isFloat", FuncMap {
                { 1, FunctionData {Operation::IsFloat} }
            }
        },
        {"isInteger", FuncMap {
                { 1, FunctionData {Operation::IsInteger} }
            }
        },
        {"isNumber", FuncMap {
                { 1, FunctionData {Operation::IsNumber} }
            }
        },
        {"isObject", FuncMap {
                { 1, FunctionData {Operation::IsObject} }
            }
        },
        {"isString", FuncMap {
                { 1, FunctionData {Operation::IsString} }
            }
        },
        {"last", FuncMap {
                { 1, FunctionData {Operation::Last} }
            }
        },
        {"length", FuncMap {
                { 1, FunctionData {Operation::Length} }
            }
        },
        {"lower", FuncMap {
                { 1, FunctionData {Operation::Lower} }
            }
        },
        {"max", FuncMap {
                { 1, FunctionData {Operation::Max} }
            }
        },
        {"min", FuncMap {
                { 1, FunctionData {Operation::Min} }
            }
        },
        {"odd", FuncMap {
                { 1, FunctionData {Operation::Odd} }
            }
        },
        {"range", FuncMap {
                { 1, FunctionData {Operation::Range} }
            }
        },
        {"replace", FuncMap {
                { 3, FunctionData {Operation::Replace} }
            }
        },
        {"round", FuncMap {
                { 2, FunctionData {Operation::Round} }
            }
        },
        {"sort", FuncMap {
                { 1, FunctionData {Operation::Sort} }
            }
        },
        {"upper", FuncMap {
                { 1, FunctionData {Operation::Upper} }
            }
        },
        {"super", FuncMap {
                { 0, FunctionData {Operation::Super} },
                { 1, FunctionData {Operation::Super} },
            }
        },
        {"join", FuncMap {
                { 2, FunctionData {Operation::Join} }
            }
        },
        {"append", FuncMap {
                { 2, FunctionData {Operation::Append} }
            }
        },
        {"reversed", FuncMap {
                { 1, FunctionData {Operation::Reversed} }
            }
        },
    };

public:

    void add_callback(std::string_view name, int num_args, const CallbackFunction& callback);

    void add_global_macro(std::string_view name, const std::shared_ptr<MacroStatementNode>& macroNode);

    FunctionData find_function(std::string_view name, int num_args) const;

    const decltype(function_storage)& getRawData() const {
        return function_storage;
    }
};

} // namespace iris

