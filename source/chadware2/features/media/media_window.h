// Floating media window. Hooks and WndProc read this without pulling ImGui.
// The player draws whenever it is enabled, but the pointer reaches it only
// while Alt is held. CS2's buy menu is a free cursor over the same pixels;
// without this gate a click meant for a weapon lands on the player instead.
// Alt also drops relative mouse the same frame the key goes down, because
// CS2 pins the cursor to the center and a hover cannot start otherwise.
#include <Windows.h>
#include <atomic>

namespace MediaWindow {

inline std::atomic<bool> enabled{ false };
inline std::atomic<bool> capture{ false };
inline std::atomic<float> x{ 0.f };
inline std::atomic<float> y{ 0.f };
inline std::atomic<float> w{ 0.f };
inline std::atomic<float> h{ 0.f };

inline bool alt_held()
{
    return (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
}

inline void set_rect(float px, float py, float pw, float ph)
{
    x.store(px, std::memory_order_relaxed);
    y.store(py, std::memory_order_relaxed);
    w.store(pw, std::memory_order_relaxed);
    h.store(ph, std::memory_order_relaxed);
}

inline bool hit(float px, float py)
{
    const float X = x.load(std::memory_order_relaxed);
    const float Y = y.load(std::memory_order_relaxed);
    const float W = w.load(std::memory_order_relaxed);
    const float H = h.load(std::memory_order_relaxed);
    return W > 1.f && H > 1.f && px >= X && py >= Y && px < X + W && py < Y + H;
}

// Menu-closed cursor unlock. Alt alone. A latched hover used to keep the
// cursor free after the key came up, and the next buy click was swallowed.
inline bool wants_cursor()
{
    if (!enabled.load(std::memory_order_relaxed))
        return false;
    return alt_held();
}

} // namespace MediaWindow
