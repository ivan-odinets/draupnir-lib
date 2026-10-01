#include "draupnir/utils/construction/create_tuple_new.h"

class NonDefaultCtr
{
public:
    NonDefaultCtr(int) {}

private:
    NonDefaultCtr() = delete;
};

int main(int, char**)
{
    draupnir::utils::create_tuple_new<std::tuple<int*,NonDefaultCtr*>>();

    return 0;
}
