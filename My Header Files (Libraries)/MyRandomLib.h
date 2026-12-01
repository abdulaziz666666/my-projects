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
			return char(RandomNumber(97, 122));
		case enCharType::CapitalLetter:
			return char(RandomNumber(65, 90));
		case enCharType::SpecialCharachter:
			return char(RandomNumber(33, 47));
		case enCharType::Digit:
			return char(RandomNumber(48, 57));
		}
	}
}