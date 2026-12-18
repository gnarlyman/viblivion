#ifndef GAMEBRYO_NITIME_H
#define GAMEBRYO_NITIME_H

#include <float.h>
#include <math.h>

#ifdef VIBLIVION

// 64-bit IEEE-754 double timestamp without implicit float conversion so monotonic scene-graph,
// animation, particle, and shader clocks never silently truncate back to float32 (~7.5 ns
// resolution at 10,000 hours; < 0.5 us after a century).
struct NiTime
{
    double d;

    constexpr NiTime() : d(0.0) {}
    constexpr NiTime(double v) : d(v) {}
    constexpr NiTime(float v) : d((double)v) {}
    constexpr NiTime(int v) : d((double)v) {}
    constexpr NiTime(unsigned int v) : d((double)v) {}

    constexpr NiTime operator+() const { return *this; }
    constexpr NiTime operator-() const { return NiTime(-d); }

    NiTime& operator+=(NiTime rhs) { d += rhs.d; return *this; }
    NiTime& operator+=(double dt) { d += dt; return *this; }
    NiTime& operator+=(float dt) { d += (double)dt; return *this; }
    NiTime& operator+=(int dt) { d += (double)dt; return *this; }

    NiTime& operator-=(NiTime rhs) { d -= rhs.d; return *this; }
    NiTime& operator-=(double dt) { d -= dt; return *this; }
    NiTime& operator-=(float dt) { d -= (double)dt; return *this; }
    NiTime& operator-=(int dt) { d -= (double)dt; return *this; }
};

static_assert(sizeof(NiTime) == sizeof(double), "NiTime must be 8 bytes");

constexpr NiTime operator+(NiTime a, NiTime b) { return NiTime(a.d + b.d); }
constexpr NiTime operator+(NiTime a, double b) { return NiTime(a.d + b); }
constexpr NiTime operator+(double a, NiTime b) { return NiTime(a + b.d); }
constexpr NiTime operator+(NiTime a, float b) { return NiTime(a.d + (double)b); }
constexpr NiTime operator+(float a, NiTime b) { return NiTime((double)a + b.d); }
constexpr NiTime operator+(NiTime a, int b) { return NiTime(a.d + (double)b); }
constexpr NiTime operator+(int a, NiTime b) { return NiTime((double)a + b.d); }

constexpr NiTime NiTimeSub(NiTime a, NiTime b) { return NiTime(a.d - b.d); }
constexpr double NiTimeDiff(NiTime a, NiTime b) { return a.d - b.d; }

constexpr double operator-(NiTime a, NiTime b) { return a.d - b.d; }
constexpr NiTime operator-(NiTime a, double b) { return NiTime(a.d - b); }
constexpr NiTime operator-(double a, NiTime b) { return NiTime(a - b.d); }
constexpr NiTime operator-(NiTime a, float b) { return NiTime(a.d - (double)b); }
constexpr NiTime operator-(float a, NiTime b) { return NiTime((double)a - b.d); }
constexpr NiTime operator-(NiTime a, int b) { return NiTime(a.d - (double)b); }
constexpr NiTime operator-(int a, NiTime b) { return NiTime((double)a - b.d); }

constexpr NiTime NiTimeMul(NiTime t, double scale) { return NiTime(t.d * scale); }
constexpr NiTime NiTimeDiv(NiTime t, double div) { return div != 0.0 ? NiTime(t.d / div) : NiTime(0.0); }

constexpr NiTime operator*(NiTime t, double s) { return NiTime(t.d * s); }
constexpr NiTime operator*(double s, NiTime t) { return NiTime(s * t.d); }
constexpr NiTime operator*(NiTime t, float s) { return NiTime(t.d * (double)s); }
constexpr NiTime operator*(float s, NiTime t) { return NiTime((double)s * t.d); }
constexpr NiTime operator/(NiTime t, double v) { return NiTimeDiv(t, v); }
constexpr NiTime operator/(NiTime t, float v) { return NiTimeDiv(t, (double)v); }

constexpr bool operator==(NiTime a, NiTime b) { return a.d == b.d; }
constexpr bool operator!=(NiTime a, NiTime b) { return a.d != b.d; }
constexpr bool operator<(NiTime a, NiTime b) { return a.d < b.d; }
constexpr bool operator>(NiTime a, NiTime b) { return a.d > b.d; }
constexpr bool operator<=(NiTime a, NiTime b) { return a.d <= b.d; }
constexpr bool operator>=(NiTime a, NiTime b) { return a.d >= b.d; }

#define NITIME_SCALAR_CMP(T) \
    constexpr bool operator==(NiTime a, T b) { return a.d == (double)b; } \
    constexpr bool operator!=(NiTime a, T b) { return a.d != (double)b; } \
    constexpr bool operator<(NiTime a, T b) { return a.d < (double)b; } \
    constexpr bool operator>(NiTime a, T b) { return a.d > (double)b; } \
    constexpr bool operator<=(NiTime a, T b) { return a.d <= (double)b; } \
    constexpr bool operator>=(NiTime a, T b) { return a.d >= (double)b; } \
    constexpr bool operator==(T a, NiTime b) { return (double)a == b.d; } \
    constexpr bool operator!=(T a, NiTime b) { return (double)a != b.d; } \
    constexpr bool operator<(T a, NiTime b) { return (double)a < b.d; } \
    constexpr bool operator>(T a, NiTime b) { return (double)a > b.d; } \
    constexpr bool operator<=(T a, NiTime b) { return (double)a <= b.d; } \
    constexpr bool operator>=(T a, NiTime b) { return (double)a >= b.d; }

NITIME_SCALAR_CMP(double)
NITIME_SCALAR_CMP(float)
NITIME_SCALAR_CMP(int)

#undef NITIME_SCALAR_CMP

constexpr float NiTimeToFloat(NiTime t) { return (float)t.d; }
constexpr double NiTimeToDouble(NiTime t) { return t.d; }
inline double NiTimeAbs(NiTime t) { return fabs(t.d); }
constexpr bool NiTimeIsFinite(NiTime t) { return (t.d - t.d) == 0.0; }

inline double NiTimeScaledWrapPos(NiTime t, double scale, double period)
{
    if (!(period > 0.0) || !NiTimeIsFinite(t) || !((scale - scale) == 0.0) || !((period - period) == 0.0))
        return 0.0;
    double r = fmod(t.d * scale, period);
    if (r < 0.0)
        r += period;
    if (r >= period)
        r = 0.0;
    return r;
}

inline double NiTimeWrapPos(NiTime t, double period)
{
    return NiTimeScaledWrapPos(t, 1.0, period);
}

#else // !VIBLIVION

typedef float NiTime;

inline NiTime NiTimeSub(NiTime a, NiTime b) { return a - b; }
inline double NiTimeDiff(NiTime a, NiTime b) { return (double)a - (double)b; }
inline NiTime NiTimeMul(NiTime t, double scale) { return (float)((double)t * scale); }
inline NiTime NiTimeDiv(NiTime t, double div) { return div != 0.0 ? (float)((double)t / div) : 0.0f; }
inline float NiTimeToFloat(NiTime t) { return t; }
inline double NiTimeToDouble(NiTime t) { return (double)t; }
inline double NiTimeAbs(NiTime t) { return fabs((double)t); }
inline bool NiTimeIsFinite(NiTime t) { return _finite(t) != 0; }

inline double NiTimeScaledWrapPos(NiTime t, double scale, double period)
{
    if (!(period > 0.0) || !_finite(t) || !_finite(scale) || !_finite(period))
        return 0.0;
    double r = fmod((double)t * scale, period);
    if (r < 0.0)
        r += period;
    if (r >= period)
        r = 0.0;
    return r;
}

inline double NiTimeWrapPos(NiTime t, double period)
{
    return NiTimeScaledWrapPos(t, 1.0, period);
}

#endif // VIBLIVION

#endif // GAMEBRYO_NITIME_H
