/* @(#)math.h	1.2 */
extern double fabs(), floor(), ceil(), fmod(), ldexp();
extern double sqrt(), hypot(), atof();
extern double sin(), cos(), tan(), asin(), acos(), atan(), atan2();
extern double exp(), log(), log10(), pow();
extern double sinh(), cosh(), tanh();
extern double gamma();
extern double j0(), j1(), jn(), y0(), y1(), yn();

#ifndef EM_DSIZE
#define EM_DSIZE	4
#endif

#if EM_DSIZE == 4
/* IEEE single precision */
#define HUGE	3.4028236e38
#define LOGHUGE 39
#else
#if EM_DSIZE == 8
/* IEEE double precision */
#define HUGE	1.7976931348623159e308
#define LOGHUGE 309
#else
#if EM_DSIZE == 16
/* IEEE quad precision */
#define HUGE	1.189731495357231765085759326628007e4932
#define LOGHUGE 4933
#else
bad floating point size
#endif
#endif
#endif
