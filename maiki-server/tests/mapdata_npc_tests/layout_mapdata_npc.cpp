#include <windows.h>
#include <stddef.h>
#include <vector>
#include "BaseFunc.h"
#include "MyHeap.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "Cell.h"
#undef	private
#undef	protected

static_assert(offsetof(CCell, m_idxLayer) == 0x00, "");
static_assert(offsetof(CCell, m_nAlt2Mask) == 0x02, "");
static_assert(offsetof(CCell, m_nCountFlag) == 0x04, "");
static_assert(sizeof(CCell) == 0x05, "");
#endif
