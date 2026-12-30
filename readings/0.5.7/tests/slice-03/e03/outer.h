#pragma once
#include "cfg.h"
#include "flip.h"
#ifdef FLAG
static inline int flag_value() { return FLAG; }
#else
static inline int flag_value() { return 0; }
#endif
