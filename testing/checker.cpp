#include<bits/stdc++.h>
#define pb push_back
#define all(x) x.begin(),x.end()
using namespace std;
int a[22];
int b[22];
int perm[100];
int n;
int readAns(ifstream &fin){
    int ans;
    fin>>ans;
    int moves;
    fin >> moves;
    // cout << ans << ' ' << moves << endl;
    vector<int> ind(n + 1);
    vector<int> alst; 
    vector<int> aval;    // Correct answer
    vector<int> blst;
    vector<int> bval;
    for(int i = 1; i <= moves; i++){
        int x;
        fin >> x;
        ind[x] = 1;
        alst.pb(x);
        aval.pb(perm[x]);
        // cout << x << ' ';
    }              
    // cout << endl;
    for(int i = 1; i <= n; i++){
        if(!ind[i]){
            blst.pb(i);
            bval.pb(perm[i]);
        }
    }
    sort(all(aval));
    sort(all(alst));
    sort(all(bval));
    sort(all(blst));
    if(alst.size() == 0 || blst.size() == 0) return -2;
    vector<int> xans(n + 1);
    for(int i = 0; i < alst.size(); i++){
        xans[alst[i]] = aval[i];
    }
    for(int i = 0; i < blst.size(); i++){
        xans[blst[i]] = bval[i];
    }
    int paisi = 0;
    for(int i = 1; i <= n; i++) if(xans[i] == i) paisi++;
    if(paisi != ans) return -1;
    else return ans;
}
int main(int argc, char * argv[]){
    ifstream fin("input_file");
    if (!fin.is_open()) {
        cerr << "Failed to open input_file\n";
        return 1;
    }
    ifstream ans("myAnswer");
    if (!ans.is_open()) {
        cerr << "Failed to open myAnswer\n";
        return 1;
    }
    ifstream cor("correctAnswer");
    if (!cor.is_open()) {
        cerr << "Failed to open correctAnswer\n";
        return 1;
    }
    int ttc;
    fin >> ttc;
    // cout << ttc << endl;
    fin>>n;
    // cout << n << endl;
    for(int i = 1; i <= n; i++) {
        fin >> perm[i];
        // cout << perm[i] << ' ';
    }
    // cout << endl;
    // cout << "MSTARTS" << endl;
    int myAnswer = readAns(ans);
    // cout << "CSTARTS" << endl;
    int correctAnswer = readAns(cor);
    // cout << myAnswer << ' ' << correctAnswer << endl;
    // return -1;
    if(myAnswer==-2){
        cout<<"Either all chosen indices are yellow or blue"<<endl;
        return -1;
    }
    if(myAnswer==-1){
        cout<<"The answer permutation doesn't have the given points"<<endl;
        return -1;
    }
    if(myAnswer != correctAnswer){
        cout<<"Yout answer is wrong"<<endl;
        return -1;
    }
    return 0;
}