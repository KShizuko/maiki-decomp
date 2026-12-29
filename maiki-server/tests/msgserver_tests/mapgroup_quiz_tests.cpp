#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stdlib.h>
#include <vector>
#include "CppUnitTest.h"
#include "QuizManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(ANSWER) == 8 && offsetof(ANSWER, bRight) == 4, "");

TEST_CLASS(QuizRandPopAnswerTests)
{
public:
	TEST_METHOD(DrawsEveryColumnOnceAndFlagsTheRightOne)
	{
		for(int nSeed = 1; nSeed <= 20; nSeed++)
		{
			srand(nSeed);
			std::vector<ANSWER> setAnswer;
			for(int i = 0; i < 4; i++)
			{
				ANSWER answer;	answer.nColumn = 4 + i;	answer.bRight = (i == 2);
				setAnswer.push_back(answer);
			}
			int setSeen[8] = { 0 };
			int nRight = 0, nRightColumn = 0;
			for(int n = 0; n < 4; n++)
			{
				int bRight = 0;
				int nColumn = CQuizManager::RandPopAnswer(&setAnswer, &bRight);
				Assert::IsTrue(nColumn >= 4 && nColumn <= 7);
				setSeen[nColumn]++;
				if(bRight == 1)
				{
					nRight++;
					nRightColumn = nColumn;
				}
				Assert::AreEqual((size_t)(3 - n), setAnswer.size());
			}
			for(int c = 4; c <= 7; c++)
				Assert::AreEqual(1, setSeen[c]);
			Assert::AreEqual(1, nRight);
			Assert::AreEqual(6, nRightColumn);
		}
	}

	TEST_METHOD(NoRightAnswerWhenTheResultIsOutsideOneToFour)
	{
		srand(7);
		std::vector<ANSWER> setAnswer;
		for(int i = 0; i < 4; i++)
		{
			ANSWER answer;	answer.nColumn = 4 + i;	answer.bRight = false;
			setAnswer.push_back(answer);
		}
		for(int n = 0; n < 4; n++)
		{
			int bRight = 1;
			CQuizManager::RandPopAnswer(&setAnswer, &bRight);
			Assert::AreEqual(0, bRight);
		}
		Assert::IsTrue(setAnswer.empty());
	}
};

TEST_CLASS(QuizCoderTests)
{
public:
	TEST_METHOD(QuestionXorsThenRotatesRightByTheIndex)
	{
		char buf[4] = { 0, 0, 0, 0x41 };
		QuizCodeQuestion(buf, 3);
		Assert::AreEqual(0x44, (int)(unsigned char)buf[0]);
		Assert::AreEqual(0x2D, (int)(unsigned char)buf[1]);
		Assert::AreEqual(0xE9, (int)(unsigned char)buf[2]);
		Assert::AreEqual(0x41, (int)(unsigned char)buf[3]);
	}

	TEST_METHOD(AnswerXorsThenRotatesLeftByThree)
	{
		char buf[2] = { 0, 0 };
		QuizCodeAnswer(buf, 2);
		Assert::AreEqual(0x09, (int)(unsigned char)buf[0]);
		Assert::AreEqual(0x5D, (int)(unsigned char)buf[1]);
	}

	TEST_METHOD(NothingForALengthNotAboveZero)
	{
		char buf[1] = { 0x41 };
		QuizCodeQuestion(buf, 0);
		QuizCodeAnswer(buf, -1);
		Assert::AreEqual(0x41, (int)(unsigned char)buf[0]);
	}
};
