#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    while (getline(cin, s)) {
        string r = s;
        reverse(r.begin(), r.end());
        cout << (s == r ? "YES" : "NO") << '\n';
    }
    return 0;
}
