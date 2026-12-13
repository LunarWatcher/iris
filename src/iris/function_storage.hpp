#pragma once

#include "iris/data/DataObject.hpp"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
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

private:
    const int VARIADIC {-1};

    std::map<std::pair<std::string, int>, FunctionData> function_storage = {
        {std::make_pair("at", 2), FunctionData {Operation::At}},
        {std::make_pair("capitalize", 1), FunctionData {Operation::Capitalize}},
        {std::make_pair("default", 2), FunctionData {Operation::Default}},
        {std::make_pair("divisibleBy", 2), FunctionData {Operation::DivisibleBy}},
        {std::make_pair("even", 1), FunctionData {Operation::Even}},
        {std::make_pair("exists", 1), FunctionData {Operation::Exists}},
        {std::make_pair("existsIn", 2), FunctionData {Operation::ExistsInObject}},
        {std::make_pair("first", 1), FunctionData {Operation::First}},
        {std::make_pair("float", 1), FunctionData {Operation::Float}},
        {std::make_pair("int", 1), FunctionData {Operation::Int}},
        {std::make_pair("isArray", 1), FunctionData {Operation::IsArray}},
        {std::make_pair("isBoolean", 1), FunctionData {Operation::IsBoolean}},
        {std::make_pair("isFloat", 1), FunctionData {Operation::IsFloat}},
        {std::make_pair("isInteger", 1), FunctionData {Operation::IsInteger}},
        {std::make_pair("isNumber", 1), FunctionData {Operation::IsNumber}},
        {std::make_pair("isObject", 1), FunctionData {Operation::IsObject}},
        {std::make_pair("isString", 1), FunctionData {Operation::IsString}},
        {std::make_pair("last", 1), FunctionData {Operation::Last}},
        {std::make_pair("length", 1), FunctionData {Operation::Length}},
        {std::make_pair("lower", 1), FunctionData {Operation::Lower}},
        {std::make_pair("max", 1), FunctionData {Operation::Max}},
        {std::make_pair("min", 1), FunctionData {Operation::Min}},
        {std::make_pair("odd", 1), FunctionData {Operation::Odd}},
        {std::make_pair("range", 1), FunctionData {Operation::Range}},
        {std::make_pair("replace", 3), FunctionData {Operation::Replace}},
        {std::make_pair("round", 2), FunctionData {Operation::Round}},
        {std::make_pair("sort", 1), FunctionData {Operation::Sort}},
        {std::make_pair("upper", 1), FunctionData {Operation::Upper}},
        {std::make_pair("super", 0), FunctionData {Operation::Super}},
        {std::make_pair("super", 1), FunctionData {Operation::Super}},
        {std::make_pair("join", 2), FunctionData {Operation::Join}},
        {std::make_pair("append", 2), FunctionData {Operation::Append}},
        {std::make_pair("reversed", 1), FunctionData {Operation::Reversed}},
    };

public:
    void add_builtin(std::string_view name, int num_args, Operation op);

    void add_callback(std::string_view name, int num_args, const CallbackFunction& callback);

    void add_global_macro(std::string_view name, const std::shared_ptr<MacroStatementNode>& macroNode);

    FunctionData find_function(std::string_view name, int num_args) const;

    const decltype(function_storage)& getRawData() const {
        return function_storage;
    }
};

} // namespace iris

