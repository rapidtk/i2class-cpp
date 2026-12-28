#ifndef RPGSURFACEPROBE_H
#define RPGSURFACEPROBE_H

// S0 prototype of the iz::lang::rpg runtime surface (docs/runtime-strategy.md section 3).
// Generated code includes ONLY this header and names ONLY iz::lang::rpg::*.
//
// S0 finding (2026-12-28, ILE C++ 5770WDS V7R4M0, LANGLVL(*EXTENDED0X)): alias declarations
// ("using X = T;", with or without template parameters) are NOT supported -- CZP0064 on the "=".
// The surface therefore uses C++98 using-declarations, which name a class template directly,
// and typedef for plain types. izlib later swaps the right-hand sides, e.g.
//     using iz::core::datatype::text::Fixed;

#include "i2class.h"

namespace iz {
namespace lang {
namespace rpg {

using ::Fixed;
using ::Zoned;
using ::Packed;
using ::Indicator;

// On IBM i i2class.h maps these to RfileOspec/RrecordOspec (native printer file);
// elsewhere to the local-text-file stand-in RfileLPT/RrecordLPT.
typedef RFILE_PRINT PrinterFile;
typedef RRECORD_PRINT PrinterRecord;

} // namespace rpg
} // namespace lang
} // namespace iz

#endif
