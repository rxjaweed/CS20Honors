#include <iostream>
#include <map>
#include <chrono>

using namespace std;
using namespace chrono;

int main()
{
    map<int, int> mp;
    volatile long long sink = 0;
    int n;

    cout << "Enter number of elements: " << endl;
    cin >> n;

    // ----------------- INSERT -----------------
    auto t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        mp.insert({i, i});  // O(log n)
    }
    auto t2 = steady_clock::now();
    cout << "Insert time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;


    // ----------------- UPDATE -----------------
    t1 = steady_clock::now();
    for (auto it = mp.begin(); it != mp.end(); ++it)
    {
        it->second = it->second + 1;   // O(1) per step, traversal O(n)
    }
    t2 = steady_clock::now();
    cout << "Update time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;


    // ----------------- QUERY -----------------
    t1 = steady_clock::now();
    for (auto it = mp.begin(); it != mp.end(); ++it)
    {
        sink += it->second;           // O(1) per step, traversal O(n)
    }
    t2 = steady_clock::now();
    cout << "Query time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;


    // ----------------- DELETE -----------------
    t1 = steady_clock::now();
    while (!mp.empty())
    {
        auto it = mp.begin();
        mp.erase(it);   // erase(begin()) is O(log n)
    }
    t2 = steady_clock::now();
    cout << "Delete time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;

    return 0;
}
