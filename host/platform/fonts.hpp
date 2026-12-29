// The console's fonts, which the game draws its letters from when it starts.
#pragma once

namespace gt::host {

// Before the game starts: no font is open. They are read from GT_FONT_DIR, or from where tools/setup.sh leaves the ones of PPSSPP.
void start_fonts();

}  // namespace gt::host
