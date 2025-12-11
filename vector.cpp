#include <iostream> 
#include <vector>
#include<chrono>
using namespace std;
using namespace chrono;

int main()
{
    int n; 
    cout << "Enter number of elements" << endl;
    cin >> n;

    vector <int> v; 
    v.reserve(n);
    volatile long long sink = 0;

    //inserting
    auto t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        v.push_back(i); 
    }

    auto t2 = steady_clock::now();
    cout << "Insert time: " << duration_cast <milliseconds> (t2-t1).count() << "ms" << endl;

    //update 

    t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        v[i] = v[i] * 2; //simple update, this can be changed to anything
    }

    t2 = steady_clock::now();
    cout << "Update time: " << duration_cast<milliseconds>(t2-t1).count() << "ms" << endl;

    //query
    t1 = steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        sink += v[i];
    }
    t2 = steady_clock::now();

    cout << "Query Time: " << duration_cast<milliseconds>(t2-t1).count() << "ms" << endl;

    // delete 

    t1 = steady_clock::now();
    while (!v.empty())
    {
        v.erase(v.begin());
    }

    t2 = steady_clock::now();

    cout << "Delete time: " << duration_cast<milliseconds>(t2-t1).count() << "ms" << endl;

    return 0;
}