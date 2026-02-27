# PinGPong

One winter night in 2000, at around 6am I've finished a pingpong game in Turbo Pascal. I was 17 at that time.

![PinGPong Screenshot](screencast.gif)

## About

26 years into my IT career, the balance has shifted and I let coding agents work the night shift. I have followed the advice from 
[How I Use Claude Code](https://boristane.com/blog/how-i-use-claude-code/) to port this game to C. It turned to be
generally smooth, with a couple of hiccups that I had to catch through manual testing. One was the framerate disrepancy
which required simply to drop some dead code. The other is not yet fixed - audio doesn't play during the intro.

Otherwise I am happy with the game dynamics (after the framerate fix) and generally the pingpong game is as snappy as it can be :)

## Agentic Development (what Claude says)

This project was rewritten from Pascal to C using Claude Code, following an agentic workflow. The process involved:

1. **Deep codebase analysis** - The original Pascal source was studied to understand game mechanics, graphics calls, and timing systems
2. **Research documentation** - Detailed reports were generated analyzing the ptcgraph library and how it maps to modern alternatives
3. **Implementation planning** - A structured plan was created before writing any code, including API translations and architecture decisions
4. **Iterative implementation** - Code was written in phases, with compilation checks after each change
5. **Bug discovery and fixing** - Original bugs (like the dirY initialization error on line 302) were identified and fixed
6. **Velocity system redesign** - The original counter-based movement system was analyzed and replaced with frame-rate independent movement suitable for modern 60 FPS rendering

The full implementation plan and research documents are available in `plan.md`, `research.md`, and `graphics.md`.

For more on using Claude Code for software development, see: [How I Use Claude Code](https://boristane.com/blog/how-i-use-claude-code/)

## License

Original game by Simonas Kareiva (2000). C port for educational purposes.
