#include "shuffle.h"
#include <algorithm>
#include <random>

extern "C"
{
    void unifun_unichar_shuffle(gunichar* unichar, gsize len) {
        std::random_device rd;
        std::mt19937 rng(rd());
        std::shuffle(unichar, unichar + len, rng);
    }
}