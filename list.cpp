#include <iostream>
#include <list>
#include <chrono>

using namespace std;
using namespace chrono;

int main()
{
    list<int> lst;
    volatile long long sink = 0;
    int n;

    cout << "Enter number of elements: " << endl;
    cin >> n;

    //insert
    auto t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        lst.push_back(i);   // O(1)
    }
    auto t2 = steady_clock::now();
    cout << "Insert time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;

    //update
    t1 = steady_clock::now();
    for (auto it = lst.begin(); it != lst.end(); ++it)
    {
        *it = *it + 1;      // O(1) per step, overall O(n)
    }
    t2 = steady_clock::now();
    cout << "Update time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;

    // query
    t1 = steady_clock::now();
    for (auto it = lst.begin(); it != lst.end(); ++it)
    {
        sink += *it;        // O(1) per step, overall O(n)
    }
    t2 = steady_clock::now();
    cout << "Query time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;

    //delete
    t1 = steady_clock::now();
    while (!lst.empty())
    {
        lst.pop_front();    // O(1) per delete (fast)
    }
    t2 = steady_clock::now();
    cout << "Delete time: " << duration_cast<milliseconds>(t2 - t1).count() << "ms" << endl;

    return 0;
}
