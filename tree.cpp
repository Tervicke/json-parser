#include<vector>
#include<iostream>
using namespace std;
struct node{
	int value;
	vector<node*> childred; 
};

void printTree(node* root , string indent = ""){
	if(root == nullptr){
		return;
	}

	cout << indent << "|--" << root->value << "\n";
	for(auto child : root->childred){
		printTree(child , indent + " ");
	}
}

int main(){
	node* root = new node();
	root->value = 10;

	vector<int> v = {1 , 2 , 3};
	for(auto x : v){
		node* temp = new node();
		temp->value=x;
		for(int i = 1 ; i <= x ; i++){
			temp->childred.push_back( new node{x * 5 * i} );
		}
		root->childred.push_back(temp);
	}
	printTree(root);
}
