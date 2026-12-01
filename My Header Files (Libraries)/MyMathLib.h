#pragma once

namespace MyMathLib
{
	int GetLastDigit(int Num)
	{
		return Num % 10;
	}

	float GetFractionPart(float Num)
	{
		return Num - int(Num);
	}

	float MyAbs(float Num)
	{
		if (Num < 0)
			Num *= -1; // or Num = -Num; all are same.

		return Num;
	}

	int MyRound(float Num)
	{
		int IntPart = int(Num);
		float FractionPart = GetFractionPart(Num);

		if (MyAbs(FractionPart) >= .5)
		{
			if (Num > 0)
				return ++IntPart;
			else
				return --IntPart;
		}
		else
			return IntPart;
	}

	int MyFloor(float Num)
	{
		if (Num > 0)
			return int(Num);
		else
			return int(Num) - 1;
	}

	int MyCeil(float Num)
	{
		if (GetFractionPart(Num) > 0)
		{
			if (Num > 0)
				return int(Num) + 1;
			else
				return int(Num);
		}
		else
			return int(Num);
	}

	int MySqrt(int Num)
	{
		// Negative numbers don't have square roots.
		if (Num < 0)
			return -1;

		for (int i = 0; i <= Num; i++) // Indeed, it will find it before reaching to Num;
		{
			if (i * i == Num)
				return i;
		}
	}
}