# snakeGame
A Snake Game built entirely in C, featuring structures, pointers, dynamic memory allocation, 2D arrays, and file handling. With multiple difficulty levels, collision detection, scoring, and saved high scores.

https://github.com/user-attachments/assets/b8b18071-f9fb-48ae-9214-4de6572c3a47

## Libraries Used


| Library | Use In Game |
|---|---|
| `stdlib.h` | Used for dynamic memory allocation with `malloc()`, `realloc()`, and `free()`. Also used for random food placement with `rand()` and `srand()`. |
| `time.h` | Used with `time(NULL)` to seed the random number generator, ensuring different food positions across game sessions. |
| `conio.h` | Used with `_kbhit()` and `_getch()` to detect and read keyboard inputs instantly without waiting for the Enter key. |
| `windows.h` | Used for controlling the console interface through `Sleep()`, cursor positioning, text colours, and hiding the blinking cursor. |

## Platform Compatibility

Built using `conio.h` and `windows.h`,Windows-specific headers.So, it can only run in a Windows console environment using a compiler such as GCC (MinGW).

## 🤔 Wait... Snake Game? Isn't That a Little Too Common?

Well, yeah! Snake Game is probably one of the most common beginner programming projects out there.
It doesn't solve a groundbreaking problem, introduce revolutionary features, or reinvent the wheel.
**So why build it?**
Because sometimes, the goal isn't to build something new. It's to understand how things work under the hood.
This project was a great opportunity to explore C beyond basic syntax and actually put some of its powerful concepts into practice, from pointers and dynamic memory allocation to structures and file handling.

Instead of just learning these concepts individually, I got to see how they work together in a real, playable application.

And trust me, there's more happening behind this little snake than meets the eye!

## 🧠 Cool Stuff Happening Behind the Scenes

This isn't just a snake moving around a screen. There's a lot happening under the hood!

### 🐍 1. A Snake That Never Stops Growing
- The snake's body is stored in a dynamically allocated array of `Point` structures.
- Starts with memory for 8 segments.
- Once the allocated space is full, `realloc()` doubles its capacity: `8 → 16 → 32 → 64 → ...`
- No need to predict how long the snake will become. It grows as the game progresses!

### 🧹 2. Memory Management: No Unnecessary Baggage
- `malloc()` allocates memory when needed.
- `realloc()` expands existing memory when the snake grows.
- `free()` releases memory when the game ends.
- NULL checks help handle memory allocation failures safely.

We use memory when we need it and clean up when we're done. Simple!

### 💥 3. Smart Collision Detection
The snake has rules, and breaking them means GAME OVER!
- Detects collisions with walls and its own body.
- Uses `isOnSnake()` to check whether a position is occupied.
- Here's a clever little detail: when the snake isn't eating, its tail is excluded from collision checking because it moves away during that update.
- This allows the snake to follow its own tail without accidentally ending the game.

### 🎮 4. Smooth Gameplay, Less Screen Flickering
Nobody likes a constantly flashing screen!
- Instead of clearing the console every frame, the cursor jumps back to `(0,0)`.
- The new frame overwrites the previous one.
- The blinking cursor is hidden for a cleaner look.

A small trick that makes a noticeable difference!

### 🏆 5. Your High Score Actually Remembers You
Your achievements deserve to survive beyond one gaming session!
- Loads your previous record from `highscore.txt`.
- Saves a new high score automatically.
- Your best score stays even after closing the game.

Come back tomorrow and try beating your own record!

### ↩️ 6. No Unfair 180° Turns!
Imagine moving right and suddenly turning left. That's a quick trip into your own body!
- Maintains two direction variables: `dir` and `nextDir`.
- Prevents immediate reverse movements.
- Even rapid key presses cannot bypass the direction restriction.

### ⚡ 7. The Longer You Survive, The Harder It Gets
Think you can handle the speed?
- Choose between Easy, Medium, and Hard.
- Every time you eat food, the snake gets faster.
- Speed is limited by a minimum delay of 40 milliseconds.
- Vertical movement gets a timing adjustment to compensate for console character proportions.

## 🚀 What's Next? A Hardware Twist!

Being an ECE student, why should I let this snake live only inside a Windows console?

I'd love to bring it to life using an **Arduino Mega**, with a MAX7219 LED Matrix/LCD display, physical buttons or a joystick, and a buzzer for sound effects.

The idea is to explore microcontrollers, hardware interfacing, and Arduino libraries while converting a simple C game into a real, standalone gaming device.

🐍 Happy gaming-Happy learning 🐍

Take care, don't bump into your own tail!


