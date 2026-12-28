#ifndef RPGSURFACEPROBE_H
#define RPGSURFACEPROBE_H

// S0 prototype of the iz::lang::rpg runtime surface (docs/runtime-strategy.md section 3).
// Generated code includes ONLY this header and names ONLY iz::lang::rpg::*.
// This probe uses C++11 alias templates; if ILE C++ rejects them, the fallback in the
// README (derived classes / macros) is evaluated next.

#include "i2class.h"

namespace iz {
namespace lang {
namespace rpg {

template <int N> using Fixed = ::Fixed<N>;
template <int D, int S> using Zoned = ::Zoned<D, S>;
template <int D, int S> using Packed = ::Packed<D, S>;
using Indicator = ::Indicator;

// On IBM i i2class.h maps these to RfileOspec/RrecordOspec (native printer file);
// elsewhere to the local-text-file stand-in RfileLPT/RrecordLPT.
using PrinterFile = RFILE_PRINT;
using PrinterRecord = RRECORD_PRINT;

} // namespace rpg
} // namespace lang
} // namespace iz

#endif
