#pragma once

#if defined(__GNUC__) || defined(__clang__)
    #define STK_FORCE_INLINE \
        inline __attribute__((always_inline))
#elif defined(_MSC_VER)
    #define STK_FORCE_INLINE __forceinline
#else
    #define STK_FORCE_INLINE inline
#endif

#if defined(__SIZEOF_INT128__)
    #define SKT_HAS_INT128 1
#else
    #define STK_HAS_INT128 0
#endif
