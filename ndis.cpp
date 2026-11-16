#include <iostream>

int main() {

  // Time complexity: O(1)
  int a = 10000;
  printf("%d", a);

  // Time complexity: log(n)
  // binary search
  int n = 100; // kira di log2(n)
  while(n/2!=0) {
    n = n/2;
    //100
    //50
    //25
    //12
    //6
    //3
    //1
    //0
  }

  // Time complexity: O(n)
  int n = 1000; // dari input
  for (int i = 0; i < n; ++i) {
    printf("%d", i); // instruction 1, di execute n kali
  }

  // Time complexity: O(n^2)
  int n = 4;
  for(int i = 0; i < n; ++i) {
    for(int j = 0; j < n; ++j) {
      printf("%d %d", i, j);
    }
  }

  // n = 4
  // i = 0, j = 0 1 2 3
  // i = 1, j = 0 1 2 3
  // i = 2, j = 0 1 2 3
  // i = 3, j = 0 1 2 3
  // 16 x ngeprint
  // input = 4, instruksi = 16. n^2 

  // n!
  // coba semua kombinasi rute.

  // input 3
  // 

  return 0;
}
