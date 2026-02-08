const int WHITE_BTN_PIN = A0;     // the number of the white pushbutton pin
const int BLACK_BTN_PIN = A5;     // the number of the black pushbutton pin
const int RESET_BTN_PIN = A3;     // the number of the reset pushbutton pin
// white clock pins
const int WHITE_CLOCK_PIN_5 = 11; // the 'bottom' of White's clock
const int WHITE_CLOCK_PIN_4 = 10; // pins 9, 10 and 11 allow PWN (Pulse Width Modulation)
const int WHITE_CLOCK_PIN_3 = 9;
const int WHITE_CLOCK_PIN_2 = 13;
const int WHITE_CLOCK_PIN_1 = 12;
const int WHITE_CLOCK_PIN_0 = 8;  // the 'top' of White's clock
// black clock pins
const int BLACK_CLOCK_PIN_5 = 6;  // the 'bottom' of Black's clock
const int BLACK_CLOCK_PIN_4 = 5;  // pins 3, 5 and 5 allow PWN (Pulse Width Modulation)
const int BLACK_CLOCK_PIN_3 = 3;
const int BLACK_CLOCK_PIN_2 = 7;
const int BLACK_CLOCK_PIN_1 = 4;
const int BLACK_CLOCK_PIN_0 = 2;  // the 'top' of White's clock

const int threeMin = 3*60*100; // (3 minutes in centiseconds)
const int twoSec = 2*100; // (2 seconds in centiseconds)

int whiteStartTime = threeMin; // white's time from start
int blackStartTime = threeMin; // black's time from start
int whiteStartInc = twoSec;    // white's increment from start (2 seconds in centiseconds)
int blackStartInc = twoSec;    // white's increment from start (2 seconds in centiseconds)
int whiteTime; // white's time left
int blackTime; // black's time left
int whiteInc; // white's increment
int blackInc; // black's increment
int whiteLastState;
int blackLastState;
int resetLastState;

unsigned long lastTickTime = 0; 
int activePlayer = 0; // 0 = stopped, 1 = White, 2 = Black

void setup() {
  // initialize serial communication at 9600 bits per second:
  Serial.begin(9600);
  // initialize the pushbutton pin as an pull-up input
  pinMode(WHITE_BTN_PIN, INPUT_PULLUP);
  pinMode(BLACK_BTN_PIN, INPUT_PULLUP);
  pinMode(RESET_BTN_PIN, INPUT_PULLUP);
  // initialize the clock (LED) pins as outputs
  pinMode(WHITE_CLOCK_PIN_5, OUTPUT);
  pinMode(WHITE_CLOCK_PIN_4, OUTPUT);
  pinMode(WHITE_CLOCK_PIN_3, OUTPUT);
  pinMode(WHITE_CLOCK_PIN_2, OUTPUT);
  pinMode(WHITE_CLOCK_PIN_1, OUTPUT);
  pinMode(WHITE_CLOCK_PIN_0, OUTPUT);

  reset(); // resets White and Black clock
}

void loop() {
  if (whiteTime == 0 || blackTime == 0) { // animation if time out
    whiteInc = 0; // remove increment if button is pressed afterwards
    blackInc = 0;
    
    unlightLEDs();
    if (blackTime == 0) {
      for (int i = 0; i < 10; i++) {
        whiteRight(100);
        whiteLeft(100);
      }
    } else { 
      for (int i = 0; i < 10; i++) {
        blackRight(100);
        blackLeft(100);
      }
    }
    whiteTime = -1; // avoids getting stuck in this loop
    blackTime = -1;
  }
  
  unsigned long currentTime = millis();
  
  // read the state of the switches/buttons:
  int whiteButtonState = digitalRead(WHITE_BTN_PIN);
  int blackButtonState = digitalRead(BLACK_BTN_PIN);
  int resetButtonState = digitalRead(RESET_BTN_PIN);

  if (resetButtonState == LOW && resetLastState == HIGH) { // pause/reset button was pressed; pauses clock on first click, resets on second
      if(activePlayer == 0)// is clock paused
        reset();
      else
        pause();
    }

  if (whiteButtonState == LOW && whiteLastState == HIGH && (activePlayer == 0 || activePlayer == 1)) { // white button was pressed
    activePlayer = 2; // black's turn
    whiteTime += whiteInc; // add increment
  }
  
  if (blackButtonState == LOW && blackLastState == HIGH && (activePlayer == 0 || activePlayer == 2)) { // black button was pressed
    activePlayer = 1; // white's turn
    blackTime += blackInc; // add increment
  }

  if (currentTime - lastTickTime >= 100) { // update clocks when 100ms has passed
    lastTickTime = currentTime; // update the "last check" time

    if (activePlayer == 1 && whiteTime > 0) {
      whiteTime -= 10; // subtract time (100ms = 10 centiseconds)
      updateLEDs();
    } 
    else if (activePlayer == 2 && blackTime > 0) {
      blackTime -= 10;
      updateLEDs();
    }
  }

    whiteLastState = whiteButtonState; // saves the state white button just was in
    blackLastState = blackButtonState; // saves the state black button just was in
    resetLastState = resetButtonState; // saves the state reset button just was in
  }

  /**
   * Resets both players clock's to their initial start time
   */
  void reset() {
    pause();
    whiteTime = whiteStartTime;
    blackTime = blackStartTime;
    whiteInc = whiteStartInc;
    blackInc = blackStartInc;
    resetLEDs();
    }

  /**
   * Pauses both players clock's
   */
  void pause() {
    activePlayer = 0;
  }

  /**
   * Unlights all LEDs
   */
  void unlightLEDs() {
    // unlight all LEDs
    analogWrite(WHITE_CLOCK_PIN_5, 0);
    analogWrite(WHITE_CLOCK_PIN_4, 0);
    analogWrite(WHITE_CLOCK_PIN_3, 0);
    digitalWrite(WHITE_CLOCK_PIN_2, 0);
    digitalWrite(WHITE_CLOCK_PIN_1, 0);
    digitalWrite(WHITE_CLOCK_PIN_0, 0);
    
    analogWrite(BLACK_CLOCK_PIN_0, 0);
    analogWrite(BLACK_CLOCK_PIN_1, 0);
    analogWrite(BLACK_CLOCK_PIN_2, 0);
    digitalWrite(BLACK_CLOCK_PIN_3, 0);
    digitalWrite(BLACK_CLOCK_PIN_4, 0);
    digitalWrite(BLACK_CLOCK_PIN_5, 0);
    }
 

  /**
   * Resets the clock-LED lights (lights them up)
   */
  void resetLEDs () {
    unlightLEDs(); // unlight all LEDs

  // one light pass back and forth animation
  whiteRight(50);
  blackRight(50);
  blackLeft(50);
  whiteLeft(50);
  
  // light white's clock's up
  analogWrite(WHITE_CLOCK_PIN_5, 200);
  delay(100);
  analogWrite(WHITE_CLOCK_PIN_4, 200);
  delay(100);
  analogWrite(WHITE_CLOCK_PIN_3, 200);
  delay(100);
  digitalWrite(WHITE_CLOCK_PIN_2, 200);
  delay(100);
  digitalWrite(WHITE_CLOCK_PIN_1, 200);
  delay(100);
  digitalWrite(WHITE_CLOCK_PIN_0, 200);
  delay(100);
  // light black's clock's up
  digitalWrite(BLACK_CLOCK_PIN_0, 200);
  delay(100);
  digitalWrite(BLACK_CLOCK_PIN_1, 200);
  delay(100);
  digitalWrite(BLACK_CLOCK_PIN_2, 200);
  delay(100);
  analogWrite(BLACK_CLOCK_PIN_3, 200);
  delay(100);
  analogWrite(BLACK_CLOCK_PIN_4, 200);
  delay(100);
  analogWrite(BLACK_CLOCK_PIN_5, 200);
}

  void updateLEDs() {
    double wPercentage = (float)whiteTime / whiteStartTime * 100;
    float bPercentage = (float)blackTime / blackStartTime * 100;
    if (wPercentage == 0) {
        digitalWrite(WHITE_CLOCK_PIN_0, 0);
        digitalWrite(WHITE_CLOCK_PIN_1, 0);
        digitalWrite(WHITE_CLOCK_PIN_2, 0);
        analogWrite(WHITE_CLOCK_PIN_3, 0);
        analogWrite(WHITE_CLOCK_PIN_4, 0);
        analogWrite(WHITE_CLOCK_PIN_5, 0);
        for (int i = 0; i < 5; i++) {
          digitalWrite(WHITE_CLOCK_PIN_0, 200);
          digitalWrite(WHITE_CLOCK_PIN_1, 200);
          digitalWrite(WHITE_CLOCK_PIN_2, 200);
          analogWrite(WHITE_CLOCK_PIN_3, 200);
          analogWrite(WHITE_CLOCK_PIN_4, 200);
          analogWrite(WHITE_CLOCK_PIN_5, 200);
          delay(50);
          digitalWrite(WHITE_CLOCK_PIN_0, 0);
          digitalWrite(WHITE_CLOCK_PIN_1, 0);
          digitalWrite(WHITE_CLOCK_PIN_2, 0);
          analogWrite(WHITE_CLOCK_PIN_3, 0);
          analogWrite(WHITE_CLOCK_PIN_4, 0);
          analogWrite(WHITE_CLOCK_PIN_5, 0);
          delay(50);
        }
    } else if (wPercentage >= 100) {
        digitalWrite(WHITE_CLOCK_PIN_0, 200);
        digitalWrite(WHITE_CLOCK_PIN_1, 200);
        digitalWrite(WHITE_CLOCK_PIN_2, 200);
        analogWrite(WHITE_CLOCK_PIN_3, 200);
        analogWrite(WHITE_CLOCK_PIN_4, 200);
        analogWrite(WHITE_CLOCK_PIN_5, 200);
    } else if (wPercentage >= 83.33) {
        digitalWrite(WHITE_CLOCK_PIN_0, (wPercentage - 83.33) / 16.67 * 200);
        digitalWrite(WHITE_CLOCK_PIN_1, 200);
        digitalWrite(WHITE_CLOCK_PIN_2, 200);
        analogWrite(WHITE_CLOCK_PIN_3, 200);
        analogWrite(WHITE_CLOCK_PIN_4, 200);
        analogWrite(WHITE_CLOCK_PIN_5, 200);
    } else if (wPercentage >= 66.66) {
        digitalWrite(WHITE_CLOCK_PIN_0, 0);
        digitalWrite(WHITE_CLOCK_PIN_1, (wPercentage - 66.66) / 16.67 * 200);
        digitalWrite(WHITE_CLOCK_PIN_2, 200);
        analogWrite(WHITE_CLOCK_PIN_3, 200);
        analogWrite(WHITE_CLOCK_PIN_4, 200);
        analogWrite(WHITE_CLOCK_PIN_5, 200);
    } else if (wPercentage >= 50) {
        digitalWrite(WHITE_CLOCK_PIN_0, 0);
        digitalWrite(WHITE_CLOCK_PIN_1, 0);
        digitalWrite(WHITE_CLOCK_PIN_2, (wPercentage - 50) / 16.67 * 200);
        analogWrite(WHITE_CLOCK_PIN_3, 200);
        analogWrite(WHITE_CLOCK_PIN_4, 200);
        analogWrite(WHITE_CLOCK_PIN_5, 200);
    } else if (wPercentage >= 33.33) {
        digitalWrite(WHITE_CLOCK_PIN_0, 0);
        digitalWrite(WHITE_CLOCK_PIN_1, 0);
        digitalWrite(WHITE_CLOCK_PIN_2, 0);
        analogWrite(WHITE_CLOCK_PIN_3, (wPercentage - 33.33) / 16.67 * 200);
        analogWrite(WHITE_CLOCK_PIN_4, 200);
        analogWrite(WHITE_CLOCK_PIN_5, 200);
    } else if (wPercentage >= 16.66) {
        digitalWrite(WHITE_CLOCK_PIN_0, 0);
        digitalWrite(WHITE_CLOCK_PIN_1, 0);
        digitalWrite(WHITE_CLOCK_PIN_2, 0);
        analogWrite(WHITE_CLOCK_PIN_3, 0);
        analogWrite(WHITE_CLOCK_PIN_4, (wPercentage - 16.66) / 16.67 * 200);
        analogWrite(WHITE_CLOCK_PIN_5, 200);
    } else if (wPercentage > 0) {
        digitalWrite(WHITE_CLOCK_PIN_0, 0);
        digitalWrite(WHITE_CLOCK_PIN_1, 0);
        digitalWrite(WHITE_CLOCK_PIN_2, 0);
        analogWrite(WHITE_CLOCK_PIN_3, 0);
        analogWrite(WHITE_CLOCK_PIN_4, 0);
        analogWrite(WHITE_CLOCK_PIN_5, wPercentage / 16.67 * 200);
    }

    if (bPercentage == 0) {
        digitalWrite(BLACK_CLOCK_PIN_0, 0);
        digitalWrite(BLACK_CLOCK_PIN_1, 0);
        digitalWrite(BLACK_CLOCK_PIN_2, 0);
        analogWrite(BLACK_CLOCK_PIN_3, 0);
        analogWrite(BLACK_CLOCK_PIN_4, 0);
        analogWrite(BLACK_CLOCK_PIN_5, 0);
        for (int i = 0; i < 5; i++) {
          digitalWrite(BLACK_CLOCK_PIN_0, 200);
          digitalWrite(BLACK_CLOCK_PIN_1, 200);
          digitalWrite(BLACK_CLOCK_PIN_2, 200);
          analogWrite(BLACK_CLOCK_PIN_3, 200);
          analogWrite(BLACK_CLOCK_PIN_4, 200);
          analogWrite(BLACK_CLOCK_PIN_5, 200);
          delay(50);
          digitalWrite(BLACK_CLOCK_PIN_0, 0);
          digitalWrite(BLACK_CLOCK_PIN_1, 0);
          digitalWrite(BLACK_CLOCK_PIN_2, 0);
          analogWrite(BLACK_CLOCK_PIN_3, 0);
          analogWrite(BLACK_CLOCK_PIN_4, 0);
          analogWrite(BLACK_CLOCK_PIN_5, 0);
          delay(50);
        }
    } else if (bPercentage >= 100) {
        digitalWrite(BLACK_CLOCK_PIN_0, 200);
        digitalWrite(BLACK_CLOCK_PIN_1, 200);
        digitalWrite(BLACK_CLOCK_PIN_2, 200);
        analogWrite(BLACK_CLOCK_PIN_3, 200);
        analogWrite(BLACK_CLOCK_PIN_4, 200);
        analogWrite(BLACK_CLOCK_PIN_5, 200);
    } else if (bPercentage >= 83.33) {
        digitalWrite(BLACK_CLOCK_PIN_0, (bPercentage - 83.33) / 16.67 * 200);
        digitalWrite(BLACK_CLOCK_PIN_1, 200);
        digitalWrite(BLACK_CLOCK_PIN_2, 200);
        analogWrite(BLACK_CLOCK_PIN_3, 200);
        analogWrite(BLACK_CLOCK_PIN_4, 200);
        analogWrite(BLACK_CLOCK_PIN_5, 200);
    } else if (bPercentage >= 66.66) {
        digitalWrite(BLACK_CLOCK_PIN_0, 0);
        digitalWrite(BLACK_CLOCK_PIN_1, (bPercentage - 66.66) / 16.67 * 200);
        digitalWrite(BLACK_CLOCK_PIN_2, 200);
        analogWrite(BLACK_CLOCK_PIN_3, 200);
        analogWrite(BLACK_CLOCK_PIN_4, 200);
        analogWrite(BLACK_CLOCK_PIN_5, 200);
    } else if (bPercentage >= 50) {
        digitalWrite(BLACK_CLOCK_PIN_0, 0);
        digitalWrite(BLACK_CLOCK_PIN_1, 0);
        digitalWrite(BLACK_CLOCK_PIN_2, (bPercentage - 50) / 16.67 * 200);
        analogWrite(BLACK_CLOCK_PIN_3, 200);
        analogWrite(BLACK_CLOCK_PIN_4, 200);
        analogWrite(BLACK_CLOCK_PIN_5, 200);
    } else if (bPercentage >= 33.33) {
        digitalWrite(BLACK_CLOCK_PIN_0, 0);
        digitalWrite(BLACK_CLOCK_PIN_1, 0);
        digitalWrite(BLACK_CLOCK_PIN_2, 0);
        analogWrite(BLACK_CLOCK_PIN_3, (bPercentage - 33.33) / 16.67 * 200);
        analogWrite(BLACK_CLOCK_PIN_4, 200);
        analogWrite(BLACK_CLOCK_PIN_5, 200);
    } else if (bPercentage >= 16.66) {
        digitalWrite(BLACK_CLOCK_PIN_0, 0);
        digitalWrite(BLACK_CLOCK_PIN_1, 0);
        digitalWrite(BLACK_CLOCK_PIN_2, 0);
        analogWrite(BLACK_CLOCK_PIN_3, 0);
        analogWrite(BLACK_CLOCK_PIN_4, (bPercentage - 16.66) / 16.67 * 200);
        analogWrite(BLACK_CLOCK_PIN_5, 200);
    } else if (bPercentage > 0) {
        digitalWrite(BLACK_CLOCK_PIN_0, 0);
        digitalWrite(BLACK_CLOCK_PIN_1, 0);
        digitalWrite(BLACK_CLOCK_PIN_2, 0);
        analogWrite(BLACK_CLOCK_PIN_3, 0);
        analogWrite(BLACK_CLOCK_PIN_4, 0);
        analogWrite(BLACK_CLOCK_PIN_5, bPercentage / 16.67 * 200);
    }
  }

   /**
   * Sends one lit light across from left to right on the white clock
   */
  void whiteRight(int interval) {
    analogWrite(WHITE_CLOCK_PIN_5, 200);
    delay(interval);
    analogWrite(WHITE_CLOCK_PIN_5, 0);
    analogWrite(WHITE_CLOCK_PIN_4, 200);
    delay(interval);
    analogWrite(WHITE_CLOCK_PIN_4, 0);
    analogWrite(WHITE_CLOCK_PIN_3, 200);
    delay(interval);
    analogWrite(WHITE_CLOCK_PIN_3, 0);
    digitalWrite(WHITE_CLOCK_PIN_2, 200);
    delay(interval);
    digitalWrite(WHITE_CLOCK_PIN_2, 0);
    digitalWrite(WHITE_CLOCK_PIN_1, 200);
    delay(interval);
    digitalWrite(WHITE_CLOCK_PIN_1, 0);
    digitalWrite(WHITE_CLOCK_PIN_0, 200);
    delay(interval);
    digitalWrite(WHITE_CLOCK_PIN_0, 0);
    }

  /**
   * Sends one lit light across from right to left on the white clock
   */
  void whiteLeft(int interval) {
    digitalWrite(WHITE_CLOCK_PIN_0, 200);
    delay(interval);
    digitalWrite(WHITE_CLOCK_PIN_0, 0);
    digitalWrite(WHITE_CLOCK_PIN_1, 200);
    delay(interval);
    digitalWrite(WHITE_CLOCK_PIN_1, 0);
    digitalWrite(WHITE_CLOCK_PIN_2, 200);
    delay(interval);
    digitalWrite(WHITE_CLOCK_PIN_2, 0);
    analogWrite(WHITE_CLOCK_PIN_3, 200);
    delay(interval);
    analogWrite(WHITE_CLOCK_PIN_3, 0);
    analogWrite(WHITE_CLOCK_PIN_4, 200);
    delay(interval);
    analogWrite(WHITE_CLOCK_PIN_4, 0);
    analogWrite(WHITE_CLOCK_PIN_5, 200);
    delay(interval);
    analogWrite(WHITE_CLOCK_PIN_5, 0);
    }

   /**
   * Sends one lit light across from right to left on the black clock
   */
  void blackRight(int interval) {
    digitalWrite(BLACK_CLOCK_PIN_0, 200);
    delay(interval);
    digitalWrite(BLACK_CLOCK_PIN_0, 0);
    digitalWrite(BLACK_CLOCK_PIN_1, 200);
    delay(interval);
    digitalWrite(BLACK_CLOCK_PIN_1, 0);
    digitalWrite(BLACK_CLOCK_PIN_2, 200);
    delay(interval);
    digitalWrite(BLACK_CLOCK_PIN_2, 0);
    analogWrite(BLACK_CLOCK_PIN_3, 200);
    delay(interval);
    analogWrite(BLACK_CLOCK_PIN_3, 0);
    analogWrite(BLACK_CLOCK_PIN_4, 200);
    delay(interval);
    analogWrite(BLACK_CLOCK_PIN_4, 0);
    analogWrite(BLACK_CLOCK_PIN_5, 200);
    delay(interval);
    analogWrite(BLACK_CLOCK_PIN_5, 0);
    }

    /**
   * Sends one lit light across from left to right on the black clock
   */
  void blackLeft(int interval) {
    analogWrite(BLACK_CLOCK_PIN_5, 200);
    delay(interval);
    analogWrite(BLACK_CLOCK_PIN_5, 0);
    analogWrite(BLACK_CLOCK_PIN_4, 200);
    delay(interval);
    analogWrite(BLACK_CLOCK_PIN_4, 0);
    analogWrite(BLACK_CLOCK_PIN_3, 200);
    delay(interval);
    analogWrite(BLACK_CLOCK_PIN_3, 0);
    digitalWrite(BLACK_CLOCK_PIN_2, 200);
    delay(interval);
    digitalWrite(BLACK_CLOCK_PIN_2, 0);
    digitalWrite(BLACK_CLOCK_PIN_1, 200);
    delay(interval);
    digitalWrite(BLACK_CLOCK_PIN_1, 0);
    digitalWrite(BLACK_CLOCK_PIN_0, 200);
    delay(interval);
    digitalWrite(BLACK_CLOCK_PIN_0, 0);
    }
