#include<bits/stdc++.h>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stack>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <valarray>
#include <variant>
#include "Token.h"

using namespace std;


const string A_Z = "abcdefghijklmnopqrstuvwxyz";
//
//parent class for both terminals and non terminals
class symbol{
	public:
	virtual string value() = 0;
		 //abstract value which returns the character
	virtual bool isnonterminal()  = 0;
	virtual bool isterminal() = 0;
	virtual bool isdollar()  = 0;
	virtual bool isepisilon() = 0;
	virtual string realvalue() = 0; //for terminals to get actual value from the token
	virtual TokenType getToken() = 0;
};

class dollar : public symbol{
	string value() override {return "$";}
	string realvalue() override {return "$";}
	bool isnonterminal() override {return false;}
	bool isterminal() override {return false;}
	bool isdollar() override { return true; }
	bool isepisilon() override {return false;}
	TokenType getToken() override { return INVALID; }
};

class episilon : public symbol{ //special class for epison ?? Probably
	public:
		string value() override {return "EPISILON";}
		string realvalue() override {return "EPISILON";}
		bool isnonterminal() override {return false;}
		TokenType getToken() override { return INVALID; }
		bool isterminal() override {return false;}
		bool isdollar() override { return false; }
		bool isepisilon() override {return true;}
};

//terminal class used to construct the terminal
class terminal : public symbol{
	public:
	Token token;
		terminal(Token token) : token(token) {}

		bool operator<(terminal& t2) {
			return token.getTokenType() < t2.token.getTokenType();
		}

		string value() override { 
			return token.getvalue();
		}

		string realvalue() override {
			return token.realvalue();
		}

		TokenType getToken() override { return token.getTokenType(); }
		bool isnonterminal() override {return false;}
		bool isterminal() override {return true;}
		bool isdollar() override { return false; }
		bool isepisilon() override {return false;}
};

//used to construct the non terminals
class nonterminal : public symbol{
	public:
	string character;  
	nonterminal(string character){
		this->character = character;
	}
	bool operator<(const nonterminal t2){
		return character < t2.character;
	}
	string value() override { return character; }
	string realvalue() override { return character; }
	TokenType getToken() override { return INVALID; }
	bool isnonterminal() override {return true;}
	bool isterminal() override {return false;}
	bool isdollar() override { return false; }
	bool isepisilon() override {return false;}
};

class production{
	private:
	shared_ptr<nonterminal> LHS; //always supposed to be a non terminal (probably a better way to design this tbh)
	vector<vector<shared_ptr<symbol>>> RHS; //could a non a terminal aswell , array to support multiple symbols in the RHS of production , should support more than 1 production rule ideally 
	public:
	production(shared_ptr<nonterminal> lhs , vector<vector<shared_ptr<symbol>>> rhs) 
		: LHS(std::move(lhs)),
		RHS(std::move(rhs)) {}

	vector<vector<shared_ptr<symbol>>> getRHS(){
		return RHS;
	}

	void print(){
		cout << LHS->value()<< " -> ";
		for(int i = 0 ; i < RHS.size() ; i++){
			for(auto sym : RHS[i]){
				if(sym->isterminal()){
					cout << to_string(sym->getToken()) << " ";
				}else{
					cout << sym->value() << " ";
				}
			}
			if(i != RHS.size() - 1){
				cout << " | ";
			}
		}
		cout << "\n";
	}
};

struct keycompare {
    bool operator() (const pair<shared_ptr<nonterminal>, shared_ptr<terminal>>& a,
                     const pair<shared_ptr<nonterminal>, shared_ptr<terminal>>& b) const 
    {
        // Compare nonterminal names first
        const auto& a_non = a.first->value();
        const auto& b_non = b.first->value();
        if (a_non < b_non) return true;
        if (a_non > b_non) return false;

        // Compare **token types** only, ignore actual value
        const auto a_type = a.second->getToken();
        const auto b_type = b.second->getToken();
        return a_type < b_type;
    }
};

struct node{
	shared_ptr<symbol> sym;
	vector<node*> children; 
	node(shared_ptr<symbol> s) : sym(s) {}
};

void printTree(node* root , int depth = 0) {
	if(root == nullptr) return;
	for(int i = 0 ; i < depth ; i++){
		cout << "│  ";
	}
	cout << "├─ " << root->sym->value() << "\n";
	for(auto x : root->children){
		printTree(x , depth + 1);
	}
}


map<pair<shared_ptr<nonterminal>, shared_ptr<terminal>>,production , keycompare> getParseTable(){
	//creating a parse table   
	map< pair<shared_ptr<nonterminal>,shared_ptr<terminal>> , production , keycompare> parseTable; //so we can call something like ParseTable[O , '{'] = some production which we we can process during the parse trace  

	//we are raw doggint this shit just for now
	//initiliaze all the non terminals unique_ptr
	auto O = make_shared<nonterminal>("O");
	auto P = make_shared<nonterminal>("P");
	auto PD = make_shared<nonterminal>("P'");
	auto K = make_shared<nonterminal>("K");
	auto A = make_shared<nonterminal>("A");
	auto AD = make_shared<nonterminal>("A'");
	auto KD = make_shared<nonterminal>("K'");
	
	// O -> '{'	P '}'
	auto LBRACEsymbol = make_shared<terminal>(Token(LBRACE, "{"));
	auto RBRACEsymbol = make_shared<terminal>(Token(RBRACE , "}"));
	vector<vector<shared_ptr<symbol>>> Orhs;
	vector<shared_ptr<symbol>> rhs1;
	rhs1.emplace_back(LBRACEsymbol);
	rhs1.emplace_back(P);
	rhs1.emplace_back(RBRACEsymbol);
	Orhs.push_back(std::move(rhs1)); // move the vector rhs1 becomes empty now 
	production Oprod(O, Orhs);
	//Oprod.print();

	//P -> K ':' K P'
	auto COLONsymbol = make_shared<terminal>( Token(COLON , ":"));
	vector<vector<shared_ptr<symbol>>> Prhs;
	rhs1.emplace_back(K);
	rhs1.emplace_back(COLONsymbol);
	rhs1.emplace_back(K);
	rhs1.emplace_back(PD);
	Prhs.push_back(std::move(rhs1));
	production Pprod(P , Prhs);

	//Pprod.print();
	
  // P'->  ',' K ':' K P' | epislon
	auto E = make_shared<episilon>();
	auto COMMAsymbol = make_shared<terminal>( Token(COMMA , ","));
	vector<vector<shared_ptr<symbol>>> PDrhs;
	rhs1.emplace_back(COMMAsymbol);
	rhs1.emplace_back(K);
	rhs1.emplace_back(COLONsymbol);
	rhs1.emplace_back(K);
	rhs1.emplace_back(PD);
	PDrhs.push_back(std::move(rhs1));
	rhs1.emplace_back(E);
	PDrhs.push_back( std::move(rhs1) ); //E is the episilon
	production PDprod(PD , PDrhs);
	//PDprod.print();	

	//K -> ID
	auto IDsymbol = make_shared<terminal>( Token(ID , "IDSymbol") );
	vector<vector<shared_ptr<symbol>>> Krhs;
	rhs1.emplace_back(IDsymbol);
	Krhs.push_back(std::move(rhs1));
	production Kprod(K , Krhs);
	//Kprod.print();
	
	//k -> NUMBER
	auto NUMBERsymbol = make_shared<terminal>( Token(NUMBER , "NUMBERsymbol") );
	vector<vector<shared_ptr<symbol>>> Krhs1;
	rhs1.emplace_back(NUMBERsymbol);
	Krhs1.push_back(std::move(rhs1));
	production Kprod1(K , Krhs1);
	
	// k -> TRUE
	auto TRUEsymbol = make_shared<terminal>( Token(TRUE, "TRUEsymbol") );
	vector<vector<shared_ptr<symbol>>> Krhs2;
	rhs1.emplace_back(TRUEsymbol);
	Krhs2.push_back(std::move(rhs1));
	production Kprod2(K , Krhs2);
	
	//k -> FALSE
	auto FALSEsymbol = make_shared<terminal>( Token(FALSE, "FALSEsymbol") );
	vector<vector<shared_ptr<symbol>>> Krhs3;
	rhs1.emplace_back(FALSEsymbol);
	Krhs3.push_back(std::move(rhs1));
	production Kprod3(K , Krhs3);
	
	//k -> null	
	auto NILsymbol = make_shared<terminal>( Token(NIL, "NILsymbol") );
	vector<vector<shared_ptr<symbol>>> Krhs4;
	rhs1.emplace_back(NILsymbol);
	Krhs4.push_back(std::move(rhs1));
	production Kprod4(K , Krhs4);
	
	//k -> A
	auto OBRACKETsymbol = make_shared<terminal>( Token(OBRACKET , "OBRACKETsymbol") );
	vector<vector<shared_ptr<symbol>>> krhs5;
	rhs1.emplace_back(A);
	krhs5.push_back(std::move(rhs1));
	production Kprod5(K , krhs5);
	
	//A -> [ K' A' ]
	auto CBRACKETsymbol = make_shared<terminal>( Token(CBRACKET , "CBRACKETsymbol") );
	vector<vector<shared_ptr<symbol>>> Arhs;
	rhs1.emplace_back(OBRACKETsymbol);
	rhs1.emplace_back(KD);
	rhs1.emplace_back(AD);
	rhs1.emplace_back(CBRACKETsymbol);
	Arhs.push_back(std::move(rhs1));
	production Aprod(A , Arhs);

	//K' -> ID (for now only ID) 
	vector<vector<shared_ptr<symbol>>> KDrhs;
	rhs1.emplace_back(IDsymbol);
	KDrhs.push_back(std::move(rhs1));
	production KDprod(K , KDrhs);
	
	//A' -> epislion
	vector<vector<shared_ptr<symbol>>> ADrhs;
	rhs1.emplace_back(E);
	ADrhs.push_back(std::move(rhs1));
	production ADprod(AD , ADrhs);

	parseTable.emplace(make_pair(O,LBRACEsymbol) , Oprod); 
	parseTable.emplace(make_pair(P,IDsymbol),Pprod);
	parseTable.emplace(make_pair(PD,COMMAsymbol) , production(PD, { {COMMAsymbol , K , COLONsymbol , K , PD} }));
	parseTable.emplace(make_pair(PD,RBRACEsymbol) , production(PD , { { E } }));
	parseTable.emplace(make_pair(K,IDsymbol) , Kprod);
	parseTable.emplace(make_pair(K,NUMBERsymbol) , Kprod1);
	parseTable.emplace(make_pair(K,TRUEsymbol) , Kprod2);
	parseTable.emplace(make_pair(K,FALSEsymbol) , Kprod3);
	parseTable.emplace(make_pair(K,NILsymbol) , Kprod4);
	parseTable.emplace(make_pair(K , OBRACKETsymbol) , Kprod5);
	parseTable.emplace(make_pair(A , OBRACKETsymbol),Aprod);
	parseTable.emplace(make_pair(KD , IDsymbol), KDprod);
	parseTable.emplace(make_pair(AD , CBRACKETsymbol), production(AD,{ { E } }));
	parseTable.emplace(make_pair(AD,COMMAsymbol) , production(AD,{ {COMMAsymbol , KD , AD} }));
	return parseTable;
}

void printStack(  stack<shared_ptr<symbol>> parseStack ){
	string content = "";
	while(!parseStack.empty()){
		content.insert(0 , parseStack.top()->value() + " ");
		parseStack.pop();
	}
	cout << "stack = [ " << content << " ]\n";
}

struct ASTframe{
	node* token;
	int remaining;
	ASTframe(shared_ptr<symbol> sym , int expected){
		token = new node(sym);
		this->remaining = expected;
	}
	void insertChild(node* child){
		token->children.push_back(child);
		remaining--;
	}
	bool filled() {
		return remaining == 0;
	}
};

/*
bool parseInput( map< pair<shared_ptr<nonterminal> , shared_ptr<terminal>> , production , keycompare> parseTable, vector<Token> input){
	stack<shared_ptr<symbol>> parseStack; //create the stack
	stack<ASTframe> treeStack; //tree stack to generate the parse tree
	auto startingdollar = make_shared<dollar>();
	auto startingO = make_shared<nonterminal>("O");
	// parseStack.push(startingdollar);
	parseStack.push(startingO);
	int curIndex = 0; //store the index of cur input in the input string  
	TokenType curInput =  input[curIndex].getTokenType();
	//printStack(parseStack);
	while(!parseStack.empty()){

		auto stacktop = parseStack.top();
		//special case for epision
		if(stacktop->isepisilon()){
			treeStack.top().insertChild(new node(stacktop)); //insert the special epislon
			while(treeStack.top().filled()){
				auto temp = treeStack.top();
				treeStack.pop();
				treeStack.top().insertChild(temp.token);
			}
			parseStack.pop();
		}

		if(stacktop->isterminal()){
			//if the stack top is terminal and doesnt match with the input its an error
			if(stacktop->getToken() == curInput){ //matches the current input
				//treeStack.top()->children.push_back(new node(parseStack.top())); //push the non terminal as a node in the top of the tree stack 
				treeStack.top().insertChild(new node(parseStack.top()));
				parseStack.pop();
				curIndex++;
				curInput = input[curIndex].getTokenType();


				//clean the tree stack and insert all the filled into their top basicaly
				while(treeStack.top().filled()){
					auto temp = treeStack.top();
					treeStack.pop();
					treeStack.top().insertChild(temp.token);
				}
			}else{
				cout << "failing to compare 2 terminals\n";
				return false; //non terminal does not 
			}

		}
		//
		if(stacktop->isnonterminal()){ //the stacktop is non temrinal  , get the production from the parseTable and check whether it exists or no
			//try to look for parseTable[ nonterminal , terminal ] , throwing an exception in case of an error
			auto nonterminalstacktop = static_pointer_cast<nonterminal>(stacktop); //dynamically casting to ensure that the cast is been checked at runtime and not compile time
			try {
				
				//set up production according to whether curInput is a indentifier 	
				// production& p = (A_Z.find(curInput) != string::npos) ? parseTable.at( make_pair( nonterminalstacktop, make_shared<terminal>(A_Z) ) ): parseTable.at( make_pair( nonterminalstacktop, make_shared<terminal>(curInput) ));

				TokenType curTokenType = input[curIndex].getTokenType();
				production& p = parseTable.at(make_pair( nonterminalstacktop, make_shared<terminal>(curTokenType)) );
				
				//we can be sure that this production has only 1 vector since its LL(1) grammer
				auto rhs = p.getRHS()[0];

				//push the nonterminal on the top of the tree stack	:
				//treeStack.push( new node(parseStack.top()) );
				treeStack.push( ASTframe(parseStack.top() , rhs.size()) );
				
				//pop the top value of the stack
				parseStack.pop();	
				
				//insert the rhs values in the reverse order
				for(int i = rhs.size() - 1; i >= 0 ; i--){
					parseStack.push( rhs[i] );
				}


			} catch(const std::out_of_range& oor){
				return false; // did not find in the parseTable
			}
			//printStack(parseStack);
		}
	}
	printTree(treeStack.top().token);
	return true;
}
*/
pair<bool,node*> parseInput( map<pair<shared_ptr<nonterminal>, shared_ptr<terminal>>, production, keycompare> parseTable , vector<Token> input){

    if(input.empty()){
        cerr << "input empty\n";
        // return false;
    }

    stack<shared_ptr<symbol>> parseStack; // parser symbol stack
    stack<ASTframe> treeStack;            // stack of partially-built AST nodes

    auto startingdollar = make_shared<dollar>();
    auto startingO = make_shared<nonterminal>("O");

    // push start symbol on parseStack
    parseStack.push(startingO);

    treeStack.push( ASTframe(startingdollar, 1) );

    size_t curIndex = 0;
    TokenType curInput = input[curIndex].getTokenType();
		string tokenvalue = input[curIndex].getvalue();

    while(!parseStack.empty()){
        auto stacktop = parseStack.top();
				//debug
				//cout << "current input " << input[curIndex].getvalue() << " ";
				//printStack(parseStack);
				
        // --- epsilon handling ---
        if(stacktop->isepisilon()){
            // attach epsilon node to current frame
            if(treeStack.empty()){
                // defensive: should not happen because we created root, but check anyway
                treeStack.push(ASTframe(startingdollar, 1));
            }
            treeStack.top().insertChild(new node(stacktop));
            parseStack.pop();

            // when top frame is filled, pop it and attach to parent (if parent exists)
            while(!treeStack.empty() && treeStack.top().filled()){
                ASTframe completed = treeStack.top();
                treeStack.pop();

                if(!treeStack.empty()){
                    // attach completed node to parent
                    treeStack.top().insertChild(completed.token);
                } else {
                    // no parent (shouldn't happen with root), keep the completed as root
                    treeStack.push(completed);
                    break;
                }
            }
            continue;
        }

        // --- terminal handling ---
        if(stacktop->isterminal()){
            // make sure we still have input left
            if(curIndex >= input.size()){
                cerr << "unexpected end of input while expecting terminal\n";
                return {false,nullptr};
            }

            if(stacktop->getToken() == curInput){
                // ensure a frame exists to receive this terminal node
                if(treeStack.empty()){
                    treeStack.push(ASTframe(startingdollar, 1));
                }

                treeStack.top().insertChild(new node( make_shared<terminal>( input[curIndex] ))); //get the value from the input token

                parseStack.pop();
                curIndex++;

                // update curInput safely
                if(curIndex < input.size()){
                    curInput = input[curIndex].getTokenType();
                } else {
                    // we've consumed all input tokens; set curInput to a sentinel
                }

                // collapse filled frames up the tree, attaching to parent only if one exists
                while(!treeStack.empty() && treeStack.top().filled()){
                    ASTframe completed = treeStack.top();
                    treeStack.pop();

                    if(!treeStack.empty()){
                        treeStack.top().insertChild(completed.token);
                    } else {
                        // keep completed as root if no parent
                        treeStack.push(completed);
                        break;
                    }
                }
                continue;
            } else {
          //      cout << "failing to compare 2 terminals\n";
                return {false,nullptr};
            }
        }

        // --- nonterminal handling ---
        if(stacktop->isnonterminal()){
            auto nonterminalstacktop = static_pointer_cast<nonterminal>(stacktop);
						
            // make sure we have a valid input token to index parse table
            if(curIndex >= input.size()){
                cerr << "unexpected end of input while expecting a token for nonterminal\n";
								return {false,nullptr};
            }

            try {
                TokenType curTokenType = input[curIndex].getTokenType();
								string actualvalue = input[curIndex].getvalue();
                auto terminalKey = make_shared<terminal>( Token(curTokenType , actualvalue));
                production& p = parseTable.at(make_pair(nonterminalstacktop, terminalKey));

                auto rhs = p.getRHS()[0]; // LL(1) — one alternative

                // push AST frame for this nonterminal; expected children = rhs.size()
                treeStack.push( ASTframe(parseStack.top(), static_cast<int>(rhs.size())) );

                // pop the nonterminal symbol from parse stack and push RHS (reverse)
                parseStack.pop();
                for(int i = (int)rhs.size() - 1; i >= 0; --i){
                    parseStack.push(rhs[i]);
                }
            } catch(const std::out_of_range& oor){
                // no production found for (nonterminal, terminal)
								cout << "no production found for " <<  stacktop->value() << " " << input[curIndex].getvalue() << "\n";
                return {false,nullptr};
            }
            continue;
        }

        // If we reach here, we encountered an unknown symbol type
        cerr << "unknown symbol type on parse stack\n";
        return {false,nullptr};
    }

    // After parsing, the built tree should be the single child of our root frame.
    if(treeStack.empty()){
        cerr << "treeStack empty at end of parse\n";
        return {false,nullptr};
    }

    auto rootFrame = treeStack.top();

    return {true,rootFrame.token->children[0]};
}

vector<Token> tokenize(string input);

//writing a better json value struct
struct JSONValue;

using JSONarray= vector<JSONValue>;

struct JSONValue{
	using Value = std::variant<
		std::nullptr_t,
		bool,
		int,
		double,
		std::string,
		JSONarray
		>;

	Value value;

	JSONValue(string s){
		value = s;
	}
	JSONValue(bool b){
		value = b;
	}
	JSONValue(int i){
		value = i;
	}
	JSONValue(double d){
		value = d;
	}
	JSONValue(nullptr_t n){
		value = n;
	}
	JSONValue(vector<JSONValue> v){
		value = std::move(v);
	}

	void push(JSONValue newvalue){ //push method to push the values
		//ensure value is an vector
		if(holds_alternative<vector<JSONValue>>(value)){
			get<vector<JSONValue>>(value).push_back(std::move(newvalue));
			return;
		}

		vector<JSONValue> arr;
		arr.push_back(std::move(newvalue));
		value = arr;
	}

	string stringify() {
    return std::visit([](auto&& arg) -> string {
        using T = std::decay_t<decltype(arg)>;

        if constexpr (std::is_same_v<T, std::nullptr_t>)
            return "null";

        else if constexpr (std::is_same_v<T, bool>)
            return arg ? "true" : "false";

        else if constexpr (std::is_same_v<T, int>)
            return std::to_string(arg);

        else if constexpr (std::is_same_v<T, std::string>)
            return arg;

        else if constexpr (std::is_same_v<T, std::vector<JSONValue>>) {
					if(arg.empty()) return "[]";
					string arraystring = "[ ";
					bool first = true;
					for(JSONValue x : arg){
						if(!first) arraystring += ", ";
						first = false;
						arraystring += x.stringify();
					}
					arraystring += " ]";
					return arraystring;
        }
        __builtin_unreachable();
    }, value);
	}
};


struct JSONPair{
	string key;
	JSONValue value;
};

//define for evalAd to use evalK
JSONValue evalK(node* k);

void evalAD(node* ad , JSONValue& arr){
	// A'-> COMMA ID | EPISILON
	//episilon production
	if(ad->children[0]->sym->isepisilon()){
		return;
	}
	// AD -> COMMA K' AD
	node* elem = ad->children[1];
	node* tail = ad->children[2];

	arr.push(evalK(elem));
	
	evalAD(tail,arr);
}

JSONValue evalA(node* a){
	// A -> OBRACKET ID A' CBRACKET
	JSONValue arr(vector<JSONValue>{});
		
	node* first = a->children[1];
	node* tail = a->children[2];
	
	arr.push( evalK(first) );
	evalAD(tail, arr);
	return arr;
}

JSONValue evalK(node* k){
	//check if the child is a non terminal (for arrays)
	node* child = k->children[0];
	if(child->sym->isnonterminal()){ //if its a non terminal get the value from the A
		return evalA(child);
	}
	if(child->sym->isterminal()){ //if its a terminal , extract its value from the realvalue field
		TokenType type = child->sym->getToken();
		string value = child->sym->realvalue(); //gets the value in the string 
		switch(type){
			case ID:
				return value; //directly return the value
			case NUMBER:
				return std::stoi(value); //return double 
			case TRUE:
				return true;
			case FALSE:
				return false;
			case NIL:
				return nullptr;
		}
		__builtin_unreachable(); //logically unreachable due to grammer evalK is never called on any other tokentype 
	}
}

vector<JSONPair> eval(node* n){
	string sym = n->sym->value();
	if(sym == "O"){  
		// O -> LBRACE P RBRACE
		return eval(n->children[1]); //eval P
	}

	if(sym == "P"){
		//P -> K COLON K P'
		JSONValue key = evalK(n->children[0]); //key
		string keystring = get<string>(key.value);

		node* secondchild = n->children[2]; 
		auto v = evalK(secondchild); //value
		auto others = eval(n->children[3]); //P'
		others.insert(others.begin(),JSONPair{keystring,v});
		return others; 
	}

	if(sym == "P'"){
		if(n->children[0]->sym->isepisilon()) { //if epison return empty
			return {};
		}
		// P' -> , K COLON K P'
		JSONValue key = evalK(n->children[1]);
		string keystring = get<string>(key.value);

		node* secondchild = n->children[3];
		JSONValue v = evalK(secondchild);
		auto others = eval(n->children[4]);
		others.insert(others.begin(),( JSONPair{keystring,v} ));
		return others;
	}
	//unreachable
	__builtin_unreachable();
}

int main(int argc , char** argv){
	std::ifstream file(argv[1]);
	stringstream buf;
	buf << file.rdbuf();
	string input = buf.str();
	auto tokenstream = tokenize(input);
	auto parseTable = getParseTable();
	//cout << "Created parse Table\n";
	for(auto t : tokenstream){
		 // t.print();
		 // cout << " ";
	}
	vector<JSONPair> JSONdata;
	pair<bool,node*> parseresult = parseInput(parseTable , tokenstream);
	//printTree(parseresult.second);
	auto v = eval(parseresult.second);
	for(auto [key , value] : v){
		cout << key << "-" << value.stringify() << "\n";
	}
}
