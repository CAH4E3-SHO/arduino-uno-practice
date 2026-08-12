#include <Keypad.h>
#include <Stepper.h>

// --- Motor configuration ---
const int STEPS_PER_REV = 2048;
const int MOTOR_RPM = 10;
const int STEP_INCREMENT = 10; // steps per loop tick in continuous mode
const int STEP_NUDGE = 100;    // steps for single-press nudge (A/B)

// Pin order matches the 28BYJ-48 / ULN2003 wiring: IN1=13, IN2=11, IN3=12, IN4=10
Stepper stepper(STEPS_PER_REV, 13, 11, 12, 10);

// --- Keypad configuration ---
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// --- State ---
enum class MotorState : uint8_t
{
    IDLE = 0,
    CW,
    CCW
};
static MotorState motorState = MotorState::IDLE;

// De-energise all coils to prevent heat buildup when the motor is idle
static void deenergise()
{
    motorState = MotorState::IDLE;
    digitalWrite(10, LOW);
    digitalWrite(11, LOW);
    digitalWrite(12, LOW);
    digitalWrite(13, LOW);
}

// --- Arduino entry points ---
void setup()
{
    stepper.setSpeed(MOTOR_RPM);
}

void loop()
{
    const char key = keypad.getKey();
    if (key)
    {
        switch (key)
        {
        // Continuous rotation
        case '1':
            motorState = MotorState::CW;
            break;
        case '2':
            motorState = MotorState::CCW;
            break;
        case '0':
            deenergise();
            break;
        // Single-press nudge (blocks briefly while stepping)
        case 'A':
            deenergise();
            stepper.step(STEP_NUDGE);
            deenergise();
            break;
        case 'B':
            deenergise();
            stepper.step(-STEP_NUDGE);
            deenergise();
            break;
        // Full revolution
        case '#':
            deenergise();
            stepper.step(STEPS_PER_REV);
            deenergise();
            break;
        case '*':
            deenergise();
            stepper.step(-STEPS_PER_REV);
            deenergise();
            break;
        default:
            break;
        }
    }

    // Drive one small increment per loop tick to keep the motor responsive
    if (motorState == MotorState::CW)
        stepper.step(STEP_INCREMENT);
    else if (motorState == MotorState::CCW)
        stepper.step(-STEP_INCREMENT);
}
