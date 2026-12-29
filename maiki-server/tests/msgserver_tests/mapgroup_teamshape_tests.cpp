#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "User.h"
#include "TeamShape.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreTeamShapeTests)
{
public:
	TEST_METHOD(ConstructorSetsTheMaximumToFive)
	{
		CTeamShapeSet set;
		Assert::AreEqual(5, (int)set.m_usMaxAmount);
		Assert::AreEqual(0, (int)set.m_setShape.size());
	}

	TEST_METHOD(AddKeepsTheShapesUpToTheMaximum)
	{
		static const POINT pts[MAX_DIR] = { {1,2}, {3,4}, {5,6}, {7,8}, {9,10}, {11,12}, {13,14}, {15,16} };
		CTeamShapeSet set;
		set.m_usMaxAmount = 2;
		CTeamShape shape;
		shape.Create(pts, MAX_DIR);
		Assert::IsTrue(set.Add(shape));
		Assert::IsTrue(set.Add(shape));
		Assert::AreEqual(2, (int)set.m_setShape.size());
		Assert::AreEqual(13, (int)set.m_setShape[1].m_set[6].x);
		Assert::AreEqual(16, (int)set.m_setShape[1].m_set[7].y);
		Assert::AreEqual(0x40, (int)sizeof(CTeamShape));
	}
};
