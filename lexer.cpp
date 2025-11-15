#include<bits/stdc++.h>
#include <stdexcept>
#include "Token.h"
using namespace std;


vector<Token> tokenize(string input){
	vector<Token> tokens;
	map<char,TokenType> tokenmap = {
		{'{',LBRACE},
		{'}',RBRACE},
		{':',COLON},
		{',',COMMA},
	};
	bool startid = false;
	string id = "";
	for(int i = 0 ; i < input.size() ; i++){
		if(input[i] == ' ' || input[i] == '\n'){
			continue;
		}

		if(input[i] == '\"'){

			if(startid){ //push the id as a new token
				tokens.push_back( Token(ID , id) );
				id = "";
				startid = false;
			}else{
				startid = true;
			}

			continue;

		}

		if(startid){
			id += input[i];
			continue;
		}

		try { //see if the char is in the tokenmap and can be inserted directly
			TokenType type = tokenmap.at( input[i] );
			tokens.push_back( Token(type, input[i]) );
		} catch (const out_of_range& oor){
			cout << "error occured\n";
			return tokens;
		}

	}
	return tokens;
}
/*
int main(){
	string input = " { \"name\" : \"amey\" } ";
	cout << input << "\n";
	auto tokens = tokenize(input);
	for(auto t : tokens){
		t.print();
	}
}
*/
