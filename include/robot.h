#pragma once

// I was here

#include "chassis.h"
#include "grid_defs.h"
#include "HC-SR04.h"

#include <filter.h>


class Robot
{
protected:

    /**
     * robotState is used to track the current (low-level) task of the robot.
     * 
     * Note that GridNavigationState holds the information on location and so forth.
     */
    enum ROBOT_STATE 
    {
        ROBOT_IDLE,
        ROBOT_DRIVING,
        ROBOT_LINING,
        ROBOT_TURNING,
        ROBOT_APPROACHING,
        ROBOT_DEPARTING,
    };
    ROBOT_STATE robotState = ROBOT_IDLE;

    /**
     * These will be used for going cross-country in later labs, as well as 
     * when we use the IMU in Lab 4.
     */
    Pose currPose;
    Pose destPose;

    /**
     * For managing the motion of the robot on the grid. Useful in Labs 3 & 4.
     */
    GridNavigationState currGridState;
    GridNavigationState destGridState;

    /* Declare the chassis, which manages wheel motion. */
    Chassis chassis;

    /* Lab 2: We'll add various rangefinders. */
    #define ECHO 11
    #define TRIG 4
    float sr04Distance;
    MovingAverageFilter average;
    bool STANDOFF_MODE = false;    

    /* Lab 3: baseSpeed can be used to store a target speed while line following. */
    // float baseSpeed = 0;
    // const float KP_LINE = 0.002;
    // LineSensor lineSensor;
    // IntersectionDetector intersectionDetector;

    /* Lab 4: IMU */
    // LSM6 imu;
    // ComplementaryFilter complementaryFilter;

public:
    Robot(void) {}
    void InitializeRobot(void);
    void InitializeDecoder(void);
    void RobotLoop(void);

protected:
    /* For managing IR remote key presses*/
    void HandleKeyCode(int16_t keyCode);

    /* Idle state */    
    void EnterIdleState(void);

    /* Line following state. */
    void EnterLineFollowingState(float);

    /* Centering state. */
    void EnterCenteringState(void);

    /* Turning state. */
    void EnterTurningState(int8_t);

    /* Generic driving (dead reckoning) state. */
    void EnterDrivingState(void);

    /**
     * Intersection routines
     */
    void HandleIntersection(void);
    bool CheckTurnComplete(void);
    void HandleTurnComplete(void);

    /**
     * For driving to a point or grid location
     */
    void SetDestination(int, int, float);
    void HandleDestinationReached(void);

    /* For a simplistic object detection exercise. */
    void HandleObjectInRangeEvent(void);


    /* Handle the new distance reading*/
    void HandleDistanceReading(float distance);

    /**
     * Managing the ramp.
     */
    void HandlePitchUp(void);
    void HandlePitchFlat(void);
};
