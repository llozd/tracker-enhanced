#pragma once
#include "config.h"
#ifdef FEATURE_SYNTH

// Synth engines saved before the .psyn plugins (project file version 21 and older, rc 2), and what
// they are now (openspec upstream-synth-audio-cpu). MONO, GRIT and POLY had ids that upstream now
// gives to its own engines, and PRISM, HARM and PHASE are gone.

#include "Platform.h"
#include <array>

namespace legacyengines
{

// The new id of an engine saved with an old one, or kDropped for an engine that is gone.
constexpr int kDropped = -1;
int newTypeId(int oldTypeId);

// A version 21 project's synthType was an index into this list (Synth::kSynthTypes in rc 2).
constexpr std::array<int, 11> kRc2SynthTypes = { 1, 2, 4, 5, 6, 7, 8, 10, 11, 13, 14 };

enum class PatchResult
{
    kKept,
    kRewritten,
    kDropped,
    kError,
};

// Gives a .patch file saved before the plugins its engine's new id. The id is the first field,
// one byte long before and after, so the file is changed in place.
PatchResult rewritePatchFile(FileSystem* fs, const char* path);

// Moves the patch library from /Patches to the plugins' patch folder, with new ids. Patches of
// engines that are gone, and any whose name is already taken, stay where they are.
void migratePatchLibrary(FileSystem* fs);

} // namespace legacyengines

#endif
