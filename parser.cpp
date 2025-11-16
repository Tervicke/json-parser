#include<bits/stdc++.h>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <stack>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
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
	virtual TokenType getToken() = 0;
};

class dollar : public symbol{
	string value() override {return "$";}
	bool isnonterminal() override {return false;}
	bool isterminal() override {return false;}
	bool isdollar() override { return true; }
	bool isepisilon() override {return false;}
	TokenType getToken() override { return INVALID; }
};

class episilon : public symbol{ //special class for epison ?? Probably
	public:
		string value() override {return "EPISILON";}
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
	auto COMMAsymbol = make_shared<terminal>( Token(COMMA , ":"));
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

	//K -> [a-z]
	auto IDsymbol = make_shared<terminal>( Token(ID , "IDSymbol") );
	vector<vector<shared_ptr<symbol>>> Krhs;
	rhs1.emplace_back(IDsymbol);
	Krhs.push_back(std::move(rhs1));
	production Kprod(K , Krhs);
	//Kprod.print();

	parseTable.emplace(make_pair(O,LBRACEsymbol) , Oprod); 
	parseTable.emplace(make_pair(P,IDsymbol),Pprod);
	parseTable.emplace(make_pair(PD,COMMAsymbol) , production(PD, { {COMMAsymbol , K , COLONsymbol , K , PD} }));
	parseTable.emplace(make_pair(PD,RBRACEsymbol) , production(PD , { { E } }));
	parseTable.emplace(make_pair(K,IDsymbol) , Kprod);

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
bool parseInput( map<pair<shared_ptr<nonterminal>, shared_ptr<terminal>>, production, keycompare> parseTable , vector<Token> input){

    if(input.empty()){
        cerr << "input empty\n";
        return false;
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
                return false;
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
                cout << "failing to compare 2 terminals\n";
                return false;
            }
        }

        // --- nonterminal handling ---
        if(stacktop->isnonterminal()){
            auto nonterminalstacktop = static_pointer_cast<nonterminal>(stacktop);
						
            // make sure we have a valid input token to index parse table
            if(curIndex >= input.size()){
                cerr << "unexpected end of input while expecting a token for nonterminal\n";
                return false;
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
								cout << "no production found" << "\n";
                return false;
            }
            continue;
        }

        // If we reach here, we encountered an unknown symbol type
        cerr << "unknown symbol type on parse stack\n";
        return false;
    }

    // After parsing, the built tree should be the single child of our root frame.
    if(treeStack.empty()){
        cerr << "treeStack empty at end of parse\n";
        return false;
    }

    // If the root dollar still has the real tree as its only child, print that child.
    auto rootFrame = treeStack.top();
    if(rootFrame.token && !rootFrame.token->children.empty()){
        printTree(rootFrame.token->children[0]); // print real root (not the dollar)
    } else {
        printTree(rootFrame.token);
    }

    return true;
}

vector<Token> tokenize(string input);

int main(){
	/*
	for(auto p : parseTable){
		p.second.print();
	while(!treeStack.empty()){
		cout << treeStack.top().token->sym->value() << "\n";
		treeStack.pop();
	}
	}
	try{
		production& p = parseTable.at( make_pair( make_shared<nonterminal>("P'"), make_shared<terminal>(RBRACE)) );
		p.print();
	}catch(std::out_of_range& oor){
		cout << "not found!!\n";
	}
	*/
	std::ifstream file("test.json");
	stringstream buf;
	buf << file.rdbuf();
	string input = buf.str();
	cout << "input is " << input << "\n";
	auto tokenstream = tokenize(input);
	for(auto t : tokenstream){
		t.print();
	}
	auto parseTable = getParseTable();
	cout << "Created parse Table\n";
	bool parsed = parseInput(parseTable , tokenstream);
	if(parsed){
		cout << "PARSED!!!! INPUT " <<input <<" sucessfully \n";
	}else{
		cout << "could not parse error\n";
	}
}
//
// simple json grammer
/*
*/
