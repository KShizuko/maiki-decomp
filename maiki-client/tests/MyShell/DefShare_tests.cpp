#include <type_traits>
#include "DefShare.h"

static_assert(sizeof(void*) == 4, "");
static_assert(!std::has_virtual_destructor<CDefShare>::value, "");
static_assert(std::is_same<decltype(&CDefShare::IsActive), BOOL (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::Activate), void (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::Reset), void (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::GetMDefShare), int (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::GetDefShare), int (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::GetMDefMemberID), OBJID (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::GetDefMemberID), OBJID (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::GetDefMemberName), const char* (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::GetMDefMemberName), const char* (CDefShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDefShare::SetShare), void (CDefShare::*)(OBJID, int, OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&DefShareQuery), CDefShare* (*)()>::value, "");
