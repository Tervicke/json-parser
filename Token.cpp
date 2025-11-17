#include "Token.h"
using namespace std;
std::string to_string(TokenType t){
	switch(t) {
			case LBRACE: return "LBRACE";
			case RBRACE: return "RBRACE";
			case COLON:  return "COLON";
			case COMMA:  return "COMMA";
			case ID: return "ID";
			case TRUE: return "TRUE";
			case FALSE: return "FALSE";
			case NUMBER: return "NUMBER";
			case NIL: return "NIL";
			case OBRACKET: return "OBRACKET";
			case CBRACKET: return "CBRACKET";//closing bracket
			default: return "invalid";
	}
}
Token::Token(TokenType type , std::string value) : type(type) , value(value) {} //constructor for id string character

Token::Token(TokenType type , char charvalue){ //other tokens
		this->type = type;
		this->value = std::string(1,charvalue);
}
Token::Token(TokenType type){
	this->type = type;
}
void Token::print() const {
	cout << to_string(type) << "(" << value << ")"<< "\n";
}
string Token::getvalue() const {
	return to_string(type) + "(\"" + value + "\")";
}

string Token::realvalue() const {
	return value;
}

TokenType Token::getTokenType(){
	return type; 
}
