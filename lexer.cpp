#include<bits/stdc++.h>
#include <stdexcept>
#include "Token.h"
using namespace std;

TokenType tryWord(string input , int idx , string matchword , TokenType matched){
	if (idx + matchword.size() > input.size()) return INVALID;
	cout << input.substr(idx , matchword.size()) <<  matchword << "\n";
	if( input.substr(idx , matchword.size()) == matchword){
		return matched; 
	}
	return INVALID;
}
vector<Token> tokenize(string input){
	vector<Token> tokens;
	map<int,TokenType> tokenmap = {
		{'{',LBRACE},
		{'}',RBRACE},
		{':',COLON},
		{',',COMMA},
	};
	bool startid = false;
	string id = "";
	for(int i = 0 ; i < input.size() ; i++){
		char c = input[i];
		
		//check if we want to start or close a id
		if(c == '\"'){
			if(startid){ //push the id as a new token
				tokens.push_back( Token(ID , id) );
				id = "";
				startid = false;
			}else{
				startid = true;
			}
			continue;
		}

		//a part of id
		if(startid){
			id += c;
			continue;
		}

		//consume whitespaces
		if(input[i] == 0x20 || c == 0x09 || c ==0x0A || c == 0x0D){
			continue;
		}

		try { //see if the char is in the tokenmap and can be inserted directly
			TokenType type = tokenmap.at(c);
			tokens.push_back( Token(type, c) );
		} catch (const out_of_range& oor){
			//do nothing could not find try other keywords next below
		}

		if(c == 't'){
			cout << "reaching here\n";
			auto type = tryWord(input , i , "true" , TRUE) ;
			tokens.push_back( Token(type , "true"));
			i+=4;
		}
		if(c == 'f'){
			auto type =  tryWord(input , i , "false" , FALSE);
			tokens.push_back( Token(type , "false"));
			i+=5;
		}
		if(c == 'n'){
			auto type =  tryWord(input , i , "null" , NIL);
			tokens.push_back( Token(type , "null"));
			i+=4;
		}

		if(c >= '0' && c <= '9'){ //scan numbers
			string num = "";
			while(i < input.size()){
				char c = input[i];
				if((c >= '0' && c <= '9') || c == '.'){
					num += c;
					i++;
				}else{
					break;
				}
			}
			tokens.push_back( Token(NUMBER , num) );
			i--; //adjust for the outer loop 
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
