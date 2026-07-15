#include<iostream>
#include <cstdlib> 
#include <vector>
#include <unistd.h>
#include <string>
#include <cstdio>
#include <sys/wait.h>
using namespace std;
string read_line() {
  string s;
  getline(cin,s);
  return s;
}
vector<string> split_line(const string &s){
  string word="";
  vector<string> temp;
  for(int i=0;i<s.size();i++){
    if (s[i]==' '){
      if (!word.empty()){
        temp.push_back(word);
        word.clear();
      }
    }
    else{
      word+=s[i];
    }
  }
  if(!word.empty()) temp.push_back(word);
  return temp;
}
int dash_exit(const vector<string>&){
    return 0;
}
int dash_execute(vector<string> &args){
  pid_t cpid;
  int status;
  if(args.empty()) return 1;
  if(args[0]=="exit"){
    return dash_exit(args);
  }
  vector<char*> argv;
  for (auto &arg : args)
      argv.push_back(const_cast<char*>(arg.c_str()));
  argv.push_back(nullptr);
  cpid = fork();
  if(cpid == 0){
    if(execvp(argv[0],argv.data())<0){
      perror("execvp");
      exit(EXIT_FAILURE);
    } 
  }else if(cpid < 0){
    perror("fork");
  }else{
      waitpid(cpid,&status,0);
  }
  return 1;
}
void loop(){
  string line;
  vector<string> args;
  int status = 1;
  do{
    cout<<"ish> ";
    line = read_line();
    args = split_line(line);
    status = dash_execute(args);
  }while(status);
}
int main(){
	loop();
	return 0;
}