#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>
#include <set>
#include <list>

using namespace std;

int main(){
    // creation
    map<string, int> m;
    // insertion 1
    pair<string, int> p1 = make_pair("hello",1);
    m.insert(p1);
    // insertion 2
    pair<string, int> p2("helli",2);
    m.insert(p2); 
    // insertion 3
    m["hella"] = 3;
    // updation
    m["hella"] = 4;
    // searching 1
    cout << m["hella"] << endl;
    // searching 2
    cout << m.at("helli") << endl;
    // size
    cout << m.size() << endl;
    // checking presense of key
    cout << m.count("hello") << endl;
    // removing elements
    m.erase("hello");
    // printing all elements
    for(auto i : m){
        cout << i.first << " " << i.second << endl;
    }
    // accessing using iterator
    map<string, int> :: iterator it = m.begin();
    while(it!=m.end()){
        cout << it->first << " " << it->second << endl;
        it++;
    }
    // other uses of the scope resolution operator (::)
    // vector
    vector<int> v = {10, 20, 30};
    vector<int>::iterator vit = v.begin();
    while(vit != v.end()){
        cout << *vit << " ";
        vit++;
    }
    cout << "\n";
    // set
    set<char> s = {'A', 'B', 'C'};
    set<char>::iterator sit = s.begin();
    while(sit != s.end()){
        cout << *sit << " ";
        sit++;
    }
    cout << "\n";
    // list
    list<float> l = {1.1, 2.2, 3.3};
    list<float>::iterator lit = l.begin();
    while(lit != l.end()){
        cout << *lit << " ";
        lit++;
    }
    return 0;
}