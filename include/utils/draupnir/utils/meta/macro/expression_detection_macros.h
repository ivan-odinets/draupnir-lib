#ifndef DRAUPNIR_UTILS_META_MACRO_EXPRESSION_DETECTION_MACROS_H
#define DRAUPNIR_UTILS_META_MACRO_EXPRESSION_DETECTION_MACROS_H

#include <concepts>

/*! @file expression_detection_macros.h
 *  @ingroup Utils
 *  @brief Provides ad-hoc compile-time detection macros for methods, operators, and nested types.
 *
 *  @details The macros declared in this header evaluate to compile-time boolean values. Detection is implemented using C++20
 *           requires-expressions inside immediate templated lambdas.
 *
 *           This allows expression validity to be queried locally without declaring dedicated traits or concepts. Invalid
 *           detected expressions evaluate to `false` instead of producing a compilation error.
 *
 *           Macros accepting a return type require an exact match using `std::same_as`. Corresponding `*_ANY_RETURN` variants
 *           only test whether the expression is well-formed.
 *
 *           Method arguments and operator operands are tested as lvalue expressions of the supplied types.
 *
 * @note All detection is performed during constant evaluation.
 * @note These macros perform expression detection rather than C++ reflection.
 * @note Types containing preprocessor-visible commas should normally be passed through type aliases when used as fixed macro
 *       arguments. */


// =============================================================================
// Static methods
// =============================================================================

/*! @def DRAUPNIR_STATIC_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)
 *  @brief Checks whether a static method call is valid and has an exact return type.
 *  @param Class Type containing the static method.
 *  @param MethodName Name of the static method.
 *  @param ReturnType Required exact return type.
 *  @param ... Types of arguments passed to the method.
 *  @return `true` if `Class::MethodName(args...)` is valid and its result type is exactly `ReturnType`; otherwise `false`.
 * @note A non-static member method does not satisfy this macro because it cannot be invoked using the class-qualified call
 *       expression. */

#define DRAUPNIR_STATIC_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)    \
    ([]<class T, class... Args>() consteval {                                  \
        return requires(Args... args) {                                        \
            { T::MethodName(args...) } -> std::same_as<ReturnType>;            \
        };                                                                     \
    }.template operator()<Class __VA_OPT__(,) __VA_ARGS__>())


/*! @def DRAUPNIR_STATIC_METHOD_CALLABLE_ANY_RETURN(Class, MethodName, ...)
 *  @brief Checks whether a static method call is valid regardless of its return type.
 *  @param Class Type containing the static method.
 *  @param MethodName Name of the static method.
 *  @param ... Types of arguments passed to the method.
 *  @return `true` if `Class::MethodName(args...)` is a valid expression; otherwise `false`.
 * @note No requirement is imposed on the return type.
 * @note A non-static member method does not satisfy this macro. */

#define DRAUPNIR_STATIC_METHOD_CALLABLE_ANY_RETURN(Class, MethodName, ...)     \
    ([]<class T, class... Args>() consteval {                                  \
        return requires(Args... args) {                                        \
            T::MethodName(args...);                                            \
        };                                                                     \
    }.template operator()<Class __VA_OPT__(,) __VA_ARGS__>())


// =============================================================================
// Instance methods
// =============================================================================

/*! @def DRAUPNIR_INSTANCE_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)
 *  @brief Checks whether a non-static member method call is valid and has an exact return type.
 *  @param Class Type containing the member method.
 *  @param MethodName Name of the member method.
 *  @param ReturnType Required exact return type.
 *  @param ... Types of arguments passed to the method.
 *  @return `true` if `object.MethodName(args...)` is valid, its result type is exactly `ReturnType`, and the same call
 *           cannot be made statically as `Class::MethodName(args...)`; otherwise `false`.
 *
 *  @details Static member functions can legally be invoked through an object in C++. Therefore checking only
 *           `object.MethodName(args...)` would not distinguish static and non-static methods. This macro additionally
 *           requires the corresponding class-qualified static call to be invalid.
 *
 *           The object is tested as an lvalue of type `Class`.
 *
 * @note A static-only method does not satisfy this macro.
 * @note For an overload set containing both viable static and non-static overloads for the same supplied argument types,
 *       this detector is intentionally conservative and evaluates to `false`. */

#define DRAUPNIR_INSTANCE_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)  \
    ([]<class T, class... Args>() consteval {                                  \
        constexpr bool instance_call = requires(T& object, Args... args) {     \
            { object.MethodName(args...) } -> std::same_as<ReturnType>;        \
        };                                                                     \
        constexpr bool static_call = requires(Args... args) {                  \
            { T::MethodName(args...) } -> std::same_as<ReturnType>;            \
        };                                                                     \
        return instance_call && !static_call;                                  \
    }.template operator()<Class __VA_OPT__(,) __VA_ARGS__>())


/*! @def DRAUPNIR_INSTANCE_METHOD_CALLABLE_ANY_RETURN(Class, MethodName, ...)
 *  @brief Checks whether a non-static member method call is valid regardless of its return type.
 *  @param Class Type containing the member method.
 *  @param MethodName Name of the member method.
 *  @param ... Types of arguments passed to the method.
 *  @return `true` if `object.MethodName(args...)` is valid and the same call cannot be made statically as
 *          `Class::MethodName(args...)`; otherwise `false`.
 *
 *  @details The additional static-call check prevents static methods, which C++ permits to be called through objects, from
 *           being reported as instance methods.
 *
 * @note No requirement is imposed on the return type.
 * @note For an overload set containing both viable static and non-static
 *       overloads for the same supplied argument types, this detector is
 *       intentionally conservative and evaluates to `false`. */

#define DRAUPNIR_INSTANCE_METHOD_CALLABLE_ANY_RETURN(Class, MethodName, ...)   \
    ([]<class T, class... Args>() consteval {                                  \
        constexpr bool instance_call = requires(T& object, Args... args) {     \
            object.MethodName(args...);                                        \
        };                                                                     \
        constexpr bool static_call = requires(Args... args) {                  \
            T::MethodName(args...);                                            \
        };                                                                     \
        return instance_call && !static_call;                                  \
    }.template operator()<Class __VA_OPT__(,) __VA_ARGS__>())


// =============================================================================
// Any methods
// =============================================================================

/*! @def DRAUPNIR_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)
 *  @brief Checks whether a static or non-static method call is valid and has an exact return type.
 *  @param Class Type containing the method.
 *  @param MethodName Name of the method.
 *  @param ReturnType Required exact return type.
 *  @param ... Types of arguments passed to the method.
 *  @return `true` if `object.MethodName(args...)` is a valid expression whose result type is exactly `ReturnType`; otherwise
 *          `false`.
 *
 *  @details C++ permits static methods to be called through an object. Consequently this macro deliberately accepts both static
 *           and non-static methods.
 *
 *           Use @ref DRAUPNIR_STATIC_METHOD_CALLABLE or @ref DRAUPNIR_INSTANCE_METHOD_CALLABLE when the method category matters. */

#define DRAUPNIR_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)           \
    ([]<class T, class... Args>() consteval {                                  \
        return requires(T& object, Args... args) {                             \
            { object.MethodName(args...) } -> std::same_as<ReturnType>;        \
        };                                                                     \
    }.template operator()<Class __VA_OPT__(,) __VA_ARGS__>())


/*! @def DRAUPNIR_METHOD_CALLABLE_ANY_RETURN(Class, MethodName, ...)
 *  @brief Checks whether a static or non-static method call is valid regardless of its return type.
 *  @param Class Type containing the method.
 *  @param MethodName Name of the method.
 *  @param ... Types of arguments passed to the method.
 *  @return `true` if `object.MethodName(args...)` is a valid expression; otherwise `false`.
 * @note Both static and non-static methods are accepted.
 * @note No requirement is imposed on the return type. */

#define DRAUPNIR_METHOD_CALLABLE_ANY_RETURN(Class, MethodName, ...)            \
    ([]<class T, class... Args>() consteval {                                  \
        return requires(T& object, Args... args) {                             \
            object.MethodName(args...);                                        \
        };                                                                     \
    }.template operator()<Class __VA_OPT__(,) __VA_ARGS__>())


// =============================================================================
// Binary operators
// =============================================================================

/*! @def DRAUPNIR_BINARY_OPERATOR_APPLICABLE(Lhs, Operator, Rhs, ReturnType)
 *  @brief Checks whether a binary operator expression is valid and has an exact result type.
 *  @param Lhs Type of the left-hand operand.
 *  @param Operator Binary operator token to test.
 *  @param Rhs Type of the right-hand operand.
 *  @param ReturnType Required exact result type.
 *  @return `true` if `lhs Operator rhs` is valid and its result type is exactly `ReturnType`; otherwise `false`.
 * @note Operand expressions are lvalues of the supplied types. */

#define DRAUPNIR_BINARY_OPERATOR_APPLICABLE(Lhs, Operator, Rhs, ReturnType)    \
    ([]<class L, class R>() consteval {                                        \
        return requires(L lhs, R rhs) {                                        \
            { lhs Operator rhs } -> std::same_as<ReturnType>;                  \
        };                                                                     \
    }.template operator()<Lhs, Rhs>())


/*! @def DRAUPNIR_BINARY_OPERATOR_APPLICABLE_ANY_RETURN(Lhs, Operator, Rhs)
 *  @brief Checks whether a binary operator expression is valid regardless of its result type.
 *  @param Lhs Type of the left-hand operand.
 *  @param Operator Binary operator token to test.
 *  @param Rhs Type of the right-hand operand.
 *  @return `true` if `lhs Operator rhs` is a valid expression; otherwise `false`.
 * @note No requirement is imposed on the result type.
 * @note Operand expressions are lvalues of the supplied types. */

#define DRAUPNIR_BINARY_OPERATOR_APPLICABLE_ANY_RETURN(Lhs, Operator, Rhs)     \
    ([]<class L, class R>() consteval {                                        \
        return requires(L lhs, R rhs) {                                        \
            lhs Operator rhs;                                                  \
        };                                                                     \
    }.template operator()<Lhs, Rhs>())


// =============================================================================
// Prefix unary operators
// =============================================================================

/*! @def DRAUPNIR_PREFIX_OPERATOR_APPLICABLE(Operator, Type, ReturnType)
 *  @brief Checks whether a prefix unary operator expression is valid and has an exact result type.
 *  @param Operator Prefix unary operator token to test.
 *  @param Type Operand type.
 *  @param ReturnType Required exact result type.
 *  @return `true` if `Operator value` is valid and its result type is exactly `ReturnType`; otherwise `false`.
 *  @details Suitable for prefix expressions such as `!value`, `~value`, `+value`, `-value`, `*value`, `&value`, `++value`,
 *           and `--value`.
 * @note The operand expression is an lvalue of the supplied type. */

#define DRAUPNIR_PREFIX_OPERATOR_APPLICABLE(Operator, Type, ReturnType)        \
    ([]<class T>() consteval {                                                 \
        return requires(T value) {                                             \
            { Operator value } -> std::same_as<ReturnType>;                    \
        };                                                                     \
    }.template operator()<Type>())


/*! @def DRAUPNIR_PREFIX_OPERATOR_APPLICABLE_ANY_RETURN(Operator, Type)
 *  @brief Checks whether a prefix unary operator expression is valid regardless of its result type.
 *  @param Operator Prefix unary operator token to test.
 *  @param Type Operand type.
 *  @return `true` if `Operator value` is a valid expression; otherwise `false`.
 * @note No requirement is imposed on the result type.
 * @note The operand expression is an lvalue of the supplied type. */

#define DRAUPNIR_PREFIX_OPERATOR_APPLICABLE_ANY_RETURN(Operator, Type)         \
    ([]<class T>() consteval {                                                 \
        return requires(T value) {                                             \
            Operator value;                                                    \
        };                                                                     \
    }.template operator()<Type>())

// =============================================================================
// Callability
// =============================================================================

/*! @def DRAUPNIR_CALLABLE(Class, ExpectedType, ...)
 *  @brief Checks whether a type is callable with the specified arguments and returns exactly the expected type.
 *  @param Class Callable type to inspect.
 *  @param ExpectedType Required exact return type.
 *  @param ... Types of arguments passed to the call operator.
 *  @return `true` if an expression calling `Class` with the specified argument types is valid and its result is exactly
 *          `ExpectedType`; otherwise `false`.
 *
 *  @details The call expression is checked inside a requires-expression, so a missing or incompatible call operator evaluates
 *           to `false` instead of producing a compilation error.
 *
 *           The cv/ref qualification of `Class` is preserved. For example, passing `const Callable&` checks whether the callable
 *           can be invoked through a const lvalue.
 *
 *           The argument pack may be empty, in which case a nullary call is checked.
 *
 * @note Return type equality is tested using `std::same_as`. */

#define DRAUPNIR_CALLABLE(Class, ExpectedType, ...)               \
    ([]<class T, class Expected, class... Args>() consteval {                  \
        return requires(T& t, Args... args) {                                  \
            { t(args...) } -> std::same_as<Expected>;                          \
        };                                                                     \
    }.template operator()<Class, ExpectedType __VA_OPT__(,) __VA_ARGS__>())

// =============================================================================
// Postfix unary operators
// =============================================================================

/*! @def DRAUPNIR_POSTFIX_OPERATOR_APPLICABLE(Type, Operator, ReturnType)
 *  @brief Checks whether a postfix unary operator expression is valid and has an exact result type.
 *  @param Type Operand type.
 *  @param Operator Postfix unary operator token to test.
 *  @param ReturnType Required exact result type.
 *  @return `true` if `value Operator` is valid and its result type is exactly `ReturnType`; otherwise `false`.
 *
 *  @details Primarily intended for postfix increment and decrement expressions such as `value++` and `value--`.
 *
 * @note The operand expression is an lvalue of the supplied type. */

#define DRAUPNIR_POSTFIX_OPERATOR_APPLICABLE(Type, Operator, ReturnType)       \
    ([]<class T>() consteval {                                                 \
        return requires(T value) {                                             \
            { value Operator } -> std::same_as<ReturnType>;                    \
        };                                                                     \
    }.template operator()<Type>())


/*! @def DRAUPNIR_POSTFIX_OPERATOR_APPLICABLE_ANY_RETURN(Type, Operator)
 *  @brief Checks whether a postfix unary operator expression is valid regardless of its result type.
 *  @param Type Operand type.
 *  @param Operator Postfix unary operator token to test.
 *  @return `true` if `value Operator` is a valid expression; otherwise `false`.
 * @note No requirement is imposed on the result type.
 * @note The operand expression is an lvalue of the supplied type. */

#define DRAUPNIR_POSTFIX_OPERATOR_APPLICABLE_ANY_RETURN(Type, Operator)        \
    ([]<class T>() consteval {                                                 \
        return requires(T value) {                                             \
            value Operator;                                                    \
        };                                                                     \
    }.template operator()<Type>())

// =============================================================================
// Nested types
// =============================================================================

/*! @def DRAUPNIR_NESTED_TYPE_PRESENT(Class, TypeName)
 *  @brief Checks whether a type contains a nested type with the specified name.
 *  @param Class Type to inspect.
 *  @param TypeName Name of the nested type.
 *  @return `true` if `Class::TypeName` names a valid type; otherwise `false`.
 *
 *  @details The detected entity may be introduced by a type alias, typedef, nested class, nested struct, nested union,
 *           or nested enumeration. */

#define DRAUPNIR_NESTED_TYPE_PRESENT(Class, TypeName)                          \
    ([]<class T>() consteval {                                                 \
        return requires {                                                      \
            typename T::TypeName;                                              \
        };                                                                     \
    }.template operator()<Class>())

/*! @def DRAUPNIR_NESTED_TYPE_SAME_AS(Class, TypeName, ExpectedType)
 *  @brief Checks whether a nested type exists and exactly matches another type.
 *  @param Class Type to inspect.
 *  @param TypeName Name of the nested type.
 *  @param ExpectedType Required exact nested type.
 *  @return `true` if `Class::TypeName` exists and is exactly `ExpectedType`; otherwise `false`.
 *
 *  @details The existence and type comparison are performed inside the same requires-expression, so a missing nested type
 *           evaluates to `false` instead of producing a compilation error.
 *
 * @note Type equality is tested using `std::same_as`. */

#define DRAUPNIR_NESTED_TYPE_SAME_AS(Class, TypeName, ExpectedType)            \
    ([]<class T, class Expected>() consteval {                                 \
        return requires {                                                      \
            typename T::TypeName;                                              \
            requires std::same_as<typename T::TypeName, Expected>;             \
        };                                                                     \
    }.template operator()<Class, ExpectedType>())

#endif // DRAUPNIR_UTILS_META_MACRO_EXPRESSION_DETECTION_MACROS_H
