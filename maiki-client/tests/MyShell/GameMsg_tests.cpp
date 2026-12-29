#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "GameMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CTxtMsgSet) == 12 + sizeof(CTxtMsgSet::DEQUE_STR), "");
static_assert(std::has_virtual_destructor<CTxtMsgSet>::value, "");

static_assert(sizeof(ChatLogFile) == 12 + _MAX_PATH && sizeof(ChatLogLineBuffer) == 12 + _MAX_NAMESIZE + 512 && sizeof(ChatLogLine) == _MAX_NAMESIZE + 512, "");
static_assert(sizeof(CChatLog) == 4 + 4 * sizeof(VECTOR_CHARLOGFILE) + _MAX_PATH + 4, "");
static_assert(std::has_virtual_destructor<CChatLog>::value, "");

static constexpr size_t UnitAfterStrings(size_t str) { return 0x38 + 2 * str; }
static constexpr size_t UnitIconAni(size_t str) { return UnitAfterStrings(str) + 0x30; }
static constexpr size_t UnitDeques(size_t str) { return UnitIconAni(str) + str + 0x0C; }
static constexpr size_t UnitFont(size_t str, size_t dq) { return UnitDeques(str) + 2 * dq; }
static constexpr size_t UnitSize(size_t str, size_t dq) { return UnitFont(str, dq) + 0x50; }
static_assert(UnitAfterStrings(0x10) == 0x58 && UnitIconAni(0x10) == 0x88 && UnitDeques(0x10) == 0xA4 && UnitFont(0x10, 0x30) == 0x104 && UnitSize(0x10, 0x30) == 0x154, "");
static_assert(offsetof(CGameMsgUnit, m_szSender) == 0x04 && offsetof(CGameMsgUnit, m_szReceiver) == 0x15 && offsetof(CGameMsgUnit, m_szEmotion) == 0x26, "");
static_assert(offsetof(CGameMsgUnit, m_strMsg) == 0x38 && offsetof(CGameMsgUnit, m_strExtra) == 0x38 + sizeof(std::string), "");
static const size_t s_nUnitStr = UnitAfterStrings(sizeof(std::string));
static_assert(offsetof(CGameMsgUnit, m_unTxtAttribute) == s_nUnitStr && offsetof(CGameMsgUnit, m_unTxtStyle) == s_nUnitStr + 2 && offsetof(CGameMsgUnit, m_dwWordsColor) == s_nUnitStr + 4, "");
static_assert(offsetof(CGameMsgUnit, m_nStartX) == s_nUnitStr + 8 && offsetof(CGameMsgUnit, m_nDragStep) == s_nUnitStr + 0x0C && offsetof(CGameMsgUnit, m_nQuakeFlag) == s_nUnitStr + 0x10 && offsetof(CGameMsgUnit, m_bSuper) == s_nUnitStr + 0x14, "");
static_assert(offsetof(CGameMsgUnit, m_dwTime) == s_nUnitStr + 0x18 && offsetof(CGameMsgUnit, m_dwBeginTime) == s_nUnitStr + 0x1C, "");
static_assert(offsetof(CGameMsgUnit, m_nRichType) == s_nUnitStr + 0x20 && offsetof(CGameMsgUnit, m_bTip) == s_nUnitStr + 0x24 && offsetof(CGameMsgUnit, m_pIconEffect) == s_nUnitStr + 0x28
              && offsetof(CGameMsgUnit, m_nIconWidth) == s_nUnitStr + 0x2C, "");
static_assert(offsetof(CGameMsgUnit, m_strIconAni) == UnitIconAni(sizeof(std::string)) && offsetof(CGameMsgUnit, m_bIconAni) == UnitIconAni(sizeof(std::string)) + sizeof(std::string)
              && offsetof(CGameMsgUnit, m_bHasIcon) == offsetof(CGameMsgUnit, m_bIconAni) + 4 && offsetof(CGameMsgUnit, m_idIcon) == offsetof(CGameMsgUnit, m_bIconAni) + 8, "");
static_assert(offsetof(CGameMsgUnit, m_dequeText) == UnitDeques(sizeof(std::string)) && offsetof(CGameMsgUnit, m_dequeLink) == UnitDeques(sizeof(std::string)) + sizeof(DEQUE_MSGTEXT), "");
static_assert(sizeof(DEQUE_MSGTEXT) == sizeof(DEQUE_MSGLINK), "");
static_assert(offsetof(CGameMsgUnit, m_ucFlag) == UnitFont(sizeof(std::string), sizeof(DEQUE_MSGTEXT)) + 0x10 && sizeof(CGameMsgUnit) == UnitSize(sizeof(std::string), sizeof(DEQUE_MSGTEXT)), "");
static_assert(offsetof(MSGTEXT_INFO, strText) == 0 && offsetof(MSGTEXT_INFO, dwColor) == sizeof(std::string) && offsetof(MSGTEXT_INFO, bLink) == sizeof(std::string) + 4
              && sizeof(MSGTEXT_INFO) == sizeof(std::string) + 8, "");
static_assert(_NORAREA_MSG_LINE == 20 && _SYSAREA_MSG_LINE == 3 && _MANAREA_MSG_LINE == 1, "");
static_assert(_MAX_EMOTIONSIZE == 16 && _COLOR_SYSTEM_SPEAKER == 0xFFFE00FB, "");

static_assert(offsetof(MSGAREA_INFO, pos) == 0 && offsetof(MSGAREA_INFO, wFontWidth) == 8 && offsetof(MSGAREA_INFO, wFontHeight) == 0x0A && offsetof(MSGAREA_INFO, wArea) == 0x0C && offsetof(MSGAREA_INFO, strFont) == 0x10, "");
static_assert(sizeof(MSGAREA_INFO) == 0x10 + sizeof(std::string), "");

static constexpr size_t GameMsgChatLogAt(size_t txt, size_t vec, size_t vecArea, size_t dq, size_t str, size_t blk)
{
    return 4 + txt + 4 + vecArea + 4 + 2 * 8 + vec
         + 14 * dq + 14 * 4 + 14 * 4 + 4 + 6 * dq
         + (40 + 4) * 4 + 4 * dq
         + (1 + 2 + 1) * 4 + (6 + 1 + 2 + 1) * 4 + (2 + 1 + 2 + 1) * 4
         + 4 + 4 + 4 + 8 * 4 + 4 + 7 * 4 + _MAX_NAMESIZE
         + 4 + 4 + 4 + 4 + 4
         + blk + 4 + 4 * 4 + str;
}
static constexpr size_t GameMsgSize(size_t txt, size_t vec, size_t vecArea, size_t dq, size_t str, size_t blk, size_t log)
{
    return GameMsgChatLogAt(txt, vec, vecArea, dq, str, blk) + log + 4 + 4 + 0x100 + 0x100 + 4 + 4 + str;
}
static_assert(GameMsgChatLogAt(0x3C, 0x10, 0x10, 0x30, 0x10, 0x10) == 0x710 && GameMsgSize(0x3C, 0x10, 0x10, 0x30, 0x10, 0x10, 0x14C) == 0xA7C, "");
static_assert(offsetof(CGameMsg, m_objChatLog) == GameMsgChatLogAt(sizeof(CTxtMsgSet), sizeof(vector<string>), sizeof(VECTOR_MSGAREAINFO), sizeof(DEQUE_MSGUNIT), sizeof(std::string), sizeof(VECTOR_BLACKNAME))
              && sizeof(CGameMsg) == GameMsgSize(sizeof(CTxtMsgSet), sizeof(vector<string>), sizeof(VECTOR_MSGAREAINFO), sizeof(DEQUE_MSGUNIT), sizeof(std::string), sizeof(VECTOR_BLACKNAME), sizeof(CChatLog)), "");
static_assert(sizeof(DEQUE_MSGUNIT) == sizeof(DEQUE_SHOWINDEX) && sizeof(VECTOR_BLACKNAME) == sizeof(VECTOR_MSGAREAINFO), "");
static_assert(offsetof(BLACKNAME_INFO, strName) == 0 && offsetof(BLACKNAME_INFO, dwData) == sizeof(std::string) && sizeof(BLACKNAME_INFO) == sizeof(std::string) + 4, "");
static_assert(offsetof(MSG_EXTRAINFO, strData) == 0x10 && sizeof(MSG_EXTRAINFO) == 0x10 + sizeof(std::string), "");
static_assert(offsetof(CGameMsg, m_setMsg) == 4 && offsetof(CGameMsg, m_nShowOffsetX) == 4 + sizeof(CTxtMsgSet)
              && offsetof(CGameMsg, m_setAreaInfo) == offsetof(CGameMsg, m_nShowOffsetX) + 4, "");
static_assert(offsetof(CGameMsg, m_nShowExtraLines) == offsetof(CGameMsg, m_setAreaInfo) + sizeof(VECTOR_MSGAREAINFO) && offsetof(CGameMsg, m_posQuery) == offsetof(CGameMsg, m_nShowExtraLines) + 4
              && sizeof(((CGameMsg*)0)->m_posQuery) == 2 * 8 && offsetof(CGameMsg, m_setText68) == offsetof(CGameMsg, m_posQuery) + 2 * 8, "");
static_assert(offsetof(CGameMsg, m_nWarningTime) == offsetof(CGameMsg, m_objChatLog) + sizeof(CChatLog) && offsetof(CGameMsg, m_dwShowWarning) == offsetof(CGameMsg, m_nWarningTime) + 4
              && offsetof(CGameMsg, m_szWarning) == offsetof(CGameMsg, m_nWarningTime) + 8 && sizeof(((CGameMsg*)0)->m_szWarning) == 0x100, "");
static_assert(offsetof(CGameMsg, m_szHoverName) == offsetof(CGameMsg, m_szWarning) + 0x100 && offsetof(CGameMsg, m_usHoverChannel) == offsetof(CGameMsg, m_szHoverName) + 0x100, "");
static_assert(offsetof(CGameMsg, m_nCompatible10000) == offsetof(CGameMsg, m_usHoverChannel) + 4 && offsetof(CGameMsg, m_strNote) == offsetof(CGameMsg, m_nCompatible10000) + 4
              && sizeof(CGameMsg) == offsetof(CGameMsg, m_strNote) + sizeof(std::string), "");
static_assert(std::has_virtual_destructor<CGameMsg>::value && std::has_virtual_destructor<CGameMsgUnit>::value, "");

static_assert(std::is_same<decltype(&CGameMsg::MarkLeaveWordRead), void (CGameMsg::*)(int, const char*, int, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMsg::GetUnreadLeaveWordAmount), int (CGameMsg::*)(const char*, int)>::value, "");

TEST_CLASS(ClientGameMsgHeaders)
{
public:
    TEST_METHOD(CGameMsgUnitIs154hWithVc6Containers)
    {
        Assert::IsTrue(sizeof(CGameMsgUnit) - 3 * sizeof(std::string) - 2 * sizeof(DEQUE_MSGTEXT) == 0x154 - 3 * 0x10 - 2 * 0x30);
        Assert::IsTrue(sizeof(MSGAREA_INFO) - sizeof(std::string) == 0x20 - 0x10);
    }
};
