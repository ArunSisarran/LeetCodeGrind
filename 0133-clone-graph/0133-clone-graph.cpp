/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/
//goal: return a deep copy of the graph
//
//implementation: we can create a type of adjacency list 
//where we keep the originals value linked to the copy we 
//made of that node. Then we do a bfs traversal of the graph 
//for each node loop through its neighbors, if its the first time 
//us seeing that neighbor clone it and add it to our list. Then 
//we connect the current clone node to its clone neighbors. 
class Solution {
public:
    Node* cloneGraph(Node* node) {
        unordered_map<int, Node*> clones;

        //check if the node is valid
        if(!node){
            return nullptr;
        }    

        //push the old node value, linked to the copied version
        clones[node->val] = new Node(node->val); 

        //start a bfs through the graph
        std::queue<Node*> q;
        q.push(node);

        while(!q.empty()){
            Node* curr = q.front();
            q.pop();
            
            for(Node* neighbor : curr->neighbors){

                //check if that node val is not in the hashmap yet
                if(clones.find(neighbor->val) == clones.end()){
                    //create a copy of that node 
                    clones[neighbor->val] = new Node(neighbor->val);
                    //push onto q
                    q.push(neighbor);
                }

                //connect the copy to the copy of its neighbor
                Node* curr_copy = clones[curr->val];
                Node* neighbor_copy = clones[neighbor->val];
                curr_copy->neighbors.push_back(neighbor_copy);
            }
        }
    //return the head of the new graph
    return clones[node->val];
    }
};