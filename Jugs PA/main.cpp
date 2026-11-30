//USING LAB 5: MAX HEAP CODE FOR QUEUE
//USING CHAPTER 9 PSEUDOCODE FOR BFS
//USING CHAPTER10 PSEDUCODE FOR DIJKSTRA ALGORITHM
#include <iostream>
#include "Jug.h"
#include "Node.h"
//#include "Heap.h"
using namespace std;

void Test1(){
    //0,0 -> 0,5 -> 3,2 -> 0,2 -> 2,0 -> 2,5 -> 3,4 -> 0,4
   string solution;
   Jug head(3, 5, 4, 1, 2, 3, 4, 5, 6);

   if (head.solve(solution) != 1) {
      cout << "Error" << endl;
      return;
   }
   cout << solution << endl;
}

void Test2(){
   string solution;
   Jug head(4, 8, 6, 1, 1, 1, 1, 1, 2);  
          
   if(head.solve(solution) != 1) {
      cout << "Error" << endl;
      return;
   }
   cout << solution << endl;
}

int main(){
   Test1();
   cout << endl;
   Test2();
   return 0;
}