#include "Token.h"
using namespace std;
std::string to_string(TokenType t){
	switch(t) {
			case LBRACE: return "LBRACE";
			case RBRACE: return "RBRACE";
			case COLON:  return "COLON";
			case COMMA:  return "COMMA";
			case ID: return "ID";
			default: return "invalid";
	}
}
std::string to_value(TokenType t){
	switch(t) {
			case LBRACE: return "{";
			case RBRACE: return "}";
			case COLON:  return ":";
			case COMMA:  return ",";
			case ID: return "defaultID";
			default: return "invalid";
	}
}


Token::Token(TokenType type , std::string value) : type(type) , value(value) {} //constructor for id string character

Token::Token(TokenType type , char charvalue){ //other tokens
		this->type = type;
		this->value = std::string(1,charvalue);
}

void Token::print() const {
	cout << to_string(type) << "(" << value << ")"<< "\n";
}
string Token::getvalue() const {
	if(type == ID){ //read the actual value
		return to_string(type) + "(\"" + value + "\")";
	}
	return to_string(type) + "(" + to_value(type) + ")";
}

TokenType Token::getTokenType(){
	return type; 
}
