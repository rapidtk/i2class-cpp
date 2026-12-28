#ifndef DECIMAL_CONFIG_H
#define DECIMAL_CONFIG_H

#include "platform.h"
////////////////////////////////////////////////////////////////////////////////
// Decimal Implementation Strategy
// Choose which Packed<>/numeric backend to use.
#define DEIMAL_FALLBACK_ZONED 0 // Portable but NOT byte-compatible with IBM i
#define DECIMAL_IBM_I_NATIVE 1       // IBM i native packed decimal (only on __OS400__)
#define DECIMAL_CPPDECIMAL 1        // External library; IBM i bit-compatible if configured

////////////////////////////////////////////////////////////////////////////////
// Auto-detect or allow override:

#if defined(DECIMAL_IMPL)
	// User explicitly set DECIMAL_IMPL via compiler flag or previous inclusion
#elif (PLATFORM == PLATFORM_IBM_I)
	// IBM i: use native packed decimal
	#define DECIMAL_IMPL DECIMAL_IBM_I_NATIVE
#elif defined(ENABLE_CPPDECIMAL)
	// External: use CppDecimal if available and enabled
	#define DECIMAL_IMPL DECIMAL_CPPDECIMAL
#else
	// Default: fallback to portable Zoned<>
	#define DECIMAL_IMPL DECIMAL_FALLBACK_ZONED
#endif

////////////////////////////////////////////////////////////////////////////////
// Bit-level Packed Decimal Contract (IBM i Compatibility)
// - Storage: BCD (binary-coded decimal), rightmost 4 bits of last byte = sign.
// - Sign nibble: 0xC (positive), 0xD (negative), 0xF (unsigned).
// - Size: ceil(digits / 2) bytes (2 BCD digits per byte), e.g. Packed<7,2> = 4 bytes.
// - Fallback Zoned<>: ONLY semantically compatible (stores as ASCII/EBCDIC zoned digits).
//   NOT byte-compatible; byte-level interchange with IBM i requires IBM i native or
//   a certified compatible library (e.g., CppDecimal with IBM i mode enabled).
// - Future byte-compatible fallback: implement BCD encoding/decoding in software.

#endif // DECIMAL_CONFIG_H
