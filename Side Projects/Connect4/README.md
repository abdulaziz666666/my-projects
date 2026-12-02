
# Connect4 Game

Connect4 is a well-known game that can be won by connecting four discs horizontally, vertically, or diagonally.

## How to Play

The game starts by asking the player to choose a symbol (an alphabetic letter) to represent their discs. The game only accepts alphabetic characters. Therefore, entering numbers or punctuation marks will not allow the player to proceed.

<p align="center">
<img src="Images/How The Game Refuses non-alphabetic Characters As a Player Symbol.png" >
</p>

Once the player chooses a symbol, the game draws the board. At the top, there are seven numbered columns.

<p align="center">
<img src="Images/Showing The Board And Asking The Player To Play.png" >
</p>

The player chooses an available column to place a disc in. After that, the computer (AI) randomly chooses an available column for its turn.

<p align="center">
<img src="Images/The Board Refreshed After The Player Plays 1.png" >
</p>
<p align="center">
<img src="Images/The Board Refreshed After The Player Plays 2.png" >
</p>
<p align="center">
<img src="Images/The Board Refreshed After The Player Plays 3.png" >
</p>

The game continues until one of the opponents wins or the board is completely filled, resulting in a draw. At the end, the game displays the result: **Player Wins**, **Computer Wins**, or **Draw**.

<p align="center">
<img src="Images/The Game Ended After The Player's Winning.png" >
</p>

## What Is the Difference Between the Two Versions?

### Version 1 — Separate Scanning

Version 1 uses four separate functions to determine the winner. Each function is responsible for scanning the board for one possible winning direction:

**Horizontal:** Checks for four connected discs horizontally.

**Vertical:** Checks for four connected discs vertically.

**Right Diagonal:** Checks for four connected discs diagonally towards the right.

**Left Diagonal:** Checks for four connected discs diagonally towards the left.

The following image illustrates how the game scans for diagonal connections:

<p align="center" color="lightgrey">
<img src="Images/How The Game Scans Diagonal Connection.png">
  <br>
  Each thread represent a possible winning method.
  <br><br><br>
</p>

### Version 2 — Unified Scanning

Before explaining the second version, it is important to understand how the possible winning combinations overlap.

<p align="center">
<img src="Images/How Scanning Ranges Overlap.png">
  <br>
  Orange rectangle => the range of all horizontal wins. Where the leftmost disc can be at most on the last column (col: 4).
  <br>
  Red rectangle => the range of all vertical wins. Where the highest disc can be at most on the last row (row: 3).
  <br>
  Blue & Green rectangles => can be understand it through a comparison with the diagonal-wins diagram image.
  <br><br><br>
</p>

As the image illustrates, the ranges of possible winning combinations sometimes overlap. This means that the game can be programmed to examine all possible winning directions during a single board traversal instead of performing separate traversals.

In the first version (**Connect4**), the game scans the board separately for each winning direction, requiring a maximum of **69 starting-position iterations**.

On the other hand, the second version (**Connect4 2**) changes the scanning method to examine all four winning directions during a single traversal. This reduces the number of board-position iterations to **42**, which is the total number of cells on the board.

Thus, the second version aims to reduce repeated board traversal by taking advantage of the overlapping scanning ranges.


## What I Learned From This Project?
- How to minimize the number of scans to any overlapping ranges through the way i just explained. More details can be found in the source code ```Connect4 2.cpp```.
Although it doesn't look like a lot, but for me, it is a huge benefit. The idea that i can check for multiple ranges at once DOES worth the effort.
