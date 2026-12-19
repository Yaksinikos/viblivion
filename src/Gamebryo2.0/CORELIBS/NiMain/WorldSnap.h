#pragma once
#ifdef VIBLIVION
// Render thread (FpsUnlock RenderThread): each geometry's world transform and bound are copied when the accumulator
// registers it, before the next frame's update can move it; the draw reads the copy. Off, or for geometry not
// registered this frame, the live values are read.
#include "NiTransform.h"
#include "NiBound.h"
#include <stdint.h>
#include <stdio.h>

namespace WorldSnap
{
    enum { kSize = 16384, kMask = kSize - 1, kMaxFill = 12288 };
    struct Entry
    {
        const void* pKey;
        UInt32 uiGen;
        NiTransform kWorld;
        NiBound kBound;
    };
    extern bool bOn;
    extern bool bFrozen;
    // At the release: the frame stamp the cull's skinning matrices carry, and the camera origin they used.
    extern UInt32 uiSceneFrame;
    extern NiPoint3 kSceneOrigin;
    extern UInt32 uiGen;
    extern UInt32 uiFill;
    extern bool bWarnedFull;
    extern Entry akTable[kSize];

    inline UInt32 Slot(const void* apKey)
    {
        uint64_t uiKey = (uint64_t)(uintptr_t)apKey;
        return (UInt32)((uiKey >> 4) * 0x9E3779B97F4A7C15ull >> 50) & kMask;
    }

    // a new frame: every entry made before is stale
    inline void Clear()
    {
        if (++uiGen == 0)
        {
            for (Entry& rEntry : akTable)
                rEntry.uiGen = 0;
            uiGen = 1;
        }
        uiFill = 0;
        bFrozen = false;
    }

    // Returns the transform the draw will read for apKey: the copy, or the live one when the table is full.
    inline const NiTransform& Put(const void* apKey, const NiTransform& akWorld, const NiBound& akBound)
    {
        for (UInt32 i = Slot(apKey);; i = (i + 1) & kMask)
        {
            Entry& rEntry = akTable[i];
            if (rEntry.uiGen != uiGen)
            {
                // Full: a new geometry is drawn from its live values; ones already in still update below. A first
                // registration after main went on is copied too: the draw would read the same live values anyway.
                if (uiFill >= kMaxFill)
                {
                    if (!bWarnedFull)
                    {
                        bWarnedFull = true;
                        fprintf(stderr, "WorldSnap: %u geometries in a frame, the rest are drawn from live transforms\n",
                            (unsigned)kMaxFill);
                    }
                    return akWorld;
                }
                rEntry.pKey = apKey;
                rEntry.uiGen = uiGen;
                rEntry.kWorld = akWorld;
                rEntry.kBound = akBound;
                ++uiFill;
                return rEntry.kWorld;
            }
            if (rEntry.pKey == apKey)
            {
                // the render thread may move a geometry between passes (the sky follows each camera), so a later
                // copy stands, until main goes on: copies after that may be the next frame's
                if (!bFrozen)
                {
                    rEntry.kWorld = akWorld;
                    rEntry.kBound = akBound;
                }
                return rEntry.kWorld;
            }
        }
    }

    // For a draw that moves a geometry in place first (sun glare test, occlusion boxes): the live transform is drawn.
    struct Live
    {
        bool bWas;
        Live() : bWas(bOn) { bOn = false; }
        ~Live() { bOn = bWas; }
    };

    inline const Entry* Find(const void* apKey)
    {
        if (!bOn)
            return 0;
        for (UInt32 i = Slot(apKey);; i = (i + 1) & kMask)
        {
            const Entry& rEntry = akTable[i];
            if (rEntry.uiGen != uiGen)
                return 0;
            if (rEntry.pKey == apKey)
                return &rEntry;
        }
    }
}

class NiGeometry;
void SnapGeometry(NiGeometry* apGeometry);

template <class G> inline const NiTransform& SnapWorld(const G* apGeometry)
{
    const WorldSnap::Entry* pEntry = WorldSnap::Find(apGeometry);
    return pEntry ? pEntry->kWorld : apGeometry->GetWorldTransform();
}
template <class G> inline const NiBound& SnapWorldBound(const G* apGeometry)
{
    const WorldSnap::Entry* pEntry = WorldSnap::Find(apGeometry);
    return pEntry ? pEntry->kBound : apGeometry->GetWorldBound();
}
#endif
