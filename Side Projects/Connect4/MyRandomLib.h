#pragma once

#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

namespace MyRandomLib
{
	enum enCharType { SmallLetter, CapitalLetter, SpecialCharachter, Digit };

	short GetRandomNumber(short From, short To)
	{
		return rand() % (To - From + 1) + From;
	}

	char GetRandomCharachter(enCharType CharType)
	{
		switch (CharType)
		{
		case enCharType::SmallLetter:
			return char(GetRandomNumber(97, 122));
		case enCharType::CapitalLetter:
			return char(GetRandomNumber(65, 90));
		case enCharType::SpecialCharachter:
			return char(GetRandomNumber(33, 47));
		case enCharType::Digit:
			return char(GetRandomNumber(48, 57));
		default:
			return char(GetRandomNumber(97, 122));
		}
	}
}