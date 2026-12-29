#include <cstddef>
#include <type_traits>
#include "Quiz.h"

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(QUIZ_MODE) == 0xC && offsetof(QUIZ_MODE, dwDuration) == 0x4 && offsetof(QUIZ_MODE, dwBegin) == 0x8, "");
static_assert(sizeof(QUIZ_TIME) == 0xC, "");
static_assert(offsetof(QUIZ_RECORD, dwData4) == 0x4 && offsetof(QUIZ_RECORD, strText) == 0x8, "");
static_assert(offsetof(QUIZ_INFO, strName) == 0x4, "");
static_assert(std::is_abstract<IQuiz>::value && std::is_base_of<IQuiz, CQuiz>::value, "");
static_assert(!std::has_virtual_destructor<CQuiz>::value, "");
static_assert(std::is_same<decltype(&CQuiz::AddData), void (CQuiz::*)(void*, QUIZ_MODE)>::value, "");
static_assert(std::is_same<decltype(&CQuiz::PopData), void* (CQuiz::*)()>::value, "");
static_assert(std::is_same<decltype(&CQuiz::GetMode), QUIZ_MODE* (CQuiz::*)()>::value, "");
static_assert(std::is_same<decltype(&CQuiz::SetDataA8), void (CQuiz::*)(DWORD, int)>::value, "");
static_assert(std::is_same<decltype(&CQuiz::SendAction3), void (CQuiz::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CQuiz::SetText), void (CQuiz::*)(const QUIZ_TEXT&)>::value, "");
static_assert(std::is_same<decltype(&CQuiz::SetInfo), void (CQuiz::*)(const QUIZ_INFO*, int)>::value, "");
static_assert(std::is_same<decltype(&CQuiz::GetInfo), QUIZ_INFO* (CQuiz::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CQuiz::ClearInfo), void (CQuiz::*)(int)>::value, "");
static_assert(std::is_same<decltype(&QuizQuery), IQuiz* (*)()>::value, "");
