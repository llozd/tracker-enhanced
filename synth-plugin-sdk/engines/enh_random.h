#pragma once

// Tracker Enhanced patch randomising rules, shared by the MONO, GRIT and POLY plugins: a random
// patch is always playable. Attacks stay short, sustain stays audible, decays and releases stay
// short and the filter stays open. Tune, volume, glide and voices are never randomised.

#include "psyn/psyn_random.h"

#include <cmath>

namespace enh
{

enum class Rule
{
    kRandom,
    kShortAttack,
    kSustain,
    kShortTime,
    kOpenCutoff,
};

// Where in the knob's travel the value lands: 0 is the minimum, 1 the maximum.
inline float knob(psyn::Rng& rng, Rule rule)
{
    const float u = rng.nextFloat();
    switch (rule)
    {
        case Rule::kShortAttack: return u * 0.4f;
        case Rule::kSustain: return 0.4f + 0.6f * u;
        case Rule::kShortTime: return u * 0.7f;
        case Rule::kOpenCutoff: return 0.3f + 0.7f * u;
        default: return u;
    }
}

// A parameter whose knob moves linearly between lo and hi.
inline float linear(psyn::Rng& rng, float lo, float hi, Rule rule = Rule::kRandom)
{
    return lo + (hi - lo) * knob(rng, rule);
}

// A parameter with Param::Curve::kExponential (times, rates): the same knob curve as the host's
// PatchImpl::setParamValueEditMapped, base 10.
inline float exponential(psyn::Rng& rng, float lo, float hi, Rule rule = Rule::kRandom)
{
    constexpr float kBase = 10.0f;
    return lo + (hi - lo) * (std::pow(kBase, knob(rng, rule)) - 1.0f) / (kBase - 1.0f);
}

// An enum or whole-number parameter, lo to hi inclusive.
inline float choice(psyn::Rng& rng, int lo, int hi)
{
    return static_cast<float>(rng.rangeInt(lo, hi));
}

} // namespace enh
