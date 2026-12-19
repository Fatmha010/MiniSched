#include <iostream>
#include <sstream>
#include <string>
#include <chrono>
#include <thread>
#include <csignal>
using namespace std;

int main() {
           
           signal(SIGPIPE, SIG_IGN);

           string line;

          while (getline(cin, line)) {

          string command;
          int ticks;

          stringstream ss(line);

         ss >> command >> ticks;

         if (command == "RUN" && ticks >0){
     
        for (int i = 0; i < ticks; i++) {

          this_thread:: sleep_for(chrono::milliseconds(1));
}
       cout << "USED" << ticks << endl;

       if (!cout) {
        return 0;
}

    cout << "DONE" << endl;

     if(!cout) {
     return 0;
   }
}
   else {
          cout << "ERROR" << endl;

      if (!cout) {
       return 0;
  
        }
     }
}
    return 0;
}
