### Tetris Clone
This is a simple Tetris clone implemented in C++17 using SFML 3.1.0 library.

The game is modelled after the NES version of Tetris, so the screen keeps the
original layout: a 10x20 playfield surrounded by a stone frame, a light gray
information panel on the right side and a pixel perfect bitmap font.

#### Features
* Complete NES style gameplay: gravity, locking, line clear, level up, top out.
* The NES gravity table (48 frames per row on level 0 down to 2 frames on level 19).
* NES scoring: single 40, double 100, triple 300 and tetris 1200, multiplied by
  the level. The level goes up every 10 cleared lines, the score is capped at
  999999.
* NES like input handling: initial delay plus auto repeat when sliding, soft drop
  while the down key is held and a simple wall kick when rotating next to a wall.
* Line clear flash animation, "next piece" preview and piece statistics.
* Title, pause and game over screens, plus automatic pause when the window loses
  the focus.
* 7-bag randomizer, so every piece shows up exactly once per bag.
* All graphics come from the tiles in the assets folder (16x16 NES style tiles).

#### Controls
| Key | Action |
| --- | --- |
| Left / Right | Move the piece sideways (hold to slide) |
| Down | Soft drop |
| Up or X | Rotate clockwise |
| Z or Left Ctrl | Rotate counter clockwise |
| Space | Hard drop |
| P | Pause / resume |
| R | Restart |
| Enter | Start the game, or restart after a game over |
| Escape | Quit |

#### Building
1. Install SFML 3.1.0 in `C:\SFML-3.1.0` (the include and lib folders are
   referenced by the project) or update the paths in the `Debug|x64` and
   `Release|x64` configurations.
2. Open `Tetris.slnx` in Visual Studio and build the `x64` configuration, or run
   `msbuild Tetris.vcxproj /p:Configuration=Debug /p:Platform=x64`.
3. Run the executable from the repository root so the `assets` folder is found,
   and make sure the SFML DLLs are on the `PATH` (the project already sets
   `PATH=C:\SFML-3.1.0\bin` for the debugger).

#### Project layout
| File | Purpose |
| --- | --- |
| `include/Layout.hpp` | Screen layout constants (playfield, frame and panel positions) |
| `include/Game.hpp`, `src/Game.cpp` | Game loop, input, rules and screens |
| `include/Board.hpp`, `src/Board.cpp` | Playfield grid with per tile colors |
| `include/Piece.hpp`, `src/Piece.cpp` | Tetromino shapes, rotation and position |
| `include/BoardRenderer.hpp`, `src/BoardRenderer.cpp` | Playfield, stone frame and block drawing |
| `include/PixelFont.hpp`, `src/PixelFont.cpp` | 5x7 bitmap font used for every text |
| `include/Resource.hpp`, `src/Resource.cpp` | Texture loading |
| `src/main.cpp` | Entry point |
