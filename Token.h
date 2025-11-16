#include<iostream>
#pragma once

enum TokenType{
	LBRACE,
	RBRACE,
	COLON,
	COMMA,
	ID,
	INVALID,
	TRUE,
	FALSE,
	NIL,
	NUMBER,
};

class Token{
	TokenType type;	
	std::string value;
	private:
	public:	
		Token(TokenType type , std::string value); 
		Token(TokenType type , char charvalue);
		Token(TokenType);
		void print() const;
		std::string getvalue() const ;
		TokenType getTokenType();
		std::string realvalue() const ;
};

std::string to_string(TokenType type);
