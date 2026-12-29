#include <afx.h>
#include "CppUnitTest.h"
#include "I_AiCenter.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static VarTypeSet	TestParams(const VarType& a, const VarType& b)
{
	VarTypeSet set;
	set.Push(a);
	set.Push(b);
	return set;
}

TEST_CLASS(AiMatchTests)
{
public:
	TEST_METHOD(ParamsMatchAndBind)
	{
		ARGUMENT_SET setArg;
		Assert::IsTrue(IAiCenter::MatchParam(TestParams(VarType(5), VarType(7)), TestParams(VarType(5), VarType("x", VarType::TYPE_SYMBOL)), &setArg));
		Assert::IsTrue(setArg.IsIn("x"));
		Assert::IsTrue(setArg["x"] == VarType(7));

		ARGUMENT_SET setArg2;
		Assert::IsFalse(IAiCenter::MatchParam(TestParams(VarType(5), VarType(7)), TestParams(VarType(6), VarType("x", VarType::TYPE_SYMBOL)), &setArg2));

		ARGUMENT_SET setArg3;
		Assert::IsFalse(IAiCenter::MatchParam(TestParams(VarType(1), VarType(2)), TestParams(VarType("x", VarType::TYPE_SYMBOL), VarType("x", VarType::TYPE_SYMBOL)), &setArg3));

		ARGUMENT_SET setArg4;
		Assert::IsTrue(IAiCenter::MatchParam(TestParams(VarType(1), VarType(2)), TestParams(VarType("_", VarType::TYPE_SYMBOL), VarType(2)), &setArg4));
		Assert::IsFalse(setArg4.IsIn("_"));
	}

	TEST_METHOD(ValuesOfSymbols)
	{
		ARGUMENT_SET setArg;
		setArg.Add("x", VarType(9));
		Assert::IsTrue(IAiCenter::GetValue(VarType("x", VarType::TYPE_SYMBOL), &setArg) == VarType(9));
		Assert::IsTrue(IAiCenter::GetValue(VarType(4), &setArg) == VarType(4));
	}
};
