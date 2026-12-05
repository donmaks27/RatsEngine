#pragma once

#include <engine/core.h>

namespace engine::utils
{
    template<typename T>
    struct enable_super_t
    {
    protected:
        using this_t = T;
    };
}

#define RATS_ENGINE_SUPER_T(ThisClass)  \
    public:                             \
        using super_t = this_t;         \
    protected:                          \
        using this_t = ThisClass;
