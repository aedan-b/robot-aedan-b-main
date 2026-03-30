#pragma once

struct GridNavigationState
{
    /**
     * For managing the ramp.
     */
    enum Z_LOC {GROUND, 
            RAMP_UP,
            RAMP_DOWN,
            PLATFORM,
            CLIFF, //
        };

    Z_LOC zLoc = GROUND;

    short int iGrid = 0;
    short int jGrid = 0;

    enum DIRECTION {
        EAST,
        NORTH,
        WEST,
        SOUTH,
    };
    DIRECTION direction = NORTH;
};