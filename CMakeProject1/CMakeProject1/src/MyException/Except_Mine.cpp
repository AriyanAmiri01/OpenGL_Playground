// MyException.cpp
#include "MyExcept/Except_Mine.h"
#include <sstream>
#include <exception>
#include <stdexcept>


//////////////////////////////////////////////////////////
/// MY EXCEPTION MANAGEMENT STUFFS
Except_Mine::Except_Mine(int pLine, const char* pFile) noexcept
	:
	line(pLine),
	file(pFile)
{}
const char* Except_Mine::what() const noexcept
{
	std::ostringstream oss;
	oss << "[The Error Type:" << GetType() << "]" << std::endl
		<< "[Description:" << whatBuffer << "]" << std::endl
		<< FinishString() << std::endl;
	whatBuffer = oss.str();
	return whatBuffer.c_str();
}
std::string Except_Mine::FinishString() const noexcept
{
	std::ostringstream oss;
	oss << "[File]:" << std::endl << "[" << file << "]" << std::endl
		<< "[Line]: " << std::endl << "[" << line << "]" << std::endl;
	return oss.str();
}


//////////////////////////////////////////////////////////
/// MY EXCEPTION GETTERS STUFFS
const char* Except_Mine::GetType() const noexcept
{
	return "Ariyan's The Root Based Exception";
}
int Except_Mine::GetLine() const noexcept
{
	return line;
}
const std::string& Except_Mine::GetFile() const noexcept
{
	return file;
}