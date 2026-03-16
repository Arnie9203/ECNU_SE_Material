#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<int> chilren(n + 1, 0);
        int notleaves = 1;
        chilren[0] = 1;
        for (int i = 0; i < n - 1; i++)
        {
            int parent;
            cin >> parent;
            if (!chilren[parent])
            {
                notleaves++;
            }
            chilren[parent]++;
        }
        ll days = 0;
        int r = 0;

        sort(chilren.begin(), chilren.end());
        for (int i = n; i > n - notleaves; i--)
        {
            chilren[i] -= ((notleaves - 1) + (i - n + 1 + r));
            if (chilren[i] > days)
            {
                r = (chilren[i] - days) % 2;
                days += (chilren[i] - days + 1) / 2;
            }
        }
        notleaves += days;
        cout << notleaves << endl;
    }
}