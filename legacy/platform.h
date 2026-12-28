#ifndef I2CLASS_PLATFORM_H
#define I2CLASS_PLATFORM_H

////////////////////////////////////////////////////////////////////////////////
// Platform Detection
#define PLATFORM_UNKNOWN 0      // Unknown/Unsupported platform
#define PLATFORM_IBM_I 1        // IBM i (OS/400 and above)
#define PLATFORM_WINDOWS 2      // Windows (32-bit or 64-bit)

// Auto-detect or allow override:
#if defined(PLATFORM)
	// User explicitly set PLATFORM via compiler flag or previous inclusion
#elif defined(__OS400__)
	#define PLATFORM PLATFORM_IBM_I
#elif defined(_WIN32) || defined(_WIN64)
	#define PLATFORM PLATFORM_WINDOWS
#else
	#define PLATFORM PLATFORM_UNKNOWN
#endif


////////////////////////////////////////////////////////////////////////////////
// Platform-Specific Includes

// IBM i native packed decimal and data area APIs
#if PLATFORM == PLATFORM_IBM_I
	#include <MIH/CPYNV.h>
	#include <bcd.h>
#endif

#endif // I2CLASS_PLATFORM_H
