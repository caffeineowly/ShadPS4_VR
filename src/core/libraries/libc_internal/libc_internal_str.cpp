// SPDX-FileCopyrightText: Copyright 2024 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include <array>

#include "common/assert.h"
#include "common/logging/log.h"
#include "core/libraries/error_codes.h"
#include "core/libraries/libs.h"
#include "libc_internal_str.h"

namespace Libraries::LibcInternal {

s32 PS4_SYSV_ABI internal_strcpy_s(char* dest, size_t dest_size, const char* src) {
#ifdef _WIN64
    return strcpy_s(dest, dest_size, src);
#else
    std::strcpy(dest, src);
    return 0; // ALL OK
#endif
}

s32 PS4_SYSV_ABI internal_strcat_s(char* dest, size_t dest_size, const char* src) {
#ifdef _WIN64
    return strcat_s(dest, dest_size, src);
#else
    std::strcat(dest, src);
    return 0; // ALL OK
#endif
}

s32 PS4_SYSV_ABI internal_strcmp(const char* str1, const char* str2) {
    return std::strcmp(str1, str2);
}

s32 PS4_SYSV_ABI internal_strncmp(const char* str1, const char* str2, size_t num) {
    return std::strncmp(str1, str2, num);
}

size_t PS4_SYSV_ABI internal_strlen(const char* str) {
    return std::strlen(str);
}

char* PS4_SYSV_ABI internal_strncpy(char* dest, const char* src, std::size_t count) {
    return std::strncpy(dest, src, count);
}

s32 PS4_SYSV_ABI internal_strncpy_s(char* dest, size_t destsz, const char* src, size_t count) {
#ifdef _WIN64
    return strncpy_s(dest, destsz, src, count);
#else
    std::strcpy(dest, src);
    return 0;
#endif
}

char* PS4_SYSV_ABI internal_strcat(char* dest, const char* src) {
    return std::strcat(dest, src);
}

const char* PS4_SYSV_ABI internal_strchr(const char* str, int c) {
    return std::strchr(str, c);
}

namespace {

// The C locale's character tables, as the console's libc (Dinkumware's) has them: indexed by
// a character, -1 (EOF) and the negative values of a signed char included.
constexpr s32 TableBelow = 128;
constexpr s32 TableSize = TableBelow + 256;

enum CtypeBits : s16 {
    Hex = 0x01,         // _XD: '0'-'9', 'A'-'F', 'a'-'f'
    Upper = 0x02,       // _UP
    Space = 0x04,       // _SP: ' '
    Punctuation = 0x08, // _PU
    Lower = 0x10,       // _LO
    Digit = 0x20,       // _DI
    Control = 0x40,     // _CN: '\t' '\n' '\v' '\f' '\r'
    Bell = 0x80,        // _BB: the other control characters
    ExtraBlank = 0x400, // _XB: '\t' (isblank)
};

struct CtypeTables {
    std::array<s16, TableSize> ctype{};
    std::array<s16, TableSize> lower{};
    std::array<s16, TableSize> upper{};
};

constexpr CtypeTables MakeCtypeTables() {
    CtypeTables tables;
    for (s32 c = -TableBelow; c < 256; ++c) {
        const s32 i = c + TableBelow;
        s16 bits = 0;
        if (c >= 0 && c < 0x20) {
            bits = (c >= '\t' && c <= '\r') ? Control : Bell;
            if (c == '\t') {
                bits |= ExtraBlank;
            }
        } else if (c == ' ') {
            bits = Space;
        } else if (c >= '0' && c <= '9') {
            bits = Digit | Hex;
        } else if (c >= 'A' && c <= 'Z') {
            bits = Upper | (c <= 'F' ? Hex : 0);
        } else if (c >= 'a' && c <= 'z') {
            bits = Lower | (c <= 'f' ? Hex : 0);
        } else if (c > ' ' && c < 0x7f) {
            bits = Punctuation;
        } else if (c == 0x7f) {
            bits = Bell;
        }
        tables.ctype[i] = bits;
        tables.lower[i] = static_cast<s16>(c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c);
        tables.upper[i] = static_cast<s16>(c >= 'a' && c <= 'z' ? c - ('a' - 'A') : c);
    }
    return tables;
}

constexpr CtypeTables Ctype = MakeCtypeTables();

} // namespace

const s16* PS4_SYSV_ABI internal__Getpctype() {
    return &Ctype.ctype[TableBelow];
}

const s16* PS4_SYSV_ABI internal__Getptolower() {
    return &Ctype.lower[TableBelow];
}

const s16* PS4_SYSV_ABI internal__Getptoupper() {
    return &Ctype.upper[TableBelow];
}

void RegisterlibSceLibcInternalStr(Core::Loader::SymbolsResolver* sym) {
    LIB_FUNCTION("sUP1hBaouOw", "libSceLibcInternal", 1, "libSceLibcInternal",
                 internal__Getpctype);
    LIB_FUNCTION("1uJgoVq3bQU", "libSceLibcInternal", 1, "libSceLibcInternal",
                 internal__Getptolower);
    LIB_FUNCTION("rcQCUr0EaRU", "libSceLibcInternal", 1, "libSceLibcInternal",
                 internal__Getptoupper);
    LIB_FUNCTION("5Xa2ACNECdo", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strcpy_s);
    LIB_FUNCTION("K+gcnFFJKVc", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strcat_s);
    LIB_FUNCTION("Ovb2dSJOAuE", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strcmp);
    LIB_FUNCTION("aesyjrHVWy4", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strncmp);
    LIB_FUNCTION("j4ViWNHEgww", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strlen);
    LIB_FUNCTION("6sJWiWSRuqk", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strncpy);
    LIB_FUNCTION("YNzNkJzYqEg", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strncpy_s);
    LIB_FUNCTION("Ls4tzzhimqQ", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strcat);
    LIB_FUNCTION("ob5xAW4ln-0", "libSceLibcInternal", 1, "libSceLibcInternal", internal_strchr);
}

} // namespace Libraries::LibcInternal
