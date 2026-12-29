#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "Magic.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

void	MovePos(POINT* pPos, int nDir);

TEST_CLASS(CoreMagicProcessTests)
{
public:
	TEST_METHOD(MovePosDiagonals)
	{
		POINT pos = { 10, 10 };
		MovePos(&pos, 3);
		Assert::AreEqual(9L, pos.x);	Assert::AreEqual(9L, pos.y);
		MovePos(&pos, 7);
		Assert::AreEqual(10L, pos.x);	Assert::AreEqual(10L, pos.y);
		MovePos(&pos, 11);
		Assert::AreEqual(9L, pos.x);	Assert::AreEqual(9L, pos.y);
	}

	TEST_METHOD(DDALineStretchesToTheRange)
	{
		vector<POINT> setPoint;
		DDALine(0, 0, 3, 4, 10, setPoint);
		Assert::IsFalse(setPoint.empty());
		Assert::AreEqual(6L, setPoint.back().x);	Assert::AreEqual(8L, setPoint.back().y);
	}

	TEST_METHOD(DDALineTruncatesTowardZero)
	{
		vector<POINT> setPoint;
		DDALine(0, 0, -3, -4, 10, setPoint);
		Assert::IsFalse(setPoint.empty());
		Assert::AreEqual(-5L, setPoint.back().x);	Assert::AreEqual(-7L, setPoint.back().y);
	}

	TEST_METHOD(DDALineSamePointDoesNothing)
	{
		vector<POINT> setPoint;
		DDALine(5, 5, 5, 5, 10, setPoint);
		Assert::IsTrue(setPoint.empty());
	}

	TEST_METHOD(RotateKeepsTheRadius)
	{
		LONG x = 3, y = 4;
		CMagic::Rotate(&x, &y, 0.0);
		Assert::AreEqual(5L, x);	Assert::AreEqual(0L, y);
		x = 3; y = 4;
		CMagic::Rotate(&x, &y, 3.14159265358979323846 / 2);
		Assert::AreEqual(0L, x);	Assert::AreEqual(5L, y);
		x = 0; y = -5;
		CMagic::Rotate(&x, &y, 3.14159265358979323846);
		Assert::AreEqual(-5L, x);	Assert::AreEqual(0L, y);
	}

	TEST_METHOD(RotateKeepsTheSineUnrounded)
	{
		LONG x = 5, y = -1;
		CMagic::Rotate(&x, &y, -0.19739555984988075);
		Assert::AreEqual(5L, x);	Assert::AreEqual(0L, y);
		x = 5; y = 1;
		CMagic::Rotate(&x, &y, 0.19739555984988075);
		Assert::AreEqual(5L, x);	Assert::AreEqual(0L, y);
	}
};
