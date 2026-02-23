const int pauseTapPin = 8;
const int keepAliveTapPin = 9;

// timing configuration
const unsigned long SHORTKEEPALIVE = UL;
const unsigned long LONGPAUSE = 5000UL;
const unsigned long TAP_DURATION = 200UL;        // how long a tap stays HIGH
const unsigned long DOUBLE_TAP_GAP = 2000UL;     // gap between 2 taps
const unsigned long SAFE_MARGIN_BEFORE = 1000UL; // time before double-tap starts
const unsigned long SAFE_MARGIN_AFTER = 3000UL;  // time after double-tap completes

// timing state variables
unsigned long lastPauseTrigger = 0;
unsigned long lastKeepAliveTrigger = 0;

// double-tap state
bool doubleTapActive = false;
int doubleTapStage = 0;
unsigned long doubleTapTimer = 0;

// keep-alive tap state
bool keepAliveActive = false;
unsigned long keepAliveTimer = 0;

// short-tap suppression
unsigned long suppressStart = 0;
unsigned long suppressEnd = 0;

void setup()
{
    pinMode(pauseTapPin, OUTPUT);
    pinMode(keepAliveTapPin, OUTPUT);
    digitalWrite(pauseTapPin, LOW);
    digitalWrite(keepAliveTapPin, LOW);

    Serial.begin(9600);
    Serial.println("System running...");
    Serial.println("Keep-alive every 1s | Double-tap every 5s | Extended quiet window before/after double-tap");
}

void loop()
{
    unsigned long now = millis();

    // -------------------------------------------------
    // 1Start a new double-tap cycle
    // -------------------------------------------------
    if (!doubleTapActive && (now - lastPauseTrigger >= LONGPAUSE))
    {
        Serial.println("Starting double-tap sequence...");
        doubleTapActive = true;
        doubleTapStage = 1;
        doubleTapTimer = now;

        // set suppression window for keep-alive
        suppressStart = now - SAFE_MARGIN_BEFORE;
        suppressEnd = now + DOUBLE_TAP_GAP + TAP_DURATION + SAFE_MARGIN_AFTER;

        digitalWrite(pauseTapPin, HIGH); // first tap ON
    }

    // -------------------------------------------------
    // 2Handle double-tap stages
    // -------------------------------------------------
    if (doubleTapActive)
    {
        switch (doubleTapStage)
        {
        case 1: // first tap ON
            if (now - doubleTapTimer >= TAP_DURATION)
            {
                digitalWrite(pauseTapPin, LOW);
                doubleTapStage = 2; // wait for gap
                doubleTapTimer = now;
            }
            break;

        case 2: // waiting for gap before second tap
            if (now - doubleTapTimer >= DOUBLE_TAP_GAP)
            {
                Serial.println("Second tap of double-tap");
                digitalWrite(pauseTapPin, HIGH);
                doubleTapStage = 3;
                doubleTapTimer = now;
            }
            break;

        case 3: // second tap ON
            if (now - doubleTapTimer >= TAP_DURATION)
            {
                digitalWrite(pauseTapPin, LOW);
                doubleTapActive = false;
                doubleTapStage = 0;
                lastPauseTrigger = now; // restart interval
                Serial.println("Double-tap complete (entering post-delay quiet zone)");
            }
            break;
        }
    }

    // -------------------------------------------------
    // Handle keep-alive tap (disabled inside suppression window)
    // -------------------------------------------------
    bool suppressKeepAlive = (now >= suppressStart && now <= suppressEnd);

    if (!suppressKeepAlive)
    {
        // start keep-alive tap
        if (!keepAliveActive && (now - lastKeepAliveTrigger >= SHORTKEEPALIVE))
        {
            keepAliveActive = true;
            keepAliveTimer = now;
            lastKeepAliveTrigger = now;
            digitalWrite(keepAliveTapPin, HIGH);
            Serial.println("Keep-alive tap");
        }

        // end keep-alive tap
        if (keepAliveActive && (now - keepAliveTimer >= TAP_DURATION))
        {
            digitalWrite(keepAliveTapPin, LOW);
            keepAliveActive = false;
        }
    }
    else
    {
        // ensure keep-alive pin is LOW during suppression
        if (keepAliveActive)
        {
            digitalWrite(keepAliveTapPin, LOW);
            keepAliveActive = false;
        }
    }
}