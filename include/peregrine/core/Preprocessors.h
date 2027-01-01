#pragma once
/**
 * @file Preprocessors.h
 * @author Alan Abraham P Kochumon
 * @date Created on: July 11, 2026
 *
 * @brief Preprocessor Macro definitions.
 *
 * @copyright Copyright(c) 2026 Alan Abraham P Kochumon
 */


#include <cstdint>
#include <iostream>


namespace pgn::internal
{
    /**
     * @brief An internal function used for triggering compile time error with assertions.
     *        Since all the functions are marked as noexcept, throwing inside `std::is_constant_evaluated`
     *        will not work. So by calling a non constexpr function inside a constexpr function, it will trigger
     *        a no-compile error.
     */
    inline void compileTimeErrorTrap() {}

    /**
     * @brief Log the assertion message and status to console.
     *
     * @param pCondition The condition that triggered the assertion.
     * @param pMessage   An optional message, stating the reason behind assertion failure.
     * @param pFilename  The name of the file that triggered the assertion.
     * @param line       The line number of hte code that triggered the assertion.
     */
    inline void logAssertion(const char* pCondition, const char* pMessage, const char* pFilename, const int line)
    {
        std::cerr << "[PMM ASSERTION FAILED]\n"
                  << "Condition: " << pCondition << '\n'
                  << "Message:   " << (pMessage ? pMessage : "None") << '\n'
                  << "Location:  " << pFilename << ":" << line << '\n';
    }


} // namespace pgn::internal


/**
 * @addtogroup Peregrine_Core_Preprocessors
 * @{
 */

/**
 * @brief Triggers a compiler-specific breakpoint.
 */
#ifdef _MSC_VER
    #define PGN_DEBUG_BREAK() __debugbreak()
#elif defined(__clang__) || defined(__GNUC__)
    #define PGN_DEBUG_BREAK() __builtin_trap()
#else
    #include <signal.h>
    #define PGN_DEBUG_BREAK() raise(SIGTRAP)
#endif



/**
 * @def PGN_ASSERT_MSG(condition, message)
 * @brief Asserts a condition is `true`, breaking into the debugger with a custom message if `false`.
 *
 * @note This macro is strictly active only in **Debug** builds. In **Release** builds
 *       (when `NDEBUG` is defined), it expands into a zero-cost void cast.
 * @note To ensure that the macro support compile-time evaluation an exception is thrown,
 *       instead of logging during compile time.
 *
 * @param condition The boolean expression to evaluate.
 * @param message   A string literal or streamable object providing context on the failure.
 */
#ifndef NDEBUG
    #define PGN_ASSERT_MSG(condition, message)                                                                         \
        do                                                                                                             \
        {                                                                                                              \
            if (std::is_constant_evaluated())                                                                          \
            {                                                                                                          \
                if (!(condition))                                                                                      \
                    pgn::internal::compileTimeErrorTrap();                                                             \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                if (!(condition))                                                                                      \
                {                                                                                                      \
                    pgn::internal::logAssertion(#condition, message, __FILE__, __LINE__);                              \
                    PGN_DEBUG_BREAK();                                                                                 \
                }                                                                                                      \
            }                                                                                                          \
        } while (false)
#else
    #define PGN_ASSERT_MSG(condition, message) ((void) 0)
#endif

/**
 * @def PGN_ASSERT(condition)
 * @brief Asserts a condition is `true`, breaking into the debugger if `false`.
 *
 * @note This macro is strictly active only in **Debug** builds. In **Release** builds
 *       (when `NDEBUG` is defined), it expands into a zero-cost void cast.
 * @note To ensure that the macro support compile-time evaluation an exception is thrown,
 *       instead of logging during compile time.
 *
 * @param condition The boolean expression to evaluate.
 */
#ifndef NDEBUG
    #define PGN_ASSERT(condition)                                                                                      \
        do                                                                                                             \
        {                                                                                                              \
            if (std::is_constant_evaluated())                                                                          \
            {                                                                                                          \
                if (!(condition))                                                                                      \
                    pgn::internal::compileTimeErrorTrap();                                                             \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                if (!(condition))                                                                                      \
                {                                                                                                      \
                    pgn::internal::logAssertion(#condition, "", __FILE__, __LINE__);                                   \
                    PGN_DEBUG_BREAK();                                                                                 \
                }                                                                                                      \
            }                                                                                                          \
        } while (false)
#else
    #define PGN_ASSERT(condition) ((void) 0)
#endif


/**
 * @brief Compiler specific inlining syntax.
 */
#if defined(_MSC_VER) && !defined(__clang__)
    #define PGN_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
    #define PGN_INLINE inline __attribute__((always_inline))
#else
    #define PGN_INLINE inline
#endif

#if defined(_MSC_VER)
    #define PGN_NO_UNIQUE_ADDR [[msvc::no_unique_address]]
#else
    #define PGN_NO_UNIQUE_ADDR [[no_unique_address]]
#endif


/**
 * @brief Looping unrolling.
 */
#if defined(__clang__)
    #define PEREGRINE_LOOP_UNROLL()    _Pragma("unroll")
    #define PEREGRINE_LOOP_UNROLL_N(n) _Pragma("unroll(" #n ")")
#elif defined(__GNUC__)
    #define PEREGRINE_LOOP_UNROLL()
    #define PEREGRINE_LOOP_UNROLL_N(n) _Pragma(GCC unroll n)
#elif defined(_MSC_VER)
    #define PEREGRINE_LOOP_UNROLL()
    #define PEREGRINE_LOOP_UNROLL_N(n)
#else
    #define PEREGRINE_LOOP_UNROLL()
    #define PEREGRINE_LOOP_UNROLL_N(n)
#endif

/** @} Peregrine_Core_Preprocessors */
