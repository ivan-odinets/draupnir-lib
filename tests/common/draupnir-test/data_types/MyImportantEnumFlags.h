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
    static QLatin1String oneToken()   { return QLatin1String{"One"}; }
    static QLatin1String twoToken()   { return QLatin1String{"Two"}; }
    static QLatin1String threeToken() { return QLatin1String{"Three"}; }
    static QLatin1String fourToken()  { return QLatin1String{"Four"}; }
    static QLatin1String fiveToken()  { return QLatin1String{"Five"}; }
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
    static QLatin1String oneThreeMaskToken() { return QLatin1String{"one_three"}; };
    static QLatin1String allMaskToken()      { return QLatin1String{"all"}; };
///@}
};

Q_DECLARE_METATYPE(MyImportantEnumFlags);

#endif // MYIMPORTANTENUMFLAGS_H
