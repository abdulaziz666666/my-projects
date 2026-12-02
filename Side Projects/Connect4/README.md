
# Connect4 Game

Connect4 is a well-known game that can be won by connecting four discs horizontally, vertically, or diagonally.

## How to Play

The game starts by asking the player to choose a symbol (an alphabetic letter) to represent their discs. The game only accepts alphabetic characters. Therefore, entering numbers or punctuation marks will not allow the player to proceed.

Once the player chooses a symbol, the game draws the board. At the top, there are seven numbered columns.

The player chooses an available column to place a disc in. After that, the computer (AI) randomly chooses an available column for its turn.

The game continues until one of the opponents wins or the board is completely filled, resulting in a draw. At the end, the game displays the result: **Player Wins**, **Computer Wins**, or **Draw**.

## What Is the Difference Between the Two Versions?

### Version 1 — Separate Scanning

Version 1 uses four separate functions to determine the winner. Each function is responsible for scanning the board for one possible winning direction:

**Horizontal:** Checks for four connected discs horizontally.

**Vertical:** Checks for four connected discs vertically.

**Right Diagonal:** Checks for four connected discs diagonally towards the right.

**Left Diagonal:** Checks for four connected discs diagonally towards the left.

The following image illustrates how the game scans for diagonal connections:

### Version 2 — Unified Scanning

Before explaining the second version, it is important to understand how the possible winning combinations overlap.

As the image illustrates, the ranges of possible winning combinations sometimes overlap. This means that the game can be programmed to examine all possible winning directions during a single board traversal instead of performing separate traversals.

In the first version (**Connect4**), the game scans the board separately for each winning direction, requiring a maximum of **69 starting-position iterations**.

On the other hand, the second version (**Connect4 2**) changes the scanning method to examine all four winning directions during a single traversal. This reduces the number of board-position iterations to **42**, which is the total number of cells on the board.

Thus, the second version aims to reduce repeated board traversal by taking advantage of the overlapping scanning ranges.
