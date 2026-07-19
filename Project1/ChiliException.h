#pragma once
#include <exception>
#include <string>

class ChiliException :public std::exception
{
public:
	ChiliException(int line, const char* file)noexcept;
	const char* what() const noexcept override;//标准接口
	virtual const char* GetType() const noexcept;
	int GetLine() const noexcept;
	const std::string& GetFile() const noexcept;
	std::string GetOriginString() const noexcept;
private:
	int line;//出错的行数
	std::string file;//出错的文件
protected:
	mutable std::string whatBuffer;
};