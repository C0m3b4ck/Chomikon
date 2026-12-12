#include <bits/stdc++.h>
using namespace std;

int main() {
 int ile_hip, ile_hurra, i;
 
 cin >> ile_hip >> ile_hurra;
 --ile_hurra;
 
 for (i=1; i<=ile_hip; ++i)
    cout << "hip ";

 for (i=1; i<=ile_hurra; ++i)
    cout << "hurra ";

 cout << "hurra!" << endl;
 return 0;
}

