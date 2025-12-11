#include <iostream>
#include <deque>
#include<chrono>

using namespace std;
using namespace chrono;

int main()
{
    deque<int> dq;
     volatile long long sink = 0;
    int n;

    cout << "Enter number of elements: " << endl;
    cin >> n;

    //insert
    auto t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        dq.push_back(i);
    }

    auto t2 = steady_clock::now();
    cout << "Insert time: " << duration_cast <milliseconds> (t2-t1).count() << "ms" << endl;

    //update

    t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        dq[i] = dq[i] + 1;
    }
    t2 = steady_clock::now();
    cout << "Update time: " << duration_cast <milliseconds> (t2-t1).count() << "ms" << endl;


    //query 

    t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        sink += dq[i];
    }
    t2 = steady_clock::now();
    cout << "Query time: " << duration_cast <milliseconds> (t2-t1).count() << "ms" << endl;


    //delete 
    t1 = steady_clock::now();

    for (int i = 0; i < n; i++)
    {
        dq.pop_front(); //O(1), better than erase() as that is O(n)
    }
    t2 = steady_clock::now();
    cout << "Delete time: " << duration_cast <milliseconds> (t2-t1).count() << "ms" << endl;

    return 0;

}   
