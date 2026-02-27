# PinGPong - Research Report

## Project Overview

| Field | Value |
|-------|-------|
| **Project Name** | PinGPong v0.01 |
| **Author** | Simonas Kareiva (Molotov) |
| **Contact** | molotov@mp3.lt |
| **Creation Date** | December 22, 2000, 6:30 AM |
| **Language** | Turbo Pascal |
| **Type** | Retro 2D graphical game (Pong variant) |

This is a classic 2-player Pong game implementation written in Turbo Pascal, featuring keyboard controls, graphics rendering, and sound effects. It represents a nostalgic piece of early 2000s game development, demonstrating the use of legacy graphics and sound libraries in the DOS/early Windows era.

---

## Project Structure

The entire project consists of **a single source file**:

```
/home/simonas/git/pingpong/
└── pingpong.pas    (346 lines, ~9KB)
```

The project structure is minimal and monolithic, with all code contained in a single Pascal program file. There are no external libraries, configuration files, build scripts, or documentation files.

---

## Architecture & Design

### Overall Design Pattern

The program follows a **procedural architecture with a menu-driven state machine**:

1. **Entry Point:** `main program block` (lines 333-346)
2. **State Transitions:** Menu → Game Setup → Game Loop → Exit
3. **Rendering Model:** Direct frame-by-frame graphics manipulation
4. **Input Model:** Synchronous keyboard polling with blocking reads

### Key Architectural Components

**A. State Management (Flow Control)**
- `intro` - Opening sequence with animations
- `menu_main` - Main menu selection screen
- `menu_help` - Help/controls display
- `proc_game` - Player name and game speed configuration
- `game_cycle` - Main game loop
- `proc_exit` - Cleanup and termination

**B. Game Mechanics**
- `move_da_ball` - Ball physics, collision detection, and scoring (lines 35-104)
- `move_p1_up`, `move_p1_down` - Player 1 paddle controls (lines 106-124)
- `move_p2_up`, `move_p2_down` - Player 2 paddle controls (lines 126-144)

**C. User Interface**
- Text-based menu screens with bordered rectangles
- Flashing title animations
- Real-time score display
- Player name input

---

## File Structure Breakdown

**File:** `pingpong.pas`

| Section | Lines | Purpose |
|---------|-------|---------|
| Header/Metadata | 1-8 | Author info and version |
| Declarations | 9-18 | Uses clauses and global variables |
| Exit Handler | 20-31 | Cleanup and program termination |
| Ball Physics | 35-104 | Ball movement, collision detection, scoring |
| Player Controls | 106-144 | Paddle movement functions |
| Intro Animation | 145-186 | Opening sequence |
| Main Menu | 187-203 | Menu selection screen |
| Help Menu | 204-220 | Controls documentation |
| Game Setup | 221-276 | Player names and speed configuration |
| Game Loop | 277-329 | Main game cycle with input handling |
| Entry Point | 333-346 | Program initialization and startup |

---

## Dependencies & Configuration

### Library Dependencies

```pascal
uses Crt, ptcgraph;
```

| Library | Purpose |
|---------|---------|
| **Crt** | Turbo Pascal's console I/O library (screen clearing, cursor control) |
| **ptcgraph** | Portland Graphics library (DOS graphics operations) |

### Key Graphics Functions Used

| Function | Purpose |
|----------|---------|
| `InitGraph(Gd, Gm, ' ')` | Initialize graphics mode |
| `GetMaxX`, `GetMaxY` | Get screen dimensions |
| `SetColor()` | Set drawing color |
| `rectangle()` | Draw filled rectangles |
| `line()` | Draw lines |
| `OutTextXY()` | Draw text at coordinates |
| `ClearDevice()`, `ClrScr()` | Clear screen |

### Audio Functions

| Function | Purpose |
|----------|---------|
| `Sound(frequency)` | Play sound at given frequency |
| `Nosound` | Stop sound |
| `Delay(milliseconds)` | Pause execution |

### Global State Variables (Lines 11-18)

```pascal
tcolor: word;                          // Current color for drawing
ch1: char;                             // Last keyboard input
dir: byte;                             // Random direction selector
Gd, Gm, Mx, My: integer;              // Graphics driver/mode, max screen coords
GSpre, GameSpeed: integer;             // Speed settings
code, i, j, x1, x2, y1, y2: integer;  // Loop counters and coordinates
Pscore1, Pscore2: integer;             // Player scores
rx, ry, dirX, dirY, m, n: integer;    // Ball position and direction
continue, CC, Sp: boolean;             // State flags
PName1, PName2, pscore1s, pscore2s: string; // Player names and score strings
```

---

## Execution Flow

### Startup Sequence (Lines 333-346)

```
1. Detect graphics mode
2. Clear screen
3. Initialize graphics (auto-detect mode)
4. Get screen dimensions
5. Initialize color flag to true
6. Delay 5 seconds
7. Call intro()           <- Entry into game
8. Call menu_main()       <- Menu loop
```

### Complete Execution Flow

```
Program Start
    |
[Graphics Init]
    |
intro() ----------------------> Shows opening animation
    |
menu_main() ------------------> Main menu loop (repeats until exit)
    |---> [Key='H'] --> menu_help() --> Returns to menu_main
    |---> [Key='ESC'] --> proc_exit() --> Program terminates
    |---> [Other Key] --> proc_game()
            |
        proc_game() ----------> Player setup sequence
            |---> Input Player 1 name
            |---> Input Player 2 name
            |---> Input Game speed (1-9)
            |---> game_cycle()
                    |
                game_cycle() --> Main game loop (repeats until ESC)
                    |---> move_da_ball()     [Ball physics & collisions]
                    |---> Keyboard input     [Player paddle controls]
                    |---> Sound effects      [Collision sounds]
                            |
                        [ESC pressed]
                            |
                        Returns to menu_main()
                            |
                [Eventually: proc_exit()]
                    |
            Program Termination
```

---

## Component Interactions in Detail

### Ball Physics Engine (`move_da_ball`, lines 35-104)

The ball movement uses a **dual-counter system** for independent X and Y velocity control:

```pascal
m, n: integer;           // Movement counters for X and Y
GameSpeed: integer;      // Controls velocity (range: 10-200)
dirX, dirY: integer;     // Direction multipliers (-1 or 1)
rx, ry: integer;         // Ball position
```

**Ball Movement Algorithm:**

1. Erase ball (draw black rectangle)
2. Check boundary collisions:
   - Right boundary → Bounce (dirX = -1), play 1000 Hz sound
   - Left boundary → Bounce (dirX = 1), play 1000 Hz sound
   - Top boundary → Bounce (dirY = -1), play 1000 Hz sound
   - Bottom boundary → Bounce (dirY = 1), play 1000 Hz sound

3. **Paddle Collision Detection** (2 paddles, each 25 pixels wide, 100 pixels tall):
   - **Player 1 Paddle** (left side, x=10-35):
     - Miss → Inc Player 2 score, restart game
     - Hit → Bounce (dirX = 1), play 440 Hz sound

   - **Player 2 Paddle** (right side, x=Mx-35 to Mx-10):
     - Miss → Inc Player 1 score, restart game
     - Hit → Bounce (dirX = -1), play 440 Hz sound

4. **Velocity Application:**

```pascal
inc(m);
if m > 200-GameSpeed then begin
   inc(rx, dirX);   // Update X position
   m := 1;
end;
inc(n);
if n > 200-GameSpeed then begin
   inc(ry, dirY);   // Update Y position
   n := 1;
end;
```

The `200-GameSpeed` threshold creates **speed control**: higher GameSpeed means lower threshold, so ball moves faster. Valid range: GameSpeed 10-200 (thresholds: 190 down to 0).

### Player Control System (Lines 106-144)

**Player 1 Controls** (Left paddle):
| Key | Action | Function |
|-----|--------|----------|
| A | Move Up | `move_p1_up()` → Decrement Y by GameSpeed/5 |
| Z | Move Down | `move_p1_down()` → Increment Y by GameSpeed/5 |

**Player 2 Controls** (Right paddle):
| Key | Action | Function |
|-----|--------|----------|
| K | Move Up | `move_p2_up()` → Decrement Y by GameSpeed/5 |
| M | Move Down | `move_p2_down()` → Increment Y by GameSpeed/5 |

**Movement Algorithm:**
1. Erase paddle (black rectangle)
2. Move Y coordinate
3. Apply boundary constraints (Y must stay between 60 and My-110)
4. Redraw paddle (yellow rectangle)

### Menu System (Lines 187-329)

State machine with three menu screens:

**menu_main()** (lines 187-203)
- Resets scores to 0
- Displays three options: ANY KEY → Start game, 'H' → Help menu, ESC → Exit

**menu_help()** (lines 204-220)
- Displays control mapping
- Shows author information
- Returns to menu_main()

**proc_game()** (lines 221-276)
- Input Player 1 name
- Input Player 2 name
- Input game speed (1-9, default 180 if just pressed Enter)
- Calls game_cycle()

### Main Game Loop (`game_cycle`, lines 277-329)

```pascal
repeat
    move_da_ball;           // Update ball physics
    if keypressed then      // Check for input
        ch1 := Readkey;
    case Upcase(ch1) of
        'A': move_p1_up;
        'Z': move_p1_down;
        'K': move_p2_up;
        'M': move_p2_down;
        '+': increase speed (if < 200);
        '-': decrease speed (if > 10);
        'P': pause (wait for another key);
    end;
until ch1 = #27;            // Exit on ESC
```

---

## Interesting Implementation Details & Patterns

### Double-Buffering Simulation

The program achieves flicker-free animation by:
1. Erasing the ball (drawing black rectangle)
2. Computing new position
3. Redrawing ball (drawing red rectangle)

This is performed every frame in `move_da_ball()`.

### Frame Rate Control

The dual-counter system (`m` and `n`) provides independent X and Y movement timing:
```pascal
m > 200-GameSpeed   // X-axis threshold
n > 200-GameSpeed   // Y-axis threshold
```
This ensures the ball doesn't always move on the same axis simultaneously.

### Collision Detection Strategy

Uses **axis-aligned bounding box (AABB)** collision detection:

```pascal
// Player 1 paddle collision (x=10-35, y=y1 to y1+100)
if (rx-11<=35) and (ry+10>y1) and (ry-10<(y1+100)) then
    dirX:=1;  // Hit

// Miss condition (same x-range but y outside paddle)
if (rx-11<=35) and (((ry+10<y1) or (ry-10 > (y1+100)))) then
    inc(pscore2);  // Player 2 scores
```

**Ball hitbox:** 20x20 pixels (rx+-10, ry+-10)
**Paddle dimensions:** 25 pixels wide (x range), 100 pixels tall (y range)

### Sound Design

| Frequency | Duration | Event |
|-----------|----------|-------|
| 1000 Hz | 10ms | Wall bounce |
| 440 Hz | 10ms | Paddle hit |
| 50 Hz | 1000ms | Point scored (low frequency "error" sound) |

### Graphics Coordinate System

- Origin (0,0) at top-left
- X increases rightward
- Y increases downward
- Screen boundaries stored in `Mx`, `My`
- Play area: 50 pixels from top (line 283)

### Randomization

Used for initial ball direction:
```pascal
Randomize;  // Seed with time
dir := Random(2);
if dir = 0 then dirX := 1 else dirX := -1;  // 50/50 direction
```

### String Handling

Player names and scores use Pascal string types:
```pascal
str(pscore1, pscore1s);  // Convert integer to string
PName1 := copy(PName1, 1, length(PName1)-1);  // Remove last character
```

### Input Handling

Non-blocking input with explicit key checking:
```pascal
if keypressed then
    ch1 := Readkey;
```
Allows game to continue even without input.

---

## Configuration & Gameplay Parameters

### Game Speed Settings

| Parameter | Value |
|-----------|-------|
| Input range | 1-9 (1-digit integer) |
| Default (if Enter pressed) | 180 |
| Conversion formula | `GSpre * 20` (1→20, 2→40, ..., 9→180) |
| Applied as | `200 - GameSpeed` (threshold for movement) |
| Runtime adjustment | +/- 10 increments, range 10-200 |

### Game Boundaries

| Element | Position |
|---------|----------|
| Left paddle | x = 10-35 pixels from left |
| Right paddle | x = Mx-35 to Mx-10 pixels from right |
| Paddle Y range | y = 60 to My-110 (leaves margins) |
| Ball zone | y = 50 onwards (below scoreboard) |

### Scoring System

- First to score wins point (no maximum score enforced)
- Score resets on new game via menu
- Score persists during same session until ESC or menu return

---

## Code Quality Assessment

### Strengths

- Clean procedural structure with clear separation of concerns
- Effective use of graphics library for 2D rendering
- Simple yet functional collision detection
- Good use of sound feedback for gameplay events
- Compact single-file implementation

### Weaknesses & Bugs

1. **Line 302 Bug:** Y direction initialization typo - always sets dirX instead of dirY
   ```pascal
   if dir = 0 then dirY:=1 else dirX:=-1;  // BUG: Should be dirY:=-1
   ```

2. **No validation:** Player names not limited in length (could overflow)

3. **Hard-coded coordinates:** Screen layout deeply embedded in code

4. **No configuration file:** All parameters hardcoded

5. **Memory leaks potential:** No explicit cleanup of graphics memory

6. **Race condition risk:** If score incremented during ball update, game_cycle restarts abruptly via recursion

### Retro Design Patterns

- DOS-era graphics using ptcgraph library
- Turbo Pascal syntax (early 1990s Pascal variant)
- Direct graphics memory manipulation
- CPU-intensive real-time rendering loop
- Synchronous keyboard input

---

## Build & Runtime Requirements

### Compilation

| Requirement | Value |
|-------------|-------|
| Compiler | Turbo Pascal 7.0 or compatible |
| Command | `tpc pingpong.pas` or IDE compilation |

### Runtime Requirements

- DOS or DOS-compatible environment (Windows 98/ME with DOS support, DOSBox, etc.)
- VGA graphics card (or compatible)
- Graphics driver/mode detection (auto)
- 64KB+ free RAM
- Sound card (optional, for audio)

### Dependencies

- CRT unit (standard Turbo Pascal library)
- PTCGRAPH unit (must be present in library path)

---

## Summary

**PinGPong** is a nostalgic implementation of the classic Pong game, created in December 2000 using Turbo Pascal. It demonstrates fundamental game programming concepts: graphics rendering, collision detection, player input handling, and state management. The entire game logic fits in a single 346-line Pascal file with no external configuration or documentation.

### Features

- 2-player competitive gameplay
- Keyboard controls (A/Z for P1, K/M for P2)
- Adjustable game speed (10-200 range)
- Sound effects for game events
- Persistent score tracking
- Simple but effective menu system
- Real-time graphics rendering with collision physics

### Historical Context

This project represents typical hobbyist game development in the early 2000s, when DOS-based Pascal was still popular for educational and personal projects. The use of ptcgraph (a graphics library) and Crt (console I/O) demonstrates the transition period between DOS gaming and Windows-based development.

---

## Related Documentation

For an in-depth analysis of the graphics library and all drawing procedures used in PinGPong, see:

**[Graphics Library Research](graphics.md)** - Comprehensive documentation covering:
- PTCPas and ptcgraph architecture
- All 76+ graphics procedures and functions
- Color system and palette management
- Text rendering system
- Internal framebuffer implementation
- Performance considerations

---

*Research completed: February 2026*
