#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>

using namespace std;

bool cmp(pair<int, int> a, pair<int, int> b) {
    return a.second == b.second ? a.first < b.first : a.second > b.second;
}

int main() {
    int N, M;
    cin >> N >> M;
    vector<string> tickets(N);
    for (int i = 0; i < N; i++) {
        cin >> tickets[i];
    }

    for (int i = 0; i < M; i++) {
        string date;
        cin >> date;
        map<int, int> roomCount;

        for (const string& ticket : tickets) {
            if (ticket.substr(3, 6) == date) {
                int room = stoi(ticket.substr(0, 3));
                roomCount[room]++;
            }
        }

        vector<pair<int, int>> sortedRooms(roomCount.begin(), roomCount.end());
        sort(sortedRooms.begin(), sortedRooms.end(), cmp);

        cout << "Case " << i << ":" << endl;
        if (sortedRooms.empty()) {
            cout << "NA" << endl;
        } else {
            for (const auto& room : sortedRooms) {
                cout << room.first << " " << room.second << endl;
            }
        }
    }

    return 0;
}
