#include <iostream>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include "MyRandomLib.h"
#include "MyValidationLib.h"
#include "MyInputLib.h"
using namespace std;

enum enWinner {Player, Computer, Draw, Undetermined};
enum enCheckBoardSide {Horizontal, Vertical, RightDiagonal, LeftDiagonal};

struct stConnect4Info
{
	char PlayerSymbol;
	char ComputerSymbol;
	char Board[6][7];
	enWinner Winner = enWinner::Undetermined;
};

struct stRoundInfo
{
	short RoundNumber = 0;
	short SelectedColumnAsPlayer = 0;
	short SelectedColumnAsComputer = 0;
};

struct stBoardCheckingInfo
{
	short Row, Column, a, b, c, d;
};

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

string JustifyStringToCenter(string StringToJustify, short WholeFieldWidth)
{
	short SidesWidth = (WholeFieldWidth - StringToJustify.length()) / 2;
	string Side = "";

	for (short i = 0; i < SidesWidth; i++)
		Side += " ";

	return Side + StringToJustify + Side;
}

bool DoesPlayerWantToPlayAgain()
{
	char PlayAgain = 'Y';

	cout << "\n\nDo you want to play again? (Y/N): ";
	cin >> PlayAgain;

	return (toupper(PlayAgain) == 'Y');
}

char ReadPlayerSymbol()
{
	char PlayerSymbol;

	do
	{
		cout << "From the alphabet, please choose what symbol do you want to play with: ";
		cin >> PlayerSymbol;

	} while (!MyValidationLib::IsAlphabeticDigit(int(PlayerSymbol), 'a', 'z'));

	return toupper(PlayerSymbol);
}

char GenerateComputerSymbol(char PlayerSymbol)
{
	char ComputerSymbol;

	do
	{
		ComputerSymbol = MyRandomLib::GetRandomCharachter(MyRandomLib::enCharType::CapitalLetter);
	} while (ComputerSymbol == PlayerSymbol);

	return ComputerSymbol;
}

bool DoesSelectedColumnHasEmptySpace(char Board[6][7], short SelectedColumn)
{
	for (short Row = 5; Row >= 0; Row--)
	{
		if (Board[Row][SelectedColumn] == ' ') // meaning it can be played.
			return true;
	}

	return false;
}

void GetPlayerOrComputerPositionRespectively(char Board[6][7], stRoundInfo& RoundInfo)
{
	short SelectedColumn;

	do
	{
		if (RoundInfo.RoundNumber % 2 == 1) // odd => player's role
		{
			cout << "\nPlease choose a column to play at\n";
			RoundInfo.SelectedColumnAsPlayer = MyInputLib::ReadNumberInRange(1, 7) - 1;
			SelectedColumn = RoundInfo.SelectedColumnAsPlayer;

		}
		else // even => computer's role
		{
			RoundInfo.SelectedColumnAsComputer = MyRandomLib::GetRandomNumber(0, 6);
			SelectedColumn = RoundInfo.SelectedColumnAsComputer;
		}

	} while (!DoesSelectedColumnHasEmptySpace(Board, SelectedColumn));
}

void ShowColumnsNumbers()
{
	cout << JustifyStringToCenter("Columns", 29) << endl;
	cout << "-----------------------------\n";
	cout << "| 1 | 2 | 3 | 4 | 5 | 6 | 7 |\n";
	cout << "-----------------------------\n\n";
}

void ShowBoard(char Board[6][7])
{
	ShowColumnsNumbers();
	
	for (short Row = 0; Row < 6; Row++)
	{
		for (short Column = 0; Column < 7; Column++)
		{ 
			cout << "| " << Board[Row][Column] << " ";
		}

		cout << "|\n";
		cout << "-----------------------------\n";
	}

	cout << endl;
}

void SetSymbolAndSelectedColumn(stConnect4Info& Connect4Info, stRoundInfo& RoundInfo, short& SelectedColumn, char& SymbolToPlace)
{
	if (RoundInfo.RoundNumber % 2 == 1) // Player's role
	{
		SelectedColumn = RoundInfo.SelectedColumnAsPlayer;
		SymbolToPlace = Connect4Info.PlayerSymbol;
	}
	else
	{
		SelectedColumn = RoundInfo.SelectedColumnAsComputer;
		SymbolToPlace = Connect4Info.ComputerSymbol;
	}
}

bool DoesPlaceIsTaken(stConnect4Info& Connect4Info, short Row, short SelectedColumn, char SymbolToPlace)
{
	return (
		Connect4Info.Board[Row][SelectedColumn] == Connect4Info.PlayerSymbol
		||
		Connect4Info.Board[Row][SelectedColumn] == Connect4Info.ComputerSymbol
		);
}

void PlayAtLowest(stConnect4Info& Connect4Info, short SelectedColumn, char SymbolToPlace)
{
	for (short Row = 5; Row >= 0; Row--)
	{
		if (!DoesPlaceIsTaken(Connect4Info, Row, SelectedColumn, SymbolToPlace))
		{
			Connect4Info.Board[Row][SelectedColumn] = SymbolToPlace;
			break; 
		}
	}
}

void PlayOnBoard(stConnect4Info &Connect4Info, stRoundInfo& RoundInfo)
{
	short SelectedColumn;
	char SymbolToPlace;

	SetSymbolAndSelectedColumn(Connect4Info, RoundInfo, SelectedColumn, SymbolToPlace);
	PlayAtLowest(Connect4Info, SelectedColumn, SymbolToPlace);
}

bool CheckForHorizontalWin(char Board[6][7], char WinnerSymbol)
{
	for (short Row = 0; Row < 6; Row++)
	{
		for (short Column = 0; Column < 4; Column++)
		{
			short a, b, c, d;
			a = Column;
			b = a + 1;
			c = b + 1;
			d = c + 1;
			
			bool ItIsWinnerSymbol = Board[Row][a] == WinnerSymbol;
			bool FourAreConnected = (
				Board[Row][a] == Board[Row][b]
				&&
				Board[Row][b] == Board[Row][c]
				&&
				Board[Row][c] == Board[Row][d]
				);;

			if (ItIsWinnerSymbol && FourAreConnected)
				return true;
		}
	}

	return false;
}

bool CheckForVerticalWin(char Board[6][7], char WinnerSymbol)
{
	for (short Row = 0; Row < 3; Row++)
	{
		for (short Column = 0; Column < 7; Column++)
		{
			short a, b, c, d;
			a = Row;
			b = a + 1;
			c = b + 1;
			d = c + 1;

			bool ItIsWinnerSymbol = Board[a][Column] == WinnerSymbol;
			bool FourAreConnected = (
				Board[a][Column] == Board[b][Column]
				&&
				Board[b][Column] == Board[c][Column]
				&&
				Board[c][Column] == Board[d][Column]
				);

			if (ItIsWinnerSymbol && FourAreConnected)
				return true;
		}
	}

	return false;
}

bool CheckForRightDiagonalWin(char Board[6][7], char WinnerSymbol)
{
	for (short Column = 3; Column <= 6; Column++)
	{
		for (short Row = 0; Row <= 2; Row++)
		{
			bool ItIsWinnerSymbol = Board[Row][Column] == WinnerSymbol;
			bool FourAreConnected = (
				Board[Row][Column] == Board[Row + 1][Column - 1]
				&&
				Board[Row + 1][Column - 1] == Board[Row + 2][Column - 2]
				&&
				Board[Row + 2][Column - 2] == Board[Row + 3][Column - 3]
				);

			if (ItIsWinnerSymbol && FourAreConnected)
				return true;
		}
	}

	return false;
}

bool CheckForLeftDiagonalWin(char Board[6][7], char WinnerSymbol)
{
	for (short Column = 0; Column <= 3; Column++)
	{
		for (short Row = 0; Row <= 2; Row++)
		{
			bool ItIsWinnerSymbol = Board[Row][Column] == WinnerSymbol;
			bool FourAreConnected = (
				Board[Row][Column] == Board[Row + 1][Column + 1]
				&&
				Board[Row + 1][Column + 1] == Board[Row + 2][Column + 2]
				&&
				Board[Row + 2][Column + 2] == Board[Row + 3][Column + 3]
				);

			if (ItIsWinnerSymbol && FourAreConnected)
				return true;
		}
	}

	return false;
}

bool CheckForDiagonalWin(char Board[6][7], char WinnerSymbol)
{
	/*
	- - - - - - -
	- - - - - - -
	- - - - - - -
	- - - - - - -
	- - - - - - -
	- - - - - - -
	maxwidth = 4
	maxheight = 3
	*/
	return (
		CheckForRightDiagonalWin(Board, WinnerSymbol) 
		||
		CheckForLeftDiagonalWin(Board, WinnerSymbol)
		);
}

bool IsTheBoardFull(char Board[6][7])
{
	for (short i = 5; i >= 0; i--)
	{
		for (short j = 6; j >= 0; j--)
		{
			if (Board[i][j] == ' ') // once one of them is empty then the board is NOT full
				return false;
		}
	}

	return true;
}

bool CheckForWinnerSymbol(enCheckBoardSide& CheckBoardSide, char Board[6][7], stBoardCheckingInfo& BoardCheckingInfo, char WinnerSymbol)
{
	switch (CheckBoardSide)
	{
	case enCheckBoardSide::Horizontal:
		return Board[BoardCheckingInfo.Row][BoardCheckingInfo.a] == WinnerSymbol;
	case enCheckBoardSide::Vertical:
		return Board[BoardCheckingInfo.a][BoardCheckingInfo.Column] == WinnerSymbol;
	default: // right\left diagonal
		return Board[BoardCheckingInfo.Row][BoardCheckingInfo.Column] == WinnerSymbol;
	}
}

enWinner CheckForWinner(stConnect4Info& Connect4Info)
{
	bool HorzontalWinForPlayer = CheckForHorizontalWin(Connect4Info.Board, Connect4Info.PlayerSymbol);
	bool HorzontalWinForComputer = CheckForHorizontalWin(Connect4Info.Board, Connect4Info.ComputerSymbol);

	bool VerticalWinForPlayer = CheckForVerticalWin(Connect4Info.Board, Connect4Info.PlayerSymbol);
	bool VerticalWinForComputer = CheckForVerticalWin(Connect4Info.Board, Connect4Info.ComputerSymbol);

	bool DiagonalWinForPlayer = CheckForDiagonalWin(Connect4Info.Board, Connect4Info.PlayerSymbol);
	bool DiagonalWinForComputer = CheckForDiagonalWin(Connect4Info.Board, Connect4Info.ComputerSymbol);

	bool DoesThePlayerWin = HorzontalWinForPlayer || VerticalWinForPlayer || DiagonalWinForPlayer;
	bool DoesTheComputerWin = HorzontalWinForComputer || VerticalWinForComputer || DiagonalWinForComputer;
	
	if (DoesThePlayerWin)
		return enWinner::Player;
	else if (DoesTheComputerWin)
		return enWinner::Computer;
	else if (IsTheBoardFull(Connect4Info.Board))
		return enWinner::Draw;
	else
		return enWinner::Undetermined;
}

void EmptyTheBoard(char Board[6][7])
{
	for (short i = 0; i < 6; i++)
	{
		for (short j = 0; j < 7; j++)
			Board[i][j] = ' ';
	}
}

void PreparePlayersSymbols(stConnect4Info& Connect4Info)
{
	Connect4Info.PlayerSymbol = ReadPlayerSymbol();
	Connect4Info.ComputerSymbol = GenerateComputerSymbol(Connect4Info.PlayerSymbol);
}

void PlayConnect4(stConnect4Info& Connect4Info)
{
	EmptyTheBoard(Connect4Info.Board);
	PreparePlayersSymbols(Connect4Info);

	stRoundInfo RoundInfo;

	do
	{
		RoundInfo.RoundNumber++;

		ResetScreen();
		ShowBoard(Connect4Info.Board);

		GetPlayerOrComputerPositionRespectively(Connect4Info.Board, RoundInfo);
		PlayOnBoard(Connect4Info, RoundInfo);

		Connect4Info.Winner = CheckForWinner(Connect4Info);

	} while (Connect4Info.Winner == enWinner::Undetermined);

	ResetScreen();
	ShowBoard(Connect4Info.Board);
}

string GetWinnerName(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player:
		return "Player WINS";
	case enWinner::Computer:
		return "Computer WINS";
	case enWinner::Draw:
		return "DRAW";
	default:
		return "Draw";
	}
}

void ShowResults(stConnect4Info& Connect4Info)
{
	cout << "\n\n-----------------------------\n\n";
	cout << JustifyStringToCenter(GetWinnerName(Connect4Info.Winner), 29) << endl;
	cout << "\n-----------------------------\n";
}

void StartGame()
{
	stConnect4Info Connect4Info;

	do
	{
		ResetScreen();
		PlayConnect4(Connect4Info);
		ShowResults(Connect4Info);

	} while (DoesPlayerWantToPlayAgain());
}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();

	return 0;
}