#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <utility>
#include <limits>
#include <queue>
#include <stack>
#include <fstream>

using namespace std ;

class Node{
	private :
		string name ; 
		float length ;
		Node* next ;
		public :
		Node(){
			name = "" ;
			length = 0 ;
			next = NULL ;
		}
		friend class Graph ;
		friend class User ;
};
class Graph{
	private :
		vector <Node*> adjList ;
	public :
		void addLocation(){
			
			cout << "location's name : " ;
			string name ;
			getline( cin , name ) ;
			
			Node* newNode = new Node ;
			newNode->name = name ;
			adjList.push_back(newNode) ;
		}
		
		void addRoad(){
			cout << "from : " ;
			string from ;
			getline(cin , from) ;
			
			cout << "to : " ;
			string to ; 
			getline(cin , to ) ;
			
			cout << "enter road's length : " ;
			float length ;
			cin >> length ;
			cin.ignore() ;
			
			int i , j ;
			for( i = 0 ; i < adjList.size() ; i++ ){
				if( adjList[i]->name == from ){
					break ;
				}
			}
			
			for( j = 0 ; j < adjList.size() ; j++ ){
				if( adjList[j]->name == to ){
					break ;
				}
			}
			
			if( i == adjList.size() || j == adjList.size() ){
				cout << "not found ! " << endl ;
				return ;
			}
			
			Node* temp = new Node ;
			temp->name = adjList[j]->name ;
			temp->length = length ;
			
			Node* curr ; 
			for( curr = adjList[i] ; curr->next != NULL ; curr = curr->next ){
				if(curr->name == temp->name ){
					cout << "error ! " << endl ;
					return ;
				}
			}
			if(curr->name == temp->name ){
				cout << "error ! " << endl ;
				return ;
			}
			curr->next = temp ;
    	}
    	
    	void dijkstra(string sourceName , string targetName , vector<pair<string,float>>& path ){
    	int n = adjList.size();
        vector<float> dist(n, numeric_limits<float>::max());
        vector<int> prev(n, -1);
        vector<bool> visited(n, false);


        	int i , j ;
			for( i = 0 ; i < adjList.size() ; i++ ){
				if( adjList[i]->name == sourceName ){
					break ;
				}
			}
			
			for( j = 0 ; j < adjList.size() ; j++ ){
				if( adjList[j]->name == targetName ){
					break ;
				}
			}
			
	    if( i == adjList.size() || j == adjList.size() ){
				cout << "not found ! " << endl ;
				return ;
			}
        int sourceIdx = i;
        int targetIdx = j;

        dist[sourceIdx] = 0;
        
        priority_queue<pair<float, int>, vector<pair<float, int>>, greater<>> pq;
        pq.push({0, sourceIdx});

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (visited[u])
                continue;
            visited[u] = true;

            Node* curr = adjList[u]->next; 

            while (curr != NULL ) {
            	int k ;
            	for(  k = 0 ; k < adjList.size(); k++ )
            	      if( adjList[k]->name == curr->name ) 
            	          break ;
                int v = k ;
                if (v != -1 && dist[u] + curr->length < dist[v]) {
                    dist[v] = dist[u] + curr->length;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
                curr = curr->next;
            }
        }

        
        if (dist[targetIdx] == numeric_limits<float>::max()) {
            cout << "No path found from " << sourceName << " to " << targetName << ".\n";
        } 
		else {
            cout << "Shortest distance: " << dist[targetIdx] << endl;
            cout << "Path: ";
            
            for (int at = targetIdx; at != -1; at = prev[at])
                path.push_back(make_pair(adjList[at]->name , dist[at] ));
                
            for (int i = path.size() - 1; i >= 0; --i) {
                cout << path[i].first ;
                if (i > 0) cout << " -> ";
            }
            cout << endl;
        }
    }
    friend class File ;
    friend class User ;
};

class TreeNode{
	public :
		vector <pair<string,float>> path ;
		TreeNode* left ; 
		TreeNode* right ;
		TreeNode(){
			left = right = NULL ;
		}
	friend class User ;
};
class Tree{
	private :
		TreeNode* root ;
	public :
		Tree() : root(NULL){}
		
		void insert(vector <pair<string,float>> path ){
			TreeNode* newNode = new TreeNode ;
			
			newNode->path = path ;
			
			if(root == NULL ){
				root = newNode ; 
				return ;
			}
			
			TreeNode* curr = root ;
			while(1){
				if( curr->path[0].first > newNode->path[0].first && curr->left != NULL){
					curr = curr->left ;
                    continue ;
				}
				else if(curr->path[0].first > newNode->path[0].first && curr->left == NULL ){
					curr->left = newNode ;
					return ;
				}
				if ( curr->path[0].first < newNode->path[0].first && curr->right != NULL ){
					curr = curr->right ;
					continue ;
				}
				else if( curr->path[0].first < newNode->path[0].first && curr->right == NULL ){
					curr->right = newNode ;
					return ;
				}
				if( curr->path[0].first == newNode->path[0].first ){
					int flag = 0 ;
					int min ;
					if( newNode->path.size() >= curr->path.size() ) min = curr->path.size() ;
					else  min = newNode->path.size() ;
					
					for( int i = 0 ; i < min ; i++ ){
						if( curr->path[i] > newNode->path[i] ){
							curr = curr->left ;
							flag = 1 ;
							break ;
						}
						else if( curr->path[i].first < newNode->path[i].first ){
							curr = curr->right ;
							flag = 1 ;
							break ;
						}
					}
						if(flag != 1){
                           if(newNode->path.size() > curr->path.size()) {
                                if(curr->right == NULL) {
                                      curr->right = newNode;
                                                            } 
	                                        	else {
                                                  curr = curr->right;
                                          }
                                        }
                        else if(newNode->path.size() < curr->path.size()) {
                             if(curr->left == NULL) {
                                curr->left = newNode;
                                        } 
		                      else {
                            curr = curr->left;
                          }
                        }
                              else {
                                     return;
                       }
                   }

				}
			}
		}
		
		vector<pair<string,float>> search(string sourceName , string targetName ){
			    TreeNode* curr = root ;
			    while(1){
			    	if( curr == NULL ){
			    		cout << "not found ! " << endl ;
			    		vector<pair<string,float>> garbage ;
			    		garbage.push_back(make_pair("error",-1)) ;
			    		return  garbage ;
					}
			    	if( curr->path[0].first > sourceName ){
			    		curr = curr->left ;
			    		continue ;
					}
					if( curr->path[0].first < sourceName ){
						curr = curr->right ;
						continue ;
					}
					if( curr->path[0].first == sourceName )
					    break ;
				}
				
			   return dfs( curr , targetName) ;
 		}
 		vector<pair<string,float>> dfs(TreeNode* curr , string targetName ){
 			stack <TreeNode*> s ;
 			s.push(curr) ;
 			while(!s.empty()){
               curr = s.top() ;
               s.pop() ;
               
               if(curr->path.back().first == targetName ) return curr->path ;
               
               if( curr->right != NULL ) s.push(curr->right) ;
               if( curr->left != NULL ) s.push(curr->left) ;
			 }
			 
			 vector<pair<string,float>> garbage ;
			 garbage.push_back(make_pair("error",-1)) ;
			 return garbage ;
         }
       	friend class User ;
};

class User{
	private :
		string userName ;
		string password ;
		Graph graph ;
		Tree tree ; 
    public :
    	User(Graph g , Tree t ) : graph(g) , tree(t) {}
        bool signUp(vector <User> user ){
    		cout << "Please enter your userName : " ; 
    		fflush(stdin) ;
    		string value1 ;
    		getline( cin , value1 ) ;
    		
    		cout << "Please enter your password : " ;
    		string value2 ;
    		getline( cin , value2 ) ;
    		
    		if(isExist(user , value1 , value2 )){
    		userName = value1 ;
    		password = value2 ;
    		return true ;
			}
			else{
				cout << "this user is already exist ! " << endl ;
				return false ;
			}
			
    	   
		}
		friend bool isExist(vector <User> user , string userName , string password ){
			 for( int i = 0 ; i < user.size() ; i++ )
			    if( user[i].userName == userName && user[i].password == password )
			          return false ;
			          
			          return true ;
		}
	   string getUserName(){
	   	return userName ;
	   }
	   string getPassword(){
	   	return password ;
	   }
	   Graph& getGraph(){
	   	return graph ;
	   }
	   Tree& getTree(){
	   	return tree ;
	   }
	   friend User signIn( vector<User> users , Graph g , Tree t );
       friend class File ;
};

int main() {
    vector<User> users;
    Graph graph;
    Tree tree;
    int flag = 1;
    int currentUserIndex = -1;
 
    while (1) {
        if (flag) {
            flag = 0;
            cout << "1-> sign up " << endl << "2-> sign in\n";
            int ch;
            bool loggedIn = false;

            while (!loggedIn) {
                cin >> ch;
                cin.ignore();
                switch (ch) {
                    case 1: {
                        User newUser(graph, tree);
                        if (newUser.signUp(users)) {
                            users.push_back(newUser);
                            currentUserIndex = users.size() - 1;
                            loggedIn = true;
                        }
                        break;
                    }
                    case 2: {
                        User temp = signIn(users, graph, tree);
                        if (temp.getUserName() != "userName or password is incorrect ! ") {
                            for (int i = 0; i < users.size(); i++) {
                                if (users[i].getUserName() == temp.getUserName() &&
                                    users[i].getPassword() == temp.getPassword()) {
                                    currentUserIndex = i;
                                    loggedIn = true;
                                    break;
                                }
                            }
                        } else {
                            cout << "Username or password is incorrect.\n";
                        }
                        break;
                    }
                    default:
                        cout << "Please enter a valid command!\n";
                        break;
                }
            }
        }

        cout << "1 -> add location" << endl 
             << "2 -> add road" << endl
             << "3 -> find shortest path" << endl
             << "4 -> sign out" << endl ;

        int ch2;
        cin >> ch2;
        cin.ignore();

        switch (ch2) {
            case 1: {
                users[currentUserIndex].getGraph().addLocation();
                break;
            }
            case 2: {
                users[currentUserIndex].getGraph().addRoad();
                break;
            }
            case 3: {
                string from, to;
                cout << "from: ";
                getline(cin, from);
                cout << "to: ";
                getline(cin, to);
                vector<pair<string, float>> path;
                users[currentUserIndex].getGraph().dijkstra(from, to, path);
                if( path[0].first != "error" )
                users[currentUserIndex].getTree().insert(path) ;
                break;
            }
            case 4: {
                flag = 1;
                break;
            }
            default:
                cout << "Invalid option!\n";
        }
    }

}


User signIn( vector<User> users  , Graph g , Tree t){
    		cout << "Please enter your userName : " ; 
    		fflush(stdin) ;
    		string value1 ;
    		getline( cin , value1 ) ;
    		
    		cout << "Please enter your password : " ;
    		string value2 ;
    		getline( cin , value2 ) ;	
    		
    		for( int i = 0 ; i < users.size() ; i++ )
    		     if( users[i].userName == value1 && users[i].password == value2 )
    		                 return users[i] ;
    		                 
    		                User garbage( g , t ) ;
    		                garbage.userName = "userName or password is incorrect ! " ;
    		                return garbage ;
       }
       
