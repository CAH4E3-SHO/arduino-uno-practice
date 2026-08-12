// 8x8 LED Matrix (1588AS) + Joystick (HW-504)
// COL = anode (HIGH = on), ROW = cathode (LOW = on)

const int rowPins[8] = {13, A3, 9, 10, 2, 8, 3, 6};
const int colPins[8] = {A2, 4, 5, 12, 7, 11, A4, A5};
const int allPins[16] = {2, 3, 4, 5, 6, 7, 8, 9, 13, 12, 11, 10, A2, A3, A4, A5};

const int JOY_X = A1;
const int JOY_Y = A0;

int dotX = 3;
int dotY = 3;

unsigned long lastMove = 0;
const unsigned long MOVE_DELAY = 150; // ms between position updates

// Set every row/col pin to Hi-Z (INPUT) to turn all LEDs off before
// lighting the next pixel — avoids ghosting from the previously lit LED.
void clearMatrix()
{
    for (int i = 0; i < 16; i++)
    {
        pinMode(allPins[i], INPUT);
    }
}

void drawDot(int x, int y)
{
    clearMatrix();
    pinMode(rowPins[y], OUTPUT);
    digitalWrite(rowPins[y], LOW); // cathode LOW
    pinMode(colPins[x], OUTPUT);
    digitalWrite(colPins[x], HIGH); // anode HIGH
}

void setup()
{
    pinMode(JOY_X, INPUT);
    pinMode(JOY_Y, INPUT);
    clearMatrix();
}

void loop()
{
    unsigned long now = millis();

    if (now - lastMove >= MOVE_DELAY)
    {
        int joyX = analogRead(JOY_X);
        int joyY = analogRead(JOY_Y);
        bool moved = false;

        if (joyX < 400)
        {
            dotY++;
            moved = true;
        }
        if (joyX > 600)
        {
            dotY--;
            moved = true;
        }
        if (joyY < 400)
        {
            dotX--;
            moved = true;
        }
        if (joyY > 600)
        {
            dotX++;
            moved = true;
        }

        if (moved)
        {
            dotX = constrain(dotX, 0, 7);
            dotY = constrain(dotY, 0, 7);
            lastMove = now;
        }
    }

    // Redraw every loop tick (not just on move) — this is what keeps the
    // LED lit continuously between position updates.
    drawDot(dotX, dotY);
}
