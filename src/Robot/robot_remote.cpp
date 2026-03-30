#include <ir_codes.h>
#include <IRdecoder.h>

#include "robot.h"

/**
 * We could put all of this in Robot, but it would just clutter things up.
 * 
 * While globals are generally not great, in this case, the decoder and keyString
 * are limited to this module, and it helps to keep the Robot class cleaner.
 */
String keyString;

/**
 * IRDecoder decoder is declared extern in IRdecoder.h (for ISR purposes), 
 * so we _must_ name it decoder here.
 */
#define IR_PIN 17
IRDecoder decoder(IR_PIN);

void Robot::InitializeDecoder(void)
{
    decoder.init();
    keyString.reserve(20);
}

void Robot::HandleKeyCode(int16_t keyCode)
{ 
    Serial.print("key: ");
    Serial.println(keyCode);

    switch(keyCode)
    {
        case ENTER_SAVE: // ENTER/SAVE is like a kill switch
            EnterIdleState(); 
            keyString = "";
            break;

        case PLAY_PAUSE:
            /**
             * In a later lab, we'll use this to set a destination.
             */
            // SetDestination(0, keyString.toInt(), 10);
            // keyString = "";
            
            break;
        case UP_ARROW:
            chassis.SetTwist(10, 0); // 10 cm/sec
            break;
        case LEFT_ARROW:
            chassis.SetTwist(0, 0.785); // 45 deg/sec
            break;
        case DOWN_ARROW:
            chassis.SetTwist(-10, 0); // -10 cm/sec
            break;
        case RIGHT_ARROW:
            chassis.SetTwist(0, -0.785); // -45 deg/sec
            break;
        case REWIND:
            EnterLineFollowingState(keyString.toInt());
            keyString = "";
            break;
        case NUM_1:
        case NUM_2:
        case NUM_3:
            keyString += (char)(keyCode + 33);
            break;
        case NUM_4:
            STANDOFF_MODE = !STANDOFF_MODE;
            break;
        case NUM_5:
        case NUM_6:
            keyString += (char)(keyCode + 32);
            break;
        case NUM_7:
        case NUM_8:
        case NUM_9:
            keyString += (char)(keyCode + 31);
            break;
        case NUM_0_10:
            keyString += '0';
            break;
  //ENTER_SAVE
    }
}