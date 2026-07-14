#include<iostream>
#include <cstdlib> 
using namespace std;
char * read_line() {
  int buffsize = 1024;
  int position = 0;
  char* buffer = (char*)malloc(sizeof(char)*buffsize);
  int c;
  if (!buffer) {
  	cerr << "Memory allocation failed" <<endl;
    return 1;
  }
  while (true) {
    c = getchar();
    if (c == EOF || c == '\n') {
      buffer[position] = '\0';
      return buffer;
    } else {
      buffer[position] = c;
    }
    position++;
    if (position >= buffsize) {
      buffsize += 1024;
      buffer = (char*)realloc(buffer, buffsize);

      if (!buffer) {
        cerr << "Memory allocation failed" <<endl;
      }
    }
  }
}
int main(){
	
	char* line;
	line = read_line();
	cout<<line<<endl;
	return 0;
}