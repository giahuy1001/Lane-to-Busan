BRAKING BAD
===========

Braking Bad is a 2D road-crossing game developed in C++ with SFML. Guide your
character through moving obstacles, progress through Classic mode levels, or
try to achieve the highest possible score in Endless mode.


FEATURES
--------

- Two game modes: Classic and Endless.
- Ten selectable Classic mode levels.
- Four selectable visual themes and playable characters.
- Player profiles, saved games, rankings, and adjustable audio settings.
- Keyboard and mouse menu navigation.


GAMEPLAY
--------

Avoid vehicles and other obstacles while moving across the map. In Classic
mode, reach the objective to complete the selected level. In Endless mode,
continue as far as possible to improve your score.


CONTROLS
--------

During gameplay:

- Move: Arrow keys or W, A, S, D
- Pause or go back: Esc

In menus:

- Navigate: Arrow keys or mouse
- Select / confirm: Enter or mouse click
- Go back: Esc (Backspace also works on selected screens)


HOW TO OPEN THE GAME
--------------------

Method 1: Run the executable directly

1. Open the folder that contains the Braking-Bad folder.
2. Go to Braking-Bad > x64 > Release.
3. Double-click game_crossing.exe to start the game.

Method 2: Run the Visual Studio solution

1. Open the folder that contains the Braking-Bad folder.
2. Go to the Braking-Bad folder.
3. Open game_crossing.sln.
4. Run the project from Visual Studio to play the game.


REQUIREMENTS
------------

- Windows 64-bit.
- For Method 2: Visual Studio with C++ desktop development support.
- The included SFML files and game assets must remain in their original
  project folders.


PROJECT STRUCTURE
-----------------

Braking-Bad/
|- game_crossing.sln       Visual Studio solution
|- game_crossing/          C++ source code, headers, assets, and settings
|- SFML/                   SFML libraries used by the project
`- x64/Release/            Compiled game executable


SAVED DATA
----------

The game stores its settings, progress, rankings, and saved Classic-mode run
data in text files inside the game_crossing folder. Keep these files if you
want to retain your game data.


TROUBLESHOOTING
---------------

- If the executable does not start, make sure you launch it from the
  x64\Release folder so its required files can be found.
- If the project does not run from Visual Studio, select the Release and x64
  configuration, then build the solution before running it.
- Do not move or rename the assets, SFML, or game_crossing folders, as the
  game relies on their relative locations.


TECHNOLOGY
----------

- Language: C++
- Framework: SFML
