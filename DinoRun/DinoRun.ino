 #include <FastLED.h> // Includes the FastLED library to interact with the WS2812B LED strips
// If wanted, can use different types of LED strips, provided they are supported by FastLED, and you edit the type of strip in the code:

/* TODO
* Edit led_letter(char mChar, int mStartLED, CRGB mColor) so you can set the LED directly to mColor instead of setting the red, green, and blue individually
* 
*/

#define STRIP_TYPE WS2812B // The type of LED strip. 
// MUST be supported by FastLED

#define NUM_LEDS 60 // Assumes all LED strips have the same # of LEDS
#define NUM_STRIPS 5 // REQUIRES 5 strips to work, unless many changes made
#define LETTER_WIDTH 4 // for displayWords() DO NOT CHANGE
#define WORD_COLOR 0x280945 // for displayWords() // use HEX ex:280945
//https://htmlcolorcodes.com/color-picker/ is a good site to find color hex codes
#define WORDDELAY 1500 // for displayWords() in ms

int brightness = 50; // 0-255

// The LED strip pins
#define LEDPIN1 8 //TOP
#define LEDPIN2 7
#define LEDPIN3 6
#define LEDPIN4 5
#define LEDPIN5 4 

#define Xpin A0 // Joystick X Pin
#define Ypin A1 // Joystick Y Pin
#define Spin 2 // Joystick switch pin
int Xval; // Joystick X Value
int Yval; // Joystick Y Value
int Sval; // Joystick switch state value

// Creates an array containing the LED strips and the LEDs per strip
CRGB leds[NUM_STRIPS][NUM_LEDS]; 

void setup() {
  // Adds the 5 LED strips to FastLED
  FastLED.addLeds<STRIP_TYPE, LEDPIN1, GRB> (leds[0],NUM_LEDS);
  FastLED.addLeds<STRIP_TYPE, LEDPIN2, GRB> (leds[1],NUM_LEDS);
  FastLED.addLeds<STRIP_TYPE, LEDPIN3, GRB> (leds[2],NUM_LEDS);
  FastLED.addLeds<STRIP_TYPE, LEDPIN4, GRB> (leds[3],NUM_LEDS);
  FastLED.addLeds<STRIP_TYPE, LEDPIN5, GRB> (leds[4],NUM_LEDS);

  FastLED.setBrightness(brightness);
  pinMode (Xpin, INPUT); // Sets the Xpin input on the arduino to input
  pinMode (Ypin, INPUT); // for the Ypin
  pinMode (Spin, INPUT); // for the Switch state
  digitalWrite(Spin, HIGH);
  Serial.begin(9600);
}

void loop() {
  /*
  displayWords("Play Dino Runner");
  readJoystick();
  if (Sval == 0) {
    displayWords("Running . . .")
  }
  */
  //displayWords("Tech! Engineering! Art! Rock!");
  draw();
  
}

void displayWords(String words) { // Put this in loop if you want it to run continuously
  //TODO: make it so you can put a string into the displayWords() func, and have it parse (maybe replace wordarray with a string that is parsed through so led_word recieves the current word)

  Serial.print("the words are: ");
  Serial.println(words);
  int position = 0;
  blankOut();


  int startSpace = 0;
  String currWord = "";
  while (true) {
    Serial.print("the current word is ");
    currWord = words.substring(startSpace, words.indexOf(" ", startSpace));
    Serial.println(currWord);

    Serial.print("Position is ");
    Serial.println(position);

    position = led_word(currWord, currWord.length(), position, WORD_COLOR);
    delay(WORDDELAY);

    if (words.indexOf(" ", startSpace) == -1) {
      break;
    }
    startSpace = words.indexOf(" ", startSpace + 1) + 1;
  }

}

int charToAlphabetIndex(char mChar) {
    if (mChar >= 'A' && mChar <= 'Z') {
        // Convert uppercase letter to index 0-25 
        return mChar - 'A';
    } else if (mChar >= 'a' && mChar <= 'z') {
        // Convert lowercase letter to index 0-25
        return mChar - 'a';
    } else {
        // Handle non-alphabet characters (optional)
        return -1; // Return -1 for non-alphabet characters
    }
}

void led_letter(char mChar, int mStartLED, CRGB mColor) {
  int pling[NUM_STRIPS] = {1,1,1,0,1}; // The lights to light if an ! is to be displayed
  if (mChar == '!') {
    for (int i=0;i<NUM_STRIPS; i++) {
      leds[i][mStartLED].red = pling[i] * mColor.red; // the red component of WORD_COLOR
      leds[i][mStartLED].green = pling[i] * mColor.green; // green component of WORD_COLOR
      leds[i][mStartLED].blue = pling[i] * mColor.blue; // blue component of WORD_COLOR
    }
  }
  else {
    int charidx = charToAlphabetIndex(mChar);
    if (charidx != -1)
    {
      // Define the alphabet as a 3D array with 26 letters (5x4 for each letter)
      int alphabet[26][NUM_STRIPS][4] = {
          // A
          {{0, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 1, 1, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1}},
          
          // B
          {{1, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 1, 1, 0}},
          
          // C
          {{0, 1, 1, 1},
          {1, 0, 0, 0},
          {1, 0, 0, 0},
          {1, 0, 0, 0},
          {0, 1, 1, 1}},
          
          // D
          {{1, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 1, 1, 0}},
          
          // E
          {{1, 1, 1, 1},
          {1, 0, 0, 0},
          {1, 1, 1, 0},
          {1, 0, 0, 0},
          {1, 1, 1, 1}},
          
          // F
          {{1, 1, 1, 1},
          {1, 0, 0, 0},
          {1, 1, 1, 0},
          {1, 0, 0, 0},
          {1, 0, 0, 0}},
          
          // G
          {{0, 1, 1, 1},
          {1, 0, 0, 0},
          {1, 0, 1, 1},
          {1, 0, 0, 1},
          {0, 1, 1, 1}},
          
          // H
          {{1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 1, 1, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1}},
          
          // I
          {{1, 1, 1, 1},
          {0, 0, 1, 0},
          {0, 0, 1, 0},
          {0, 0, 1, 0},
          {1, 1, 1, 1}},
          
          // J
          {{0, 0, 1, 1},
          {0, 0, 0, 1},
          {0, 0, 0, 1},
          {1, 0, 0, 1},
          {0, 1, 1, 0}},
          
          // K
          {{1, 0, 0, 1},
          {1, 0, 1, 0},
          {1, 1, 0, 0},
          {1, 0, 1, 0},
          {1, 0, 0, 1}},
          
          // L
          {{1, 0, 0, 0},
          {1, 0, 0, 0},
          {1, 0, 0, 0},
          {1, 0, 0, 0},
          {1, 1, 1, 1}},
          
          // M
          {{1, 0, 0, 1},
          {1, 1, 1, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1}},
          
          // N
          {{1, 0, 0, 1},
          {1, 1, 0, 1},
          {1, 0, 1, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1}},
          
          // O
          {{0, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {0, 1, 1, 0}},
          
          // P
          {{1, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 1, 1, 0},
          {1, 0, 0, 0},
          {1, 0, 0, 0}},
          
          // Q
          {{0, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 1, 1},
          {0, 1, 1, 1}},
          
          // R
          {{1, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 1, 1, 0},
          {1, 0, 1, 0},
          {1, 0, 0, 1}},
          
          // S
          {{0, 1, 1, 1},
          {1, 0, 0, 0},
          {0, 1, 1, 0},
          {0, 0, 0, 1},
          {1, 1, 1, 0}},
          
          // T
          {{1, 1, 1, 1},
          {0, 0, 1, 0},
          {0, 0, 1, 0},
          {0, 0, 1, 0},
          {0, 0, 1, 0}},
          
          // U
          {{1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {0, 1, 1, 0}},
          
          // V
          {{1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {0, 1, 1, 0},
          {0, 1, 1, 0}},
          
          // W
          {{1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 0, 0, 1},
          {1, 1, 1, 1},
          {1, 0, 0, 1}},
          
          // X
          {{1, 0, 0, 1},
          {0, 1, 1, 0},
          {0, 1, 1, 0},
          {1, 0, 0, 1},
          {1, 0, 0, 1}},
          
          // Y
          {{1, 0, 0, 1},
          {0, 1, 1, 0},
          {0, 1, 1, 0},
          {0, 0, 1, 0},
          {0, 0, 1, 0}},
          
          // Z
          {{1, 1, 1, 1},
          {0, 0, 0, 1},
          {0, 1, 1, 0},
          {1, 0, 0, 0},
          {1, 1, 1, 1}}
      };

      for (int i=0;i<NUM_STRIPS; i++) {
        for (int j=0; j<4; j++) {
            leds[i][mStartLED+j].red = alphabet[charidx][i][j] * mColor.red;
            leds[i][mStartLED+j].green = alphabet[charidx][i][j] * mColor.green;
            leds[i][mStartLED+j].blue = alphabet[charidx][i][j] * mColor.blue;
        }
      }
    }
    else {
      // invalid input. Do nothing
      /* not really needed
      Serial.print("Invalid character:");
      Serial.println(mChar);
      */
      true;
    }
  }
}

int led_word(String mStr, int mStrLen, int mStartLED, CRGB mColor) {
  int letter = 0;
  int nextLED = mStartLED;
  Serial.println("Starting led_word");

  if (mStartLED + (mStrLen*(LETTER_WIDTH+1)) > NUM_LEDS) {
    if (mStrLen*(LETTER_WIDTH+1) > NUM_LEDS)
    {
      char lstr[200] = "";
      sprintf(lstr, "This word is too long: %s", mStr);
      Serial.println("Error");
      Serial.println(lstr);
      return -1;
      // Breaks here.
    }
    else
    {
      // delay(WORDDELAY);
      nextLED = 0;
      blankOut();
    }
  }
  
  while (letter < mStrLen){
    led_letter(mStr[letter], nextLED, mColor);
    letter++;
    nextLED += LETTER_WIDTH+1;
  }

  FastLED.show();
  //Serial.println(nextLED+4);
  return nextLED+4; // add extra space for the between word space.
}

void blankOut (){
  for (int i=0; i<NUM_STRIPS; i++)
  {
    for (int j=0;j<NUM_LEDS;j++) {
      leds[i][j] = CRGB::Black;
    }
  }
  FastLED.show();
}

void readJoystick(){ // For Joystick Values
  Xval=analogRead(Ypin); // Ypin reads left/right (assuming pins oriented down) 
  //so swapped for normal coodrinate plane
  Yval=analogRead(Xpin); // Xpin reads up/down
  Sval=digitalRead(Spin);
}

void printJoystick(){ // For Joystick Values
  Serial.print("X Value = ");
  Serial.print(Xval);
  Serial.print(", Y Value = ");
  Serial.print(Yval);
  Serial.print(", Switch State is ");
  Serial.println(Sval); // Sval == 1 means not pressed, == 0 means pressed
}

void draw() { //put in loop() to be able to draw using a joystick!
  // a function to
  int x=0;
  int y=0;
  CRGBPalette16 myPalette;
  myPalette = RainbowStripesColors_p;
  uint8_t index = 200; //the starting color index for the palette; 0-255
  Serial.print("Reset. Y = ");
  Serial.println(y);
  

  while (true){
    if (!(y<5 && y>=0)) {
      Serial.print("Y out of bounds! Y == ");
      Serial.println(y);
    }

    if (!(x<60 && x>=0)) {
      Serial.print("X out of bounds! X == ");
      Serial.println(x);
    }
    // At start of loop, 0<=y<=4
    // Overall process is:
    // 1. Turn on LED
    // 2. Listen to Joystick
    // 3. Modify x, y and index - while ensuring start of loop conditions are met.

    leds[y][x] = ColorFromPalette(myPalette, index);
    FastLED.show();

    readJoystick();

    // Uncomment if you want current LED to blink. However, it reduces the responsiveness of the joystick
    if (!(Xval>850||Xval<150||Yval>850||Yval<150)) {
      blink(y,x, index, 100);
    }
    /*
    else {
      blink(y,x,index, 50);
    }
    */
    

    /*
    if (Sval == 0) {

    }
    */

    //if the x value of the joystick is > 850 (to the right), increases x
    //so the drawn pixel also moves to the right
    if (Xval > 850) {
      x--;
    }

    //if the x value of the joystick is < 150 (left), decreases x
    if (Xval < 150) {
      x++;
    }

    //if the y value of the joystick is > 850 (to the up), increases y
    //so the drawn pixel also moves to the right
    if (Yval > 850) {
      y++;
    }

    //if the y value of the joystick is < 150 (down), decreases y
    if (Yval < 150) {
      y--;
    }

    //if the joystick is pressed, advances the color palette index
    if (Sval == 0) {
      index += 3;
    }

    //if x coord is < 0, sets it to NUM_LEDS (so it wraps around)
    if (x <= -1){
      x = NUM_LEDS-1;
      Serial.println("wrap left");
    }

    //if x coord is > NUM_LEDS, sets it to 0 (back to the start)
    if (x >= NUM_LEDS){
      x = 0;
      Serial.println("wrap right");
    }

    //if y coord is < 0, sets it to NUM_LEDS (so it wraps around)
    if (y <= -1){
      //Serial.print("Y before top wrap is... ");
      //Serial.println(y);
      y = NUM_STRIPS-1;
      Serial.println("wrap top");
      //Serial.print("Y after top wrap is... ");
      //Serial.println(y);
    }

    //if y coord is > NUM_STRIPS, sets it to 0 (back to the start)
    if (y >= NUM_STRIPS){
      y = 0;
      Serial.println("wrap under");
    }

    delay(75);
  }
}

void blink(int y, int x, int index, int delayms) {
  CRGBPalette16 myPalette;
  myPalette = RainbowStripesColors_p;
  leds[y][x] = CRGB::Black;
  FastLED.show();
  delay(delayms);
  leds[y][x] = ColorFromPalette(myPalette, index);
  FastLED.show();
  delay(delayms);
}
