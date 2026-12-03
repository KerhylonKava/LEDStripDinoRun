# LED Strip Dino Run JOURNAL



</details>

# Contents
<details>
  <summary>Expand</summary>
  
  - [Dec 1 & 2](#dec-1--2)

</details>

# Dec 1 & 2

**And we begin!**

I have worked with the FastLED library and the WS2812B LED strips before, but not a ton recently. For the current project, a Dino Runner game (or as close as you can get with a 5x60 grid), I knew I wanted to start from some of the code I'd used before.

My dad and I (but mostly my dad) had made some code that displayed words on the LED array for a "Happy Haloween" sign, and I wanted words to introduce the game/start it.
Unfortunately, we didn't comment that code *at all*, so I spent a good chunk of time (1.5 hrs ish) working through and commenting how I thought something worked, and simplifying it where possible.

We also played around with a program (I think it was sample code from the FastLED library) that allowed you to draw on a single strip with a joystick's x axis and change the color with the y axis.
I thought it would be a good starting point to be able to minipulate the LEDs to draw, and then move to more complex mechanics later, so I edited the program so you could draw on a 2D space (the 5x60 array of LEDS as opposed to a single strip) with the joystick. I liked that before you could change the color as well as move it, so I coded the color to change if you pressed the joystick down and moved it up or down.

Whether or not any of my edits actually work has yet to be tested, so I'll probably work on testing next because I don't want to move too far ahead and then realize none of it works.

**Total time spent: 2 hrs**