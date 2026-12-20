---
title: "LED Strip Dino Run"
author: "KerhylonKava"
description: "5 WS2812B LED strips 60 LEDs in length and a joystick hooked up to an Arduino to play a modified dino runner!"
created_at: "2026-12-01"
---


**Contents**
<details>
  <summary>Expand</summary>
  
  - [Dec 1 & 2 (2 hrs)](#dec-1--2)
  - [Dec 3 (3.5 hrs)](#dec-3)
  - [Dec 4 (1 hr)](#dec-4)
  - [Dec 5 (1.75 hrs)](#dec-5)

</details>

---

### Dec 5

**displayWords("works!!!");**

Success! I can now call displayWords() with a string in the argument, and it will display that string, like so:

```
void loop() {
  displayWords("Huzzah!!!");
  displayWords("It works!");
}
```

<img src="Media/HuzzahDec5.jpeg" alt="LEDs displaying Huzzah!" height="200">

<img src="Media/ItWorksDec5.jpeg" alt="LEDs displaying It Works!" height="200">

Initially, I thought it would be significantly harder because I'd have to learn how to use pointers and char arrays like used in c, but I guess Arduino actuallly uses C++ (which I didn't realize at first because the Arduino file endings are .ino not .cpp), so Strings exist and function like in java. One more thing that carries over from my AP CompSci class!

The displayWords() function itself works by iterating through each word (which is isolated by splitting by the spaces), and then thankfully I didn't need to edit the led_word() function that it calls, or the led_letter() function that led_word() calls, or at least, not much.

Next step? 

I'm curious what generating a random frequency of obstacles will look like for c++, and I also want to write a function that shifts all those obstacles steadily to the left. Later, I can add a 2 or 3 LED tall "player", and figure out how I want ot detect collisions with the obstacles. It'd also be cool to add powerups, but thats probably quite far ahead in development.

**Total time spent: 1.75 hrs**

---

### Dec 4

*Testing and small changes*

I started out the by having both my parents test drawing on the LEDs, and my mom gave me feedback that it was too difficult to change the color by pressing down and moving the joystick up/down, so I edited the code to change the color when the joystick was just pressed down. It does remove the ability to retreat the color palette index, but I think thats ok.

<sup>(Approx 0.25 hrs)</sup>

I also noticed that sometimes it was difficult to tell where the active LED was, so I made a function that made it turn off then on (blink), but that reduced the responsiveness of the joystick control (because of the delay in the blink). After fiddling with the delay on the blink, I ultimately decided to comment it out of the draw function, but I still kept the blink() function code in there in case I wanted to re-implement it.

Next step? 

Edit the displayWords() function to take the words displayed as an argument, instead of hard-coded inside the function. Thankfully there is already code to display the letters and words (its not hardcoded in the sense that I have to call each individual LED), but the words to display are inside an array in the function, which is not ideal if I want to be able to display different words using the same displayWords() function.

**Total time spent: 1 hr**

---

### Dec 3

*Things didn't work, but now they do!* <sub><sup>ish</sub></sup>

Today has certainly been a day.

In the morning I assembled the arduino wiring <img src="Media/WiringDec3.jpeg" alt="The Wiring" height="300" align="right">(pictured to the right) and began testing the code I wrote/edited over the past few days, and there were definitely problems. It could still, thankfully, display words (but that's less of a surprise, since I didn't edit that function much), as could it still draw along the length (left/right) of a single LED strip (again, not a surprise; it worked before). *However*, drawing up and down (across LED strips) crashed the **while (true)** loop that runs inside the draw function, which was obviously quite a problem.

After isolating the y (up/down) direction statements, I was able to figure out that it was crashing when it wrapped around the top of the LEDs, but didn't get further since I had to pause for lunch.

<sup>(Approx 1.25 hrs)</sup>

Later, after dinner, I sat down and looked at it again, and (with the help of my dad), figured out that the crash was caused by the code trying to display lights on a -1 y value, which didn't exist, so I reordered the code so it clipped the y values *after* they were changed by the joystick, not before.

Once I had ensured that it worked, I re-implemented the x axis drawing, adding the same clipping precautions.

After, I added a function to change the color if you pressed down the joystick and moved it up or down so it was possible to draw in multiple colors.

This is what it looks like after a(n admittedly messy) drawing session:

<img src="Media/DrawnDisplayDec3.jpg" alt="The LED display after a doodle session" height="200">

I also added a delay so the led didn't go whizzing off, and instead drew at a more reasonable speed.

Lastly, I double checked that the displayWords() function still worked, which it did!

<img src="Media/LEDsDisplayingDinoRunDec3.jpg" alt="LEDs displaying DINO RUN!" height="200">

<br>

**Total time spent: 3.5 hrs**

---

### Dec 1 & 2

**And we begin!**

I have worked with the FastLED library and the WS2812B LED strips before, but not a ton recently. For the current project, a Dino Runner game (or as close as you can get with a 5x60 grid), I knew I wanted to start from some of the code I'd used before.

My dad and I (but mostly my dad) had made some code that displayed words on the LED array for a "Happy Haloween" sign, and I wanted words to introduce the game/start it.
Unfortunately, we didn't comment that code *at all*, so I spent a good chunk of time (1.5 hrs ish) working through and commenting how I thought something worked, and simplifying it where possible.

We also played around with a program (I think it was sample code from the FastLED library) that allowed you to draw on a single strip with a joystick's x axis and change the color with the y axis.
I thought it would be a good starting point to be able to minipulate the LEDs to draw, and then move to more complex mechanics later, so I edited the program so you could draw on a 2D space (the 5x60 array of LEDS as opposed to a single strip) with the joystick. I liked that before you could change the color as well as move it, so I coded the color to change if you pressed the joystick down and moved it up or down.

Whether or not any of my edits actually work has yet to be tested, so I'll probably work on testing next because I don't want to move too far ahead and then realize none of it works.

**Total time spent: 2 hrs**

