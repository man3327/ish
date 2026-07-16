#include<iostream>
#include <cstdlib> 
#include <vector>
#include <unistd.h>
#include <string>
#include <curl/curl.h>
#include <cstdio>
#include <sys/wait.h>
using namespace std;
typedef int (*builtin_func)(const vector<string>&);
struct Builtin {
  string name;
  builtin_func func;
};

int dash_exit(const vector<string>&);
int dash_sendmail(const vector<string>&);
int dash_sendmail(const vector<string>&){
    string from;
    string to;
    string subject;
    string body;
    string line;
    cout<<"From: ";
    getline(cin,from);
    cout<<"To: ";
    getline(cin,to);
    cout<<"Subject: ";
    getline(cin,subject);
    cout<<"Message (END to finish)\n";
    while(true){
        getline(cin,line);
        if(line=="END")
            break;
        body += line;
        body += "\\n";
    }
    CURL *curl = curl_easy_init();
    if (curl){
    string json=
    "{"
    "\"from\":\"" + from + "\","
    "\"to\":\"" + to + "\","
    "\"subject\":\"" + subject + "\","
    "\"body\":\"" + body + "\""
    "}";
    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    curl_easy_setopt(curl,CURLOPT_URL, "http://localhost:5678/webhook/sendmail");
    curl_easy_setopt(curl,CURLOPT_POST, 1L);
    curl_easy_setopt(curl,CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl,CURLOPT_POSTFIELDS, json.c_str());
    CURLcode res=curl_easy_perform(curl);
    if (res==CURLE_OK) cout<<"Email sent successfully!"<<endl;
    else cout<<"Error: "<< curl_easy_strerror(res)<<endl;
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    }
    return 1;
}
Builtin builtins[] = {
    {"exit", dash_exit},
    {"sendmail", dash_sendmail},
};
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
  for(auto &cmd:builtins){
    if(args[0] ==cmd.name){
        return cmd.func(args);
    }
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