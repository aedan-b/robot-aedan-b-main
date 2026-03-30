#include "robot.h"
#include "IRdecoder.h"
#include "TeleplotUtils.h"
#include "Rangefinder.h"
#include "HC-SR04.h"
#include "filter.h"

MovingAverageFilter average;

#define ECHO_PIN 11
#define TRIG_PIN 4

HC_SR04 sr04(ECHO_PIN, TRIG_PIN);
void HC_ISR(void) {sr04.ISR_echo();}

void Robot::InitializeRobot(void)
{
    InitializeDecoder();

    sr04.init(HC_ISR);
    /**
     * Initialize the chassis, which includes motors, timer loops, etc.
     */
    chassis.InititalizeChassis();
}

/**
 * The main loop for your robot. Process both synchronous events (motor control),
 * and asynchronous events (IR presses, distance readings, etc.).
*/
void Robot::RobotLoop(void) 
{
    /**
     * Handle any IR remote keypresses.
     */
    int16_t keyCode = decoder.getKeyCode();
    if(keyCode != -1) HandleKeyCode(keyCode);

    /// if(button.AgetSingDebouncePress()) HandleKeyCode(5);
    /**
     * SpinOnce() performs some low-level chassis computations. It returns true
     * when the motor loop timer is executed, which allows you to synchronize tasks 
     * with the motor updates.
     */
    if(chassis.SpinOnce())
    {
        /**
         * Put any motor-synchronous actions here.
         */
        if(robotState == ROBOT_LINING)
        {
            /**
             * TODO: Line control in Lab 3
             */
        }

        /**
         * TODO: For a later lab on odometry, update pose and check for events.
         */
    }
    
    /**
     * TODO: In Lab 3, check the line sensor for an intersection
     */

    /**
     * TODO: In Lab 4, we'll set up the IMU and related functionality
     */

    // checks if there is a new reading, passing the distance as a parameter
    Serial.println(sr04Distance);
    if(sr04.getDistance(sr04Distance)){
        if (STANDOFF_MODE) 
        {
            robotState = ROBOT_APPROACHING;
            HandleDistanceReading(sr04Distance);
        }
    }
}

void Robot::EnterIdleState(void)
{
    chassis.FullStop();
    robotState = ROBOT_IDLE;
}

/**
 * Enter line following.
 */
void Robot::EnterLineFollowingState(float lineSpeed) 
{
    /**
     * TODO: In Lab 3, set baseSpeed and state
     */
}

void Robot::HandleIntersection(void)
{
    // Useful for debugging:
    Serial.println("X");

    /**
     * TODO: In Lab 3, build in navigation logic.
     */
}

void Robot::HandleObjectInRangeEvent(void)
{
    switch(robotState){
        case ROBOT_APPROACHING:
            TCCR4A = 0b01; // on
            chassis.SetTwist(5, 0);
            break;
        case ROBOT_DEPARTING:
            TCCR4A = 0x40; // off
            chassis.SetTwist(-10, 0);
            break;
        default:
            break;
    }
}

void Robot::HandleDistanceReading(float distance)
{
    average.CalcFiltered(sr04Distance);
    if(sr04Distance < 30.0)
    {
        robotState = ROBOT_DEPARTING;
        HandleObjectInRangeEvent();
    } else {
        robotState = ROBOT_APPROACHING;
        HandleObjectInRangeEvent();
    }

    #ifdef __DIST_DEBUG__
        Serial.println(sr04Distance);
    #endif
}

