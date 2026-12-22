#ifndef _REL_NOMATH_H
#define _REL_NOMATH_H
/* Include this FIRST in a REL source file whose .rodata does not start with math.h's
   sqrtf static doubles (.5 and 3.0). It keeps math.h out and declares what the game
   headers need. Its sqrtf uses plain .5/3.0 literals (they pool with the file's other
   constants), and fabs is the same inline as math.h's. See docs/minigame_playbook.md. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);
double acos(double x);
double fmod(double x, double y);

static inline double fabs(double x)
{
    return __fabs(x);
}

static inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#endif
