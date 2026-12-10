#ifndef MYIMPORTANTENUMFLAGS_H
#define MYIMPORTANTENUMFLAGS_H

#include <QMetaType>

#include "draupnir/utils/flags/flags.h"

class MyImportantEnumFlag
{
public:
    enum Value : int {
        One   = 0b00000001,
        Two   = 0b00000010,
        Three = 0b00000100,
        Four  = 0b00001000,
        Five  = 0b00010000
    };

///@name Valid tokens for enum keys
///@{
    static constexpr std::string_view oneToken()   { return std::string_view{"One"}; }
    static constexpr std::string_view twoToken()   { return std::string_view{"Two"}; }
    static constexpr std::string_view threeToken() { return std::string_view{"Three"}; }
    static constexpr std::string_view fourToken()  { return std::string_view{"Four"}; }
    static constexpr std::string_view fiveToken()  { return std::string_view{"Five"}; }
///@}
};

Q_DECLARE_METATYPE(MyImportantEnumFlag::Value);

class MyImportantEnumFlags : public draupnir::utils::flags<MyImportantEnumFlag::Value>
{
    using Base = draupnir::utils::flags<MyImportantEnumFlag::Value>;
public:
///@name Predefined masks
///@{
    static constexpr Base::primitive_integer none{0};

    static constexpr Base::primitive_integer oneThree{
        MyImportantEnumFlag::Value::One |
        MyImportantEnumFlag::Value::Three
    };

    static constexpr Base::primitive_integer all{
        MyImportantEnumFlag::Value::One   |
        MyImportantEnumFlag::Value::Two   |
        MyImportantEnumFlag::Value::Three |
        MyImportantEnumFlag::Value::Four  |
        MyImportantEnumFlag::Value::Five
    };
///@}

///@name Valid tokens for predefined masks
///@{
    static std::string_view oneThreeMaskToken() { return std::string_view{"one_three"}; };
    static std::string_view allMaskToken()      { return std::string_view{"all"}; };
///@}
};

Q_DECLARE_METATYPE(MyImportantEnumFlags);

#endif // MYIMPORTANTENUMFLAGS_H
