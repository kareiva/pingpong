# PinGPong Graphics Library Research

## Overview

This document provides an in-depth analysis of the graphics library and procedures used in PinGPong, covering the ptcgraph unit, its architecture, and how every graphics function is implemented and utilized.

---

## Table of Contents

1. [Library Architecture](#library-architecture)
2. [PTCPas Foundation](#ptcpas-foundation)
3. [Initialization System](#initialization-system)
4. [Color System](#color-system)
5. [Drawing Primitives](#drawing-primitives)
6. [Text Rendering System](#text-rendering-system)
7. [Screen Management](#screen-management)
8. [Usage Analysis in PinGPong](#usage-analysis-in-pingpong)
9. [Internal Implementation Details](#internal-implementation-details)
10. [Performance Considerations](#performance-considerations)

---

## Library Architecture

### The ptcgraph Unit

ptcgraph is a BGI (Borland Graphics Interface) compatible graphics unit built on top of PTCPas. It provides backward compatibility with Turbo Pascal 7's graph unit while running on modern systems.

```pascal
uses Crt, ptcgraph;
```

### Library Stack

```
+---------------------------+
|      Application          |  (pingpong.pas)
+---------------------------+
|       ptcgraph            |  BGI-compatible API
+---------------------------+
|        PTCPas             |  Portable framebuffer library
+---------------------------+
|   Platform Backend        |  DirectX / X11 / VBE
+---------------------------+
|    Operating System       |  Windows / Linux / DOS
+---------------------------+
```

### Key Characteristics

| Feature | Description |
|---------|-------------|
| **Compatibility** | ~100% compatible with Turbo Pascal 7 graph unit |
| **Performance** | Significantly faster than traditional graph unit on Windows |
| **Color Modes** | Supports 16-color (EGA/VGA) through 64K color modes |
| **Platforms** | Windows 95+, Linux (X11), FreeBSD, DOS |
| **License** | Modified LGPL (allows static linking) |

---

## PTCPas Foundation

### What is PTCPas?

PTCPas (Portable TinY C Pascal) is a free, portable framebuffer library written in Free Pascal. It provides:

- **Low-level framebuffer access** - Direct memory manipulation for pixels
- **Cross-platform abstraction** - Unified API across operating systems
- **Multiple backends** - DirectX, X11, VBE1.2+, fakemodes

### Rendering Backends

| Backend | Platform | Description |
|---------|----------|-------------|
| **DirectX** | Windows | Hardware-accelerated, primary Windows backend |
| **X11** | Linux/BSD | Uses libX11, no svgalib required |
| **VBE1.2+** | DOS | VESA BIOS Extensions for real-mode DOS |
| **Fakemodes** | All | Software emulation fallback |

### Framebuffer Access Pattern

The system uses a locking mechanism for thread-safe operations:

```pascal
// Pseudo-code for framebuffer access
ptc_surface_lock();           // Lock framebuffer
pixel_ptr := GetFramebuffer;  // Get memory pointer
// Direct pixel manipulation: pixel_ptr[x + y*width] := color;
ptc_surface_unlock();         // Release framebuffer
```

Memory addressing formula:
```
pixel_address = x + y * PTCWidth
```

---

## Initialization System

### InitGraph Procedure

**Declaration:**
```pascal
procedure InitGraph(
  var GraphDriver: SmallInt;
  var GraphMode: SmallInt;
  const PathToDriver: string
);
```

**Parameters:**

| Parameter | Type | Description |
|-----------|------|-------------|
| `GraphDriver` | SmallInt | Graphics driver (0 = auto-detect) |
| `GraphMode` | SmallInt | Graphics mode (0 = auto-detect) |
| `PathToDriver` | string | Path to BGI fonts (can be empty) |

**Usage in PinGPong:**
```pascal
Gd := Detect;    // Auto-detect driver
Gm := Detect;    // Auto-detect mode
InitGraph(Gd, Gm, ' ');  // Initialize with auto-detection
```

### Driver Constants

| Constant | Value | Description |
|----------|-------|-------------|
| `Detect` | 0 | Auto-detect highest resolution/colors |
| `D1bit` | 11 | 1-bit (monochrome) |
| `D4bit` | 12 | 4-bit (16 colors) |
| `D8bit` | 13 | 8-bit (256 colors) |
| `D15bit` | 17 | 15-bit (32K colors) |
| `D16bit` | 18 | 16-bit (64K colors) |
| `D24bit` | 19 | 24-bit (16M colors) |

### Mode Constants

| Constant | Value | Resolution |
|----------|-------|------------|
| `detectMode` | 30000 | Auto-detect |
| `m320x200` | 30001 | 320x200 |
| `m640x480` | 30002 | 640x480 |
| `m800x600` | 30003 | 800x600 |
| `m1024x768` | 30004 | 1024x768 |
| `m1280x1024` | 30005 | 1280x1024 |
| `m2048x1536` | 30015 | 2048x1536 |

### Internal Mode Initialization

ptcgraph uses specialized initialization procedures based on color depth:

| Procedure | Color Depth | Palette Entries |
|-----------|-------------|-----------------|
| `ptc_InitMode16` | 4-bit | 16 colors (EGA palette) |
| `ptc_InitMode256` | 8-bit | 256 colors (VGA palette) |
| `ptc_InitMode32k` | 15-bit | 32,768 colors |
| `ptc_InitMode64k` | 16-bit | 65,536 colors |

### CloseGraph Procedure

**Declaration:**
```pascal
procedure CloseGraph;
```

**Purpose:** Terminates the graphical system and restores the previous screen mode.

**Usage in PinGPong:**
```pascal
CloseGraph;  // Called in proc_exit before program termination
```

---

## Color System

### Color Constants

The graph unit provides 16 standard colors compatible with EGA/VGA:

| Constant | Value | RGB Approximation |
|----------|-------|-------------------|
| `Black` | 0 | #000000 |
| `Blue` | 1 | #0000AA |
| `Green` | 2 | #00AA00 |
| `Cyan` | 3 | #00AAAA |
| `Red` | 4 | #AA0000 |
| `Magenta` | 5 | #AA00AA |
| `Brown` | 6 | #AA5500 |
| `LightGray` | 7 | #AAAAAA |
| `DarkGray` | 8 | #555555 |
| `LightBlue` | 9 | #5555FF |
| `LightGreen` | 10 | #55FF55 |
| `LightCyan` | 11 | #55FFFF |
| `LightRed` | 12 | #FF5555 |
| `LightMagenta` | 13 | #FF55FF |
| `Yellow` | 14 | #FFFF55 |
| `White` | 15 | #FFFFFF |

### EGA Palette Constants

Prefixed versions for explicit EGA compatibility:
- `EGABlack`, `EGABlue`, `EGAGreen`, `EGACyan`
- `EGARed`, `EGAMagenta`, `EGABrown`, `EGALightGray`
- `EGADarkGray`, `EGALightBlue`, `EGALightGreen`, `EGALightCyan`
- `EGALightRed`, `EGALightMagenta`, `EGAYellow`, `EGAWhite`

### SetColor Procedure

**Declaration:**
```pascal
procedure SetColor(Color: ColorType);
```

**Purpose:** Sets the foreground drawing color for all subsequent drawing operations.

**Usage in PinGPong:**
```pascal
SetColor(Black);   // For erasing (background color)
SetColor(Red);     // Ball color
SetColor(Yellow);  // Paddle and menu border color
SetColor(Blue);    // Player 2 name color
SetColor(Brown);   // Alternating title color
SetColor(White);   // Game speed input text
```

### Internal Color Implementation

ptcgraph maintains a `ColorMask` variable to constrain colors to valid palette ranges:

```pascal
// Prevent color overflow in indexed modes
current_color := requested_color AND ColorMask;
```

### Palette Management

Two palette structures are maintained internally:

| Structure | Size | Purpose |
|-----------|------|---------|
| `TEGAPalette` | 16 entries | Standard 16-color modes |
| `TVGAPalette` | 256 × 3 entries | 256-color VGA modes |

**DAC Conversion:**
6-bit DAC values are expanded to 8-bit using bit shifting:
```pascal
color_8bit := dac_6bit shl 2;  // VGA6to8 conversion
```

---

## Drawing Primitives

### Rectangle Procedure

**Declaration:**
```pascal
procedure Rectangle(x1, y1, x2, y2: SmallInt);
```

**Purpose:** Draws a rectangle outline using the current color and line style.

**Parameters:**

| Parameter | Description |
|-----------|-------------|
| `x1, y1` | Top-left corner coordinates |
| `x2, y2` | Bottom-right corner coordinates |

**Important Note:** This draws an **outline only**, not a filled rectangle. For filled rectangles, use `Bar`.

**Usage in PinGPong:**
```pascal
// Ball drawing (20x20 pixel square)
rectangle(rx-10, ry-10, rx+10, ry+10);

// Paddle drawing (25x100 pixel rectangle)
rectangle(10, y1, 35, y1+100);        // Player 1 paddle
rectangle(Mx-35, y2, Mx-10, y2+100);  // Player 2 paddle

// Menu borders (double border effect)
rectangle((Mx div 4), (My div 4), 3*(Mx div 4)-1, 3*(My div 4)-1);
rectangle((Mx div 4)+2, (My div 4)+2, 3*(Mx div 4)-3, 3*(My div 4)-3);
```

### Line Procedure

**Declaration:**
```pascal
procedure Line(x1, y1, x2, y2: SmallInt);
```

**Purpose:** Draws a line from (x1,y1) to (x2,y2) using the current color and line style.

**Post-condition:** The current position (CP) is moved to (x2, y2).

**Usage in PinGPong:**
```pascal
// Game area separator lines
line(0, 50, Mx, 50);           // Horizontal line below scoreboard
line(Mx div 2, 0, Mx div 2, 50);  // Vertical center divider
```

### Line Style Constants

| Constant | Value | Description |
|----------|-------|-------------|
| `SolidLn` | 0 | Solid line (default) |
| `DottedLn` | 1 | Dotted line |
| `CenterLn` | 2 | Center line |
| `DashedLn` | 3 | Dashed line |
| `UserBitLn` | 4 | User-defined pattern |

### Line Width Constants

| Constant | Value | Description |
|----------|-------|-------------|
| `NormWidth` | 1 | Normal width (1 pixel) |
| `ThickWidth` | 3 | Thick width (3 pixels) |

### Related Drawing Functions

| Function | Description |
|----------|-------------|
| `Bar(x1,y1,x2,y2)` | Filled rectangle |
| `Bar3D(x1,y1,x2,y2,depth,top)` | 3D filled rectangle |
| `Arc(x,y,start,end,radius)` | Circular arc |
| `Circle(x,y,radius)` | Circle outline |
| `Ellipse(x,y,start,end,xrad,yrad)` | Ellipse outline |
| `FillEllipse(x,y,xrad,yrad)` | Filled ellipse |
| `FloodFill(x,y,border)` | Flood fill area |
| `DrawPoly(numpoints,points)` | Polygon outline |
| `FillPoly(numpoints,points)` | Filled polygon |

---

## Text Rendering System

### OutTextXY Procedure

**Declaration:**
```pascal
procedure OutTextXY(x, y: SmallInt; TextString: string);
```

**Purpose:** Writes text at specified coordinates using the current font, direction, and size.

**Parameters:**

| Parameter | Description |
|-----------|-------------|
| `x` | Horizontal position |
| `y` | Vertical position |
| `TextString` | Text to display |

**Post-condition:** Current position moves to end of rendered text.

**Usage in PinGPong:**
```pascal
// Title screen
OutTextXY((Mx div 4) + (My div 4) - 25, (My div 2)-10, 'PinGPonG');
OutTextXY((Mx div 4) + (My div 4), (My div 2)+12, 'by Molotov');

// Menu items
OutTextXY((Mx div 2) - 110, My div 3, 'Play 1 vs 1       [ANY KEY]');

// Score display
OutTextXY(10, 10, PName1);
OutTextXY((Mx div 2)-50, 10, Pscore1s);
```

### OutText Procedure

**Declaration:**
```pascal
procedure OutText(TextString: string);
```

**Purpose:** Writes text at the **current position** (CP).

**Usage in PinGPong:**
```pascal
// Player name input (character by character)
outtext(ch1);
```

### SetTextStyle Procedure

**Declaration:**
```pascal
procedure SetTextStyle(Font, Direction, CharSize: Word);
```

**Purpose:** Controls the style of text rendering.

**Parameters:**

| Parameter | Description |
|-----------|-------------|
| `Font` | Font selection constant |
| `Direction` | Text direction |
| `CharSize` | Character size multiplier |

**Usage in PinGPong:**
```pascal
// Large title text
SetTextStyle(DefaultFont, HorizDir, 2);

// Normal menu text
SetTextStyle(DefaultFont, HorizDir, 1);
```

### Font Constants

| Constant | Value | Description |
|----------|-------|-------------|
| `DefaultFont` | 0 | 8x8 bitmap font |
| `TriplexFont` | 1 | Stroked triplex font |
| `SmallFont` | 2 | Small stroked font |
| `SansSerifFont` | 3 | Sans-serif stroked font |
| `GothicFont` | 4 | Gothic stroked font |
| `ScriptFont` | 5 | Script stroked font |
| `SimpleFont` | 6 | Simple stroked font |
| `TSCRFont` | 7 | Terminal screen font |
| `LCOMFont` | 8 | LCD-style font |
| `EuroFont` | 9 | European characters |
| `BoldFont` | 10 | Bold stroked font |

### Direction Constants

| Constant | Value | Description |
|----------|-------|-------------|
| `HorizDir` | 0 | Horizontal (left to right) |
| `VertDir` | 1 | Vertical (bottom to top) |

### Character Size

- `CharSize = 0`: Uses default size
- `CharSize = 1`: Normal size (8x8 for DefaultFont)
- `CharSize = 2`: Double size (16x16 for DefaultFont)
- `CharSize = n`: n× multiplication factor

### Text Justification

**SetTextJustify(Horiz, Vert: Word)**

| Horizontal | Value | Vertical | Value |
|------------|-------|----------|-------|
| `LeftText` | 0 | `BottomText` | 0 |
| `CenterText` | 1 | `CenterText` | 1 |
| `RightText` | 2 | `TopText` | 2 |

### MoveTo Procedure

**Declaration:**
```pascal
procedure MoveTo(x, y: SmallInt);
```

**Purpose:** Moves the current position (CP) to specified coordinates without drawing.

**Usage in PinGPong:**
```pascal
// Position cursor for player name input
moveto((Mx div 4) + 10, (My div 2)-10);
```

---

## Screen Management

### GetMaxX and GetMaxY Functions

**Declaration:**
```pascal
function GetMaxX: SmallInt;
function GetMaxY: SmallInt;
```

**Purpose:** Return the maximum screen coordinates.

**Important:** These return the **maximum valid coordinate**, not the resolution. For a 640x480 screen:
- `GetMaxX` returns 639
- `GetMaxY` returns 479

**Usage in PinGPong:**
```pascal
Mx := GetMaxX;  // Store maximum X coordinate
My := GetMaxY;  // Store maximum Y coordinate

// Used throughout for relative positioning
rectangle(0, 0, Mx, My);           // Full screen border
rx := Mx div 2;                     // Center ball horizontally
ry := My div 2;                     // Center ball vertically
```

### ClearDevice Procedure

**Declaration:**
```pascal
procedure ClearDevice;
```

**Purpose:** Clears the entire screen using the current background color and resets CP to (0,0).

**Usage in PinGPong:**
```pascal
ClearDevice;  // Called at start of each menu/game screen
```

### Related Screen Functions

| Function | Description |
|----------|-------------|
| `ClearViewPort` | Clears only the current viewport |
| `SetBkColor(color)` | Sets background color |
| `GetBkColor` | Returns current background color |
| `SetViewPort(x1,y1,x2,y2,clip)` | Defines drawing viewport |
| `GetViewSettings(var info)` | Returns viewport info |

---

## Usage Analysis in PinGPong

### Graphics Functions Used

| Function | Count | Purpose |
|----------|-------|---------|
| `rectangle` | 23 | Ball, paddles, menu borders |
| `SetColor` | 22 | Color changes |
| `OutTextXY` | 14 | Menu text, labels |
| `SetTextStyle` | 10 | Font size changes |
| `line` | 2 | Game area separators |
| `ClearDevice` | 6 | Screen clearing |
| `InitGraph` | 1 | Initialization |
| `CloseGraph` | 2 | Cleanup |
| `GetMaxX` | 3 | Screen bounds |
| `GetMaxY` | 3 | Screen bounds |
| `MoveTo` | 3 | Cursor positioning |
| `OutText` | 3 | Character-by-character input |

### Color Usage Pattern

| Color | Usage |
|-------|-------|
| `Black` | Erasing (ball, paddles) - pseudo-transparency |
| `Yellow` | Paddles, menu borders, author credit |
| `Red` | Ball, Player 1 name, alternating title |
| `Blue` | Player 2 name |
| `Brown` | Alternating title color |
| `White` | Game speed input |

### Animation Technique

PinGPong uses **erase-and-redraw** animation:

```pascal
// Erase old position
SetColor(Black);
rectangle(rx-10, ry-10, rx+10, ry+10);

// Calculate new position
inc(rx, dirX);
inc(ry, dirY);

// Draw at new position
SetColor(Red);
rectangle(rx-10, ry-10, rx+10, ry+10);
```

This technique works because:
1. Drawing with `Black` effectively erases (matches background)
2. No explicit double-buffering needed
3. Fast enough for simple animation

### Coordinate System

```
(0,0) ─────────────────────────► X (GetMaxX)
  │
  │   ┌─────────────────────┐
  │   │   SCOREBOARD (0-50) │
  │   ├─────────────────────┤
  │   │                     │
  │   │    PLAY AREA        │
  │   │    (50 - GetMaxY)   │
  │   │                     │
  │   └─────────────────────┘
  ▼
  Y (GetMaxY)
```

---

## Internal Implementation Details

### Pixel Rendering (8-bit modes)

```pascal
procedure ptc_DirectPixelProc_8bpp(x, y: SmallInt);
var
  pixels: PByte;
begin
  ptc_surface_lock();
  pixels := GetFramebuffer;

  case CurrentWriteMode of
    NormalPut, CopyPut:
      pixels[x + y*PTCWidth] := CurrentColor;
    XORPut:
      pixels[x + y*PTCWidth] := pixels[x + y*PTCWidth] XOR CurrentColor;
    OrPut:
      pixels[x + y*PTCWidth] := pixels[x + y*PTCWidth] OR CurrentColor;
    AndPut:
      pixels[x + y*PTCWidth] := pixels[x + y*PTCWidth] AND CurrentColor;
    NotPut:
      pixels[x + y*PTCWidth] := NOT CurrentColor;
  end;

  ptc_surface_unlock();
end;
```

### Pixel Rendering (16-bit modes)

```pascal
procedure ptc_DirectPixelProc_16bpp(x, y: SmallInt);
var
  pixels: PWord;
begin
  ptc_surface_lock();
  pixels := PWord(GetFramebuffer);
  pixels[x + y*PTCWidth] := CurrentColor;
  ptc_surface_unlock();
end;
```

### Horizontal Line Optimization

```pascal
procedure ptc_HLineProc_8bpp(x1, x2, y: SmallInt);
var
  pixels: PByte;
  i: Integer;
begin
  if LineClipped(x1, x2, y) then Exit;

  ptc_surface_lock();
  pixels := GetFramebuffer;

  for i := x1 to x2 do
    pixels[i + y*PTCWidth] := CurrentColor;

  ptc_surface_unlock();
end;
```

### Write Mode Constants

| Constant | Value | Operation |
|----------|-------|-----------|
| `CopyPut` | 0 | Direct copy (default) |
| `XORPut` | 1 | XOR with existing |
| `OrPut` | 2 | OR with existing |
| `AndPut` | 3 | AND with existing |
| `NotPut` | 4 | NOT of color |
| `NormalPut` | 0 | Same as CopyPut |

---

## Performance Considerations

### Why ptcgraph is Fast

1. **Direct framebuffer access** - No intermediate abstraction layers
2. **Optimized line procedures** - Separate horizontal/vertical implementations
3. **Surface locking** - Minimizes synchronization overhead
4. **Native backend** - Uses DirectX/X11 directly

### Performance Tips

| Technique | Benefit |
|-----------|---------|
| Minimize SetColor calls | Reduces state changes |
| Use horizontal/vertical lines | Faster than arbitrary lines |
| Batch similar operations | Better cache utilization |
| Avoid FloodFill in loops | Computationally expensive |

### Comparison with Original Graph Unit

| Aspect | graph | ptcgraph |
|--------|-------|----------|
| Speed (Windows) | Slower | Significantly faster |
| Compatibility | Original | ~100% compatible |
| Modern OS support | Limited | Full support |
| High resolutions | Limited to 1280x1024 | Up to 2048x1536+ |

---

## Complete Function Reference

### Initialization & Cleanup

| Function | Description |
|----------|-------------|
| `InitGraph(driver, mode, path)` | Initialize graphics system |
| `CloseGraph` | Shutdown graphics system |
| `DetectGraph(var driver, mode)` | Detect graphics hardware |
| `SetGraphMode(mode)` | Change graphics mode |
| `GetGraphMode` | Get current mode |
| `RestoreCrtMode` | Temporarily restore text mode |
| `GraphDefaults` | Reset all settings to defaults |

### Drawing

| Function | Description |
|----------|-------------|
| `PutPixel(x, y, color)` | Draw single pixel |
| `GetPixel(x, y)` | Read pixel color |
| `Line(x1, y1, x2, y2)` | Draw line |
| `LineTo(x, y)` | Line from CP to point |
| `LineRel(dx, dy)` | Line from CP by offset |
| `Rectangle(x1, y1, x2, y2)` | Draw rectangle outline |
| `Bar(x1, y1, x2, y2)` | Draw filled rectangle |
| `Bar3D(x1, y1, x2, y2, d, top)` | Draw 3D bar |
| `Arc(x, y, start, end, r)` | Draw arc |
| `Circle(x, y, r)` | Draw circle |
| `Ellipse(x, y, st, en, rx, ry)` | Draw ellipse |
| `FillEllipse(x, y, rx, ry)` | Draw filled ellipse |
| `PieSlice(x, y, st, en, r)` | Draw pie slice |
| `Sector(x, y, st, en, rx, ry)` | Draw ellipse sector |
| `DrawPoly(n, points)` | Draw polygon |
| `FillPoly(n, points)` | Draw filled polygon |
| `FloodFill(x, y, border)` | Flood fill area |

### Text

| Function | Description |
|----------|-------------|
| `OutText(s)` | Write text at CP |
| `OutTextXY(x, y, s)` | Write text at position |
| `SetTextStyle(font, dir, size)` | Set text style |
| `SetTextJustify(h, v)` | Set text alignment |
| `SetUserCharSize(mx, dx, my, dy)` | Set custom char size |
| `TextHeight(s)` | Get text height in pixels |
| `TextWidth(s)` | Get text width in pixels |
| `GetTextSettings(var info)` | Get current text settings |

### Color & Style

| Function | Description |
|----------|-------------|
| `SetColor(c)` | Set foreground color |
| `GetColor` | Get current color |
| `SetBkColor(c)` | Set background color |
| `GetBkColor` | Get background color |
| `GetMaxColor` | Get maximum color value |
| `SetPalette(index, color)` | Set palette entry |
| `GetPalette(var palette)` | Get current palette |
| `GetDefaultPalette(var palette)` | Get default palette |
| `GetPaletteSize` | Get palette size |
| `SetAllPalette(var palette)` | Set entire palette |
| `SetRGBPalette(i, r, g, b)` | Set RGB palette entry |
| `SetLineStyle(style, pattern, thick)` | Set line style |
| `GetLineSettings(var info)` | Get line settings |
| `SetFillStyle(pattern, color)` | Set fill style |
| `SetFillPattern(pattern, color)` | Set custom fill pattern |
| `GetFillSettings(var info)` | Get fill settings |
| `GetFillPattern(var pattern)` | Get fill pattern |
| `SetWriteMode(mode)` | Set pixel write mode |

### Position & Viewport

| Function | Description |
|----------|-------------|
| `MoveTo(x, y)` | Move CP to position |
| `MoveRel(dx, dy)` | Move CP by offset |
| `GetX` | Get current X position |
| `GetY` | Get current Y position |
| `GetMaxX` | Get maximum X coordinate |
| `GetMaxY` | Get maximum Y coordinate |
| `SetViewPort(x1,y1,x2,y2,clip)` | Set drawing viewport |
| `GetViewSettings(var info)` | Get viewport settings |
| `ClearDevice` | Clear entire screen |
| `ClearViewPort` | Clear current viewport |

### Error Handling

| Function | Description |
|----------|-------------|
| `GraphResult` | Get last error code |
| `GraphErrorMsg(code)` | Get error message |

---

## Sources

- [PTCPas Official Website](https://ptcpas.sourceforge.io/)
- [Free Pascal Wiki - PTCPas](https://wiki.freepascal.org/ptc)
- [Free Pascal Graph Unit Documentation](https://www.freepascal.org/docs-html/rtl/graph/index-5.html)
- [ptcgraph Unit Reference](https://www.freepascal.org/daily/packages/graph/ptcgraph/index-5.html)
- [InitGraph Documentation](https://www.freepascal.org/docs-html/rtl/graph/initgraph.html)
- [ptcgraph Source Code (GitHub)](https://github.com/alrieckert/freepascal/blob/master/packages/graph/src/ptcgraph/ptcgraph.pp)
- [Borland Graphics Interface - Wikipedia](https://en.wikipedia.org/wiki/Borland_Graphics_Interface)

---

*Research completed: February 2026*
