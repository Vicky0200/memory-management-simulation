#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>
using namespace std;

void allocate_mem(int N, int id, int size, vector<int>& mem, vector<int>& dead) {
    if (dead[id] == 1) return;

    if (find(mem.begin(), mem.end(), id) != mem.end()) {
        int lastOccurence = -1;
        for (int i = 0; i < (int)mem.size(); i++) {
            if (mem[i] == id) {
                lastOccurence = i;
            }
        }
        int size2 = lastOccurence + size;
        if (size2 < N) {
            bool flag = true;
            for (int i = lastOccurence + 1; i <= size2; i++) {
                if (mem[i] != 0) {
                    flag = false;
                }
            }
            if (flag) {
                for (int i = lastOccurence + 1; i <= size2; i++) {
                    mem[i] = id;
                }
            }
        }
    } else {
        int start = -1, cnt = 0;
        for (int i = 0; i < N; i++) {
            if (mem[i] == 0) {
                if (cnt == 0) start = i;
                cnt++;
                if (cnt == size) {
                    for (int k = start; k < start + size; k++) mem[k] = id;
                    break;
                }
            } else {
                cnt = 0;
            }
        }
    }
}

void free_mem(vector<int>& mem, vector<int>& dead, int id, int size) {
    if (find(mem.begin(), mem.end(), id) == mem.end()) return;
    int cntOccupiedBlocks = 0;
    int lastOccurence = -1;
    for (int i = 0; i < (int)mem.size(); i++) {
        if (mem[i] == id) {
            cntOccupiedBlocks++;
            lastOccurence = i;
        }
    }
    if (cntOccupiedBlocks < size) {
        return;
    } else {
        for (int i = lastOccurence; i > lastOccurence - size; i--) {
            mem[i] = 0;
        }
        if (cntOccupiedBlocks == size) {
            dead[id] = 1;
        }
    }
}

void compact_mem(vector<int>& mem) {
    int j = -1;
    for (int i = 0; i < (int)mem.size(); i++) {
        if (mem[i] == 0) {
            j = i;
            break;
        }
    }
    if (j == -1) return;
    for (int i = j + 1; i < (int)mem.size(); i++) {
        if (mem[i] != 0) {
            swap(mem[i], mem[j]);
            j++;
        }
    }
}

void report_mem(vector<int>& mem) {
    int n = (int)mem.size();
    int cntZeros = 0;
    for (int i = 0; i < n; i++) {
        if (mem[i] == 0) {
            cntZeros++;
        }
    }

    int longestSequenceOfZeros = 0;
    int counter = 0;
    int groupsOfZeros = 0;
    for (int i = 0; i < n; i++) {
        if (mem[i] == 0) {
            if (counter == 0) groupsOfZeros++;
            counter++;
            longestSequenceOfZeros = max(longestSequenceOfZeros, counter);
        } else {
            counter = 0;
        }
    }
    cout << cntZeros << " " << longestSequenceOfZeros << " " << groupsOfZeros << "\n";
}

int main() {
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<int> mem(N, 0);
    vector<int> dead(205, 0);

    while (Q--) {
        string cmd;
        cin >> cmd;

        if (cmd == "ALLOCATE") {
            int id, sz;
            cin >> id >> sz;
            allocate_mem(N, id, sz, mem, dead);
        } else if (cmd == "FREE") {
            int id, sz;
            cin >> id >> sz;
            free_mem(mem, dead, id, sz);
        } else if (cmd == "COMPACT") {
            compact_mem(mem);
        } else if (cmd == "REPORT") {
            report_mem(mem);
        }
    }
    return 0;
}
