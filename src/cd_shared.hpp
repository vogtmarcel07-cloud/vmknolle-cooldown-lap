// Cool-down state for other addons (Terminal Damage, nyannoying1337/f1-25-terminal-damage#19).
// Cool-down Lap holds back the game's setController(player, AI, NOT_IN_SESSION) at the chequered flag so the player
// keeps driving. Addons that take that handover as "the race is over" read it here instead, whatever the hook order.
// Named memory per game process; written by Cool-down only, read-only for everyone else. Version 1 layout below; later
// versions only append fields.
#pragma once

#include <atomic>
#include <cstdint>

#include <windows.h>

namespace cdshared {

struct State {
    uint32_t magic;                      // 'VMCD' = 0x44434D56
    uint32_t version;                    // 1
    std::atomic<uint32_t> finished_mask; // bit v: Cool-down held back (or will hold back) the NOT_IN_SESSION handover
                                         // of vehicle v: its race is over. Cleared at the next session start.
    std::atomic<uint32_t> parked_mask;   // bit v: AI car Cool-down sends to / holds in parc ferme (do not clean up)
    std::atomic<uint32_t> active;        // 1 while a cool-down runs
    std::atomic<uint32_t> updated_ms;    // GetTickCount() of the last write (about once per second while active)
};

constexpr uint32_t kMagic = 0x44434D56, kVersion = 1;

inline State *state()
{
    static State *s = [] {
        wchar_t name[64];
        wsprintfW(name, L"Local\\vmknolle_cooldown_state_%lu", GetCurrentProcessId());
        HANDLE h = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(State), name);
        State *p = h ? static_cast<State *>(MapViewOfFile(h, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(State))) : nullptr;
        if (p) {
            p->version = kVersion;
            p->magic = kMagic; // last: a reader that sees the magic sees the version too
        }
        return p;
    }();
    return s;
}

inline void touch(State *s) { s->updated_ms.store(GetTickCount(), std::memory_order_release); }

// Session start: nothing finished, nothing parked.
inline void reset()
{
    if (State *s = state()) {
        s->finished_mask = 0;
        s->parked_mask = 0;
        s->active = 0;
        touch(s);
    }
}

// The player's race is over (chequered flag) and the cool-down begins: set BEFORE the handover is held back.
inline void begin(int v)
{
    if (State *s = state()) {
        if (v >= 0 && v < 32)
            s->finished_mask.fetch_or(1u << v);
        s->active = 1;
        touch(s);
    }
}

// Heartbeat while the cool-down runs, with the AI cars it parks.
inline void beat(uint32_t parked)
{
    if (State *s = state()) {
        s->parked_mask = parked;
        touch(s);
    }
}

// A flashback went back before the finish (0.38.10): v has not finished, no cool-down runs.
inline void undo(int v)
{
    if (State *s = state()) {
        if (v >= 0 && v < 32)
            s->finished_mask.fetch_and(~(1u << v));
        s->active = 0;
        touch(s);
    }
}

// Cool-down over: finished_mask stays (the race is still over), parked cars stay parked.
inline void end()
{
    if (State *s = state()) {
        s->active = 0;
        touch(s);
    }
}

} // namespace cdshared
