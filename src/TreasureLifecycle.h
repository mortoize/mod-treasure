// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <algorithm>
#include <cstdint>

namespace TreasureLifecycle
{
inline bool IsEntry(uint32_t entry)
{
    return (entry >= 990200 && entry <= 990202) || (entry >= 990210 && entry <= 990212);
}

// One claim begins one cooldown, including a partially looted chest. Reopening
// the existing loot window must neither extend the deadline nor start a roll.
class Cycle
{
public:
    bool Claim(uint64_t now, uint32_t delay)
    {
        if (Deadline)
            return false;
        Deadline = now + std::max(delay, 1u);
        return true;
    }

    uint32_t Remaining(uint64_t now) const
    {
        return Deadline > now ? uint32_t(Deadline - now) : 1u;
    }

    void Reset() { Deadline = 0; Finalized = false; }
    uint64_t Deadline = 0;
    bool Finalized = false;
};
}
