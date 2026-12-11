// `gt_native --texture-extract <volume files> <pack>`: every texture of the game's data files, named the way PPSSPP
// 1.20.4 names a texture it dumps (host/texture_name.hpp), so the pack replaces them in PPSSPP and in Turismo PC
// without playing the game through. <volume files> is GT.VOL extracted by tools/gtvol.py; the textures are the TXS3
// sets in those files (host/txs3.hpp).
//
// A texture's name hashes the bytes the GE reads from its address: level 0's power-of-two area, its palette load and
// palette mode. Those bytes are the file's own as long as that area ends inside the file; a texture whose area runs
// past the end of its file (a picture smaller than its power-of-two size, at the end of the file) hashes whatever
// memory follows it in the game, so it cannot be named here and is left to the in-game dump (GT_TEXTURE_DUMP). So are
// textures the game builds while it runs (car paint palettes, pictures it draws itself).
//
// PNGs go to <pack>/<volume path>/<name>.png, each listed in textures.ini under [hashes] (`<name> = <path>`, PPSSPP's
// TextureReplacer::LoadIniValues), so files stay grouped by where they come from. Names already in the pack (a PNG in
// its root or a [hashes] entry) are left alone; a second run adds only what is missing.
#pragma once

namespace gt::texture_extract {

// Returns the process exit status: 0, or 2 when the arguments or the folders are wrong.
int run(int argc, char **argv);

}  // namespace gt::texture_extract
