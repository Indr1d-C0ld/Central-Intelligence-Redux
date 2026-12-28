#pragma once
#ifdef CINTEL_AUDIO
#include "sound.hpp"
#else
inline bool soundEnabled() {
    return false;
}
inline void soundPlay(int) {}
inline void soundInit() {}
inline void soundClose() {}
inline void soundToggle() {}
#endif
