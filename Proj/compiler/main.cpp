#include<iostream>
#include"tokenizer.h"

using namespace std;

int main()
{
	string input = "(add 123 (concat \"foo\" \"bar\"))";

	Tokenizer lexer;
	auto tokens = lexer.tokenize(input);

	for (const auto& t : tokens)
	{
		cout << "Type: " << t.type << " Value: " << t.value << endl;
	}

	return 0;
}