// FreeExcept.cpp
#include "MyExcept/Except_Free.h"

////////////////////////////////////////////////////////////////////
/// FREE EXCEPTION MANAGEMENT STUFFS
Except_Free::Except_Free(std::string xWhat, int xLine, const char* xFile)
	:
	Except_Mine(xLine, xFile)
{
	whatBuffer = xWhat;
}
const char* Except_Free::GetType() const noexcept
{
	return "Free window Exception";
}