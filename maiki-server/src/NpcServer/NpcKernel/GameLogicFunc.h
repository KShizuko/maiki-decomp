#if !defined(GAMELOGICFUNC_H)
#define GAMELOGICFUNC_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "I_Role.h"

bool	TestEffect(const EFFECT_SET& setEffect, int nEffect);
int		GetEffectByStatus(int nStatus);

#endif