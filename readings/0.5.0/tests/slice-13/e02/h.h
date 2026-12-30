#pragma once
/* note */ #define HAS_WIDGET_COUNT 1
#ifdef HAS_WIDGET_COUNT
inline int a() { return 1; }
#else
inline int a() { return 0; }
#endif
