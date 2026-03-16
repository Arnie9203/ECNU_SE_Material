#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main()
{
    int n, q;
    cin >> n >> q;

    vector<int> arr(n);
    vector<bool> cnt(n - 2, true);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    for (int i = 0; i < n - 2; i++)
    {
        if (arr[i] >= arr[i + 1] && arr[i + 1] >= arr[i + 2])
        {
            cnt[i] = false;
        }
    }

    while (q--)
    {
        int l, r;
        cin >> l >> r;
        l--;
        r--;
        if (r - l <= 1)
        {
            int res = r - l + 1;
            cout << res << endl;
        }
        else if (r - l + 1 == 3)
        {
            if (cnt[l] == true)
            {
                cout << 3 << endl;
            }
            else
            {
                cout << 2 << endl;
            }
        }
        else
        {
            int res = 0;
            set<int> s;
            while (l < r - 1)
            {
                if (cnt[l] == true)
                {
                    res++;
                    l++;
                }
                else
                {
                    l++;
                    s.insert(res);
                    res = 0;
                }
            }
            s.insert(res);
            cout << *s.rbegin() + 2 << endl;
        }
    }

    return 0;
}
