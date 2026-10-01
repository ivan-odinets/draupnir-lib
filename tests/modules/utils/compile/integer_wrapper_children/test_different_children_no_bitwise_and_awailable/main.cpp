#include "draupnir/utils/type_wrappers/integer_wrapper.h"

DEFINE_WRAPPED_INTEGER(FirstChild,int)
DEFINE_WRAPPED_INTEGER(SecondChild,int)

int main(int, char**)
{
    FirstChild one{42};
    SecondChild two{12};
    auto _ = two & one;

    return 0;
}
