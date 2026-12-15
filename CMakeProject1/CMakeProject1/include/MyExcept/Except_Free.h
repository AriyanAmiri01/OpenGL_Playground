#pragma once
#include "MyExcept/Except_Mine.h"


class Except_Free : public Except_Mine
{
	using Except_Mine::Except_Mine;
public:
	Except_Free(std::string xWhat, int xLine, const char* xFile);
	virtual const char* GetType() const noexcept;
};

#define EXCEPT_FREE(x)  throw Except_Free(x, __LINE__, __FILE__)
