#ifndef _GSESSION_H
#define _GSESSION_H

#include "atom/atom_basic.h"

namespace tex {
    class _GSession
    {
    public:

        static SpaceAtom _w, _s;

        // no extension part for that kind (TOP, MID, REP or BOT)
        static const int NONE;
        // font type
        static const int NUMBERS, CAPITAL, SMALL, UNICODE1;
        // font information
        static const int WIDTH, HEIGHT, DEPTH, IT;
        // extensions
        static const int TOP, MID, REP, BOT;

        _GSession();
    };
}

#endif // _GSESSION_H
