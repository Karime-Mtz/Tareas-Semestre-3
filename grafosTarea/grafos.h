// Karime Martínez 
// 11/23//2026

#ifndef Graph_H_
#define Graph_H_

#include <string>
#include <stdio.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <algorithm>

using namespace std;


class Graph {
private:
		int edgesList;
		int edgesMat;
		int nodes;
    vector<int> *adjList; //  lista de conexiones
		int *adjMatrix;
		//vector<Type> *vect = new vector<Type>

public:
		Graph(int);
		Graph();
		void addEdgeAdjList(int, int);
		void addEdgeAdjMatrix(int, int);
		string printAdjList();
		string printAdjMat();
		string printAdjMat_clean();
		string DFS(int, int);
		string depthHelper(int, int, stack<int>&, list<int>&, vector<vector<int>>&);
		string BFS(int, int);
		string breadthHelper(int, int, queue<int>&, list<int>&, vector<vector<int>>&);
		string print_visited(list<int>);
		string print_path(vector<vector<int>>&,int ,int);
		bool contains(list<int>, int);
		void sortAdjList();
		void loadGraphList(string, int);
		void loadGraphMat(string, int, int);
};


void Graph::loadGraphList(string name, int a){
	adjList = new vector<int>[a];
	nodes = a;
	stringstream ss(name);
	string pair;
	while (ss >> pair) {
		int comma = pair.find(',');
		int u = stoi(pair.substr(1, comma - 1));
		int v = stoi(pair.substr(comma + 1, pair.size() - comma - 2));
		addEdgeAdjList(u, v);
	}
	sortAdjList();
}

void Graph::loadGraphMat(string name, int a, int b){
	adjMatrix = new int [a*b];
	nodes = a;
	for (int i = 0; i < a*b; i++)
		adjMatrix[i] = 0;

	stringstream ss(name);
	string pair;
	while (ss >> pair) {
		int comma = pair.find(',');
		int u = stoi(pair.substr(1, comma - 1));
		int v = stoi(pair.substr(comma + 1, pair.size() - comma - 2));
		addEdgeAdjMatrix(u, v);
	}
}

Graph::Graph() {
	edgesList = edgesMat = 0;
}

Graph::Graph(int n) {
	nodes = n;
	adjList = new vector<int>[nodes];
	// la matriz ya no se ve en cuadrícula sino como una fila larga de números en el RAM
	adjMatrix = new int [nodes*nodes];
	for (int i = 0; i < nodes*nodes; i++)
		adjMatrix[i] = 0;
	edgesList = edgesMat = 0;
}

// push back es una lista dentro de cada elemento de la lista adjList
void Graph::addEdgeAdjList(int u, int v){
	// esta dos veces porque es bidireccional
	adjList[u].push_back(v);
	adjList[v].push_back(u);
	// lleva un conteo que se asegura que vas bien
	edgesList++;
}

void Graph::addEdgeAdjMatrix(int u, int v){
	adjMatrix[u*nodes+v] = 1;
	adjMatrix[v*nodes+u] = 1;
	edgesMat++;
}

// lista de conexiones
string Graph::printAdjList(){
	  stringstream aux;
		for (int i = 0; i < nodes; i++){
	        aux << "vertex "
	             << i << " :";
	        for (int j = 0; j < adjList[i].size(); j ++){
							 aux << " " << adjList[i][j];
					}
	        aux << " ";
    }
		return aux.str();

}

// este sort es para la tarea, para que la lista interna tenga el mismo orden y nos den
// los mismos resultados
void Graph::sortAdjList(){
	for (int i = 0; i < nodes; i++)
		sort(adjList[i].begin(),adjList[i].end());
}

string Graph::printAdjMat(){
	stringstream aux;
	for (int i = 0; i < nodes; i++){
	   for (int j = 0; j < nodes; j++){
			 aux << adjMatrix[i*nodes+j] << " ";
		 }
  }
	return aux.str();
}

string Graph::printAdjMat_clean(){
	stringstream aux;
	aux << "\n nodes \t|";
	for (int i = 0; i < nodes; i++){
			aux << "\t" << i ;
	}
	aux << "\n";
	for (int i = 0; i < nodes; i++){
			aux << "__________";
	}
	aux << "\n";
	for (int i = 0; i < nodes; i++){
		 aux << i << "\t|";
	   for (int j = 0; j < nodes; j++){
			 aux << "\t" << adjMatrix[i*nodes+j];
		 }
	   aux << "\n";
  }
	return aux.str();
}

// a = origen hijos
// checo a == destino
// stack.push(a)
// visited.add(a)
string Graph::DFS(int start, int goal) {
	stack<int> st;
	list<int> visited;
	vector<vector<int>> paths(nodes, vector<int>(1, -1));

	st.push(start);
	return depthHelper(start, goal, st, visited, paths);
}

string Graph::depthHelper(int current,
							int goal,
							stack<int> &st,
							list<int> &visited,
							vector<vector<int>> &paths) {
	if (st.empty()) {
		return " node not found";
	}

	int node = st.top();
	st.pop();

	if (!contains(visited, node)) {
		visited.push_back(node);
		if (node == goal) {
			stringstream aux;
			aux << print_visited(visited) << print_path(paths, current, goal);
			return aux.str();
		}

		for (int i = 0; i < adjList[node].size(); i++) {
			int next = adjList[node][i];
			if (!contains(visited, next)) {
				paths[next][0] = node;
				st.push(next);
			}
		}
	}

	if (!st.empty()) {
		return depthHelper(current, goal, st, visited, paths);
	}
	return " node not found";
}

// se hace el setup y se imprime la respuesta
string Graph::BFS(int start, int goal) {
	queue<int> qu;
	list<int> visited;
	vector<vector<int>> paths(nodes, vector<int>(1, -1));

	qu.push(start);
	return breadthHelper(start, goal, qu, visited, paths);
}

// función con el proceso recursivo
string Graph::breadthHelper(int current,
								int goal,
								queue<int> &qu,
								list<int> &visited,
								vector<vector<int>> &paths) {
	if (qu.empty()) {
		return " node not found";
	}

	int node = qu.front();
	qu.pop();

	if (!contains(visited, node)) {
		visited.push_back(node);
		if (node == goal) {
			stringstream aux;
			aux << print_visited(visited) << print_path(paths, current, goal);
			return aux.str();
		}

		for (int i = 0; i < adjList[node].size(); i++) {
			int next = adjList[node][i];
			if (!contains(visited, next) && paths[next][0] == -1) {
				paths[next][0] = node;
				qu.push(next);
			}
		}
	}

	if (!qu.empty()) {
		return breadthHelper(current, goal, qu, visited, paths);
	}
	return " node not found";
}


bool Graph::contains(list<int> ls, int node){
		list<int>::iterator it;
		it = find(ls.begin(), ls.end(), node);
		if(it != ls.end())
			return true;
		else
			return false;
}

string Graph::print_visited(list<int> q){
	stringstream aux;
	aux << "visited: ";
	while (!q.empty()){
    aux << q.front() << " ";
    q.pop_front();
  }
	return aux.str();
}

string Graph::print_path(vector<vector <int>> &path, int start, int goal){
	int node =  path[goal][0];
	stack<int> reverse;
	reverse.push(goal);
	stringstream aux;
	aux  << "path:";
	while (node != start) {
		reverse.push(node);
    node = path[node][0];
  }
	reverse.push(start);
	while (!reverse.empty()) {
		aux << " " << reverse.top() ;
		reverse.pop();
  }
	return aux.str();
}
#endif 
