#include<iostream>
#include<vector>
#include"tokenizer.h"
using namespace std;

vector<Tokenizer::Token> 
Tokenizer::tokenize(const string& input)
{
	//PC，用于跟踪在代码中的位置
	size_t current = 0;
	vector<Token> tokens;

	//循环处理byte流，输出并存储tokens
	while (current < input.size())
		{
			char c = input[current];

			//左括号
			if (c == '(')
			{
				tokens.push_back({ "paren","(" });
				current++;
				continue;
			}

			//右括号
			if (c == ')')
			{
				tokens.push_back({ "paren",")" });
				current++;
				continue;
			}

			//空白字符
			if (isspace(static_cast<unsigned char>(c)))	//空格符的存在是为了分割字符，但是实际上并不需要，在tokenize阶段就将其舍弃
			{
				current++;
				continue;
			}

			//数字
			if (isdigit(static_cast<unsigned char>(c)))
			{
				string value;  //捕捉一个数字序列

				while (current < input.size() && isdigit(static_cast<unsigned char>(input[current])))
				{
					value += input[current];
					current++;
				}

				tokens.push_back({"number",value});
				continue;
			}

			//字符串
			if (c == '"')
			{
				string value;
				current++;  //跳过开头的引号

				while (current < input.size() && input[current] != '"')
				{
					value += input[current];
					current++;
				}
				if (current >= input.size())
					throw runtime_error("Unterminated string.");

				current++;  //跳过结尾的引号

				tokens.push_back({ "string",value });
				continue;
			}

			//标识符
			if (isalpha(static_cast<unsigned char>(c)))
			{
				string value;

				while (current < input.size() && isalpha(static_cast<unsigned char>(input[current]))) //这里的标识符只能全字母组成
				{
					value += input[current];
					current++;
				}

				tokens.push_back({ "name",value });
				continue;
			}

			throw runtime_error("Unknown character" + c);
		}

	return tokens;
}