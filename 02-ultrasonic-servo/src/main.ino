#include <Servo.h>

Servo myServo;

const int TRIG_PIN = 4;
const int ECHO_PIN = 5;
const int SERVO_PIN = 3;

const int TRIGGER_DISTANCE = 20; // cm
int currentPos = 0;
int direction = 1; // 1 = forward, -1 = backward

long getDistance()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH);
    return duration / 58; // convert echo time to cm
}

void setup()
{
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    myServo.attach(SERVO_PIN);
    myServo.write(0);
}

void loop()
{
    long dist = getDistance();

    if (dist < TRIGGER_DISTANCE && dist > 0)
    {
        // Move one step in current direction
        currentPos += direction;

        // Bounce direction at the sweep limits
        if (currentPos >= 180)
            direction = -1;
        if (currentPos <= 0)
            direction = 1;

        myServo.write(currentPos);
        delay(10);
    }
    // freeze in place when nothing is detected in range
}
