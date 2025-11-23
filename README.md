## Connect 4 Example

This is an example Connect 4 game built with SDL2 libraries. It's intended for demonstration and learning purposes. You should create your own implementation—don't just copy this!

### How It Works

Players take turns dropping red and yellow tokens into a 7×6 grid. The goal is to be the first to connect four tokens in a row (horizontally, vertically, or diagonally).

### Example Controls

- Mouse Move: Choose the target column
- Mouse Click: Drop a token in the chosen column
- R: Reset the game
- ESC: Quit

### Example Screenshot

![Screenshot](screenshot.png)

### Example Features / Notes

- Shows a semi-transparent preview token indicating where a piece will land
- Status text displays player turn, winner, or tie state
- Plays a sound effect on a successful move
- Demonstrates use of SDL2_gfx for drawing, SDL2_ttf for text, and SDL2_mixer for audio

---

**Note:** This is provided as an example only. For your assignment or project, design and code your own unique solution.
