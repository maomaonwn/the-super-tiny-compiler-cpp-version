#pragma once
#include <string>
#include "tokenizer.h"
#include "parser.h"
#include "transformer.h"
#include "traverser.h"
#include "code_generator.h"

/// <summary>
/// Compiler类：所有的编译过程都被封装进了此类。
/// </summary>
class Compiler
{
public:
	static std::string compile(const std::string& input);
};