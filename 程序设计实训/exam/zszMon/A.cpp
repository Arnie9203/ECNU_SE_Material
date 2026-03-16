#include <iostream>
#include <algorithm>
using namespace std;

const int N = 1e5 + 10;

struct student {
    string id;
    int score;
    int rank;
    int class_num;
    int class_rank;
} stu[N];

bool cmp(const student& a, const student& b) {
    if (a.score != b.score) return a.score > b.score;
    else return a.id < b.id;
}

int main() {
    int n;
    cin >> n;
    int total = 0;
    for (int i = 1; i <= n; i++) {
        int t;
        cin >> t;
        for (int j = 0; j < t; j++) {
            cin >> stu[total].id >> stu[total].score;
            stu[total].class_num = i;
            total++;
        }
    }

    sort(stu, stu + total, cmp);

    int r = 1, cr = 1;
    stu[0].rank = 1;
    stu[0].class_rank = 1;
    for (int i = 1; i < total; i++) {
        if (stu[i].score == stu[i-1].score) {
            stu[i].rank = stu[i-1].rank;
            cr++;
        }
        else {
            r += cr;
            cr = 1;
            stu[i].rank = r;
        }
        if (stu[i].class_num == stu[i-1].class_num) {
            stu[i].class_rank = stu[i-1].class_rank + 1;
        }
        else {
            stu[i].class_rank = 1;
        }
    }

    cout << total << endl;
    for (int i = 0; i < total; i++) {
        cout << stu[i].id << " " << stu[i].rank << " " << stu[i].class_num << " " << stu[i].class_rank << endl;
    }
    return 0;
}
