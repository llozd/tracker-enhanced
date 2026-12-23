#include "LegacyEngines.h"
#ifdef FEATURE_SYNTH

#include "FileSystemAdapter.h"
#include "PolyUtil/ScopeExit.h"
#include "SdPaths.h"
#include "util_string.h"

#include <string>
#include <vector>

namespace legacyengines
{
namespace
{

constexpr uint8_t kTypeIdKey = 0x08; // field 1 (instrumentTypeId), varint
constexpr const char* kLegacyLibrary = "/Patches";

// The folders that move: the stock engines keep their ids, ours get new ones.
constexpr std::array kMovedFolders = { "ACD",  "FAT",  "VAP",  "WTFM", "PERC",
                                       "DIRT", "CHIP", "MONO", "GRIT", "POLY" };

} // namespace

int newTypeId(int oldTypeId)
{
    // The new ids are the plugins' --type-id-play-tracker (synth-plugin-sdk/Makefile).
    switch (oldTypeId)
    {
        case 9:  // PRISM
        case 12: // HARM
        case 13: // PHASE
            return kDropped;
        case 10: return 32; // MONO
        case 11: return 33; // GRIT
        case 14: return 34; // POLY
        default: return oldTypeId;
    }
}

PatchResult rewritePatchFile(FileSystem* fs, const char* path)
{
    auto [ok, file] = fs->openFile(path, FileSystem::kWriteOpen);
    if (!ok)
    {
        return PatchResult::kError;
    }
    ScopeExit closeFile([fs, file] { fs->closeFile(file); });

    uint8_t head[2];
    if (fs->readFile(head, sizeof(head), file) != sizeof(head) || head[0] != kTypeIdKey ||
        (head[1] & 0x80) != 0)
    {
        return PatchResult::kError;
    }

    const int typeId = newTypeId(head[1]);
    if (typeId == kDropped)
    {
        return PatchResult::kDropped;
    }
    if (typeId == head[1])
    {
        return PatchResult::kKept;
    }

    const uint8_t newId = static_cast<uint8_t>(typeId);
    if (!fs->seekFile(1, file) || fs->writeFile(&newId, 1, file) != 1)
    {
        return PatchResult::kError;
    }
    return PatchResult::kRewritten;
}

void migratePatchLibrary(FileSystem* fs)
{
    if (fs == nullptr || !fs->exists(kLegacyLibrary))
    {
        return;
    }

    const std::string library = SdPaths::synthPatchesDir(fs);
    for (const char* folder : kMovedFolders)
    {
        const std::string from = std::string(kLegacyLibrary) + "/" + folder;
        if (!fs->exists(from.c_str()))
        {
            continue;
        }

        // The adapter lists into a shared buffer: copy the names before moving anything.
        std::vector<std::string> names;
        FileSystemAdapter legacy(std::string(kLegacyLibrary) + "/", fs);
        for (auto name : legacy.listFiles(
               folder,
               [](const std::string& n) { return hasFileExtension(n.c_str(), "patch"); },
               std::nullopt))
        {
            names.emplace_back(name);
        }

        const std::string to = library + "/" + folder;
        SdPaths::ensureDir(fs, to);
        for (const auto& name : names)
        {
            const std::string dest = to + "/" + name;
            if (!fs->exists(dest.c_str()) && fs->rename((from + "/" + name).c_str(), dest.c_str()))
            {
                rewritePatchFile(fs, dest.c_str());
            }
        }

        fs->remove(from.c_str()); // only an empty folder is removed
    }
    fs->remove(kLegacyLibrary);
}

} // namespace legacyengines

#endif
