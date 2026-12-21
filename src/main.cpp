#include <iostream> 
#include <vector> 
#include <string> 
#include <algorithm> 
#include <unordered_map> 
#include <unordered_set> 
#include <set> 
using namespace std; 
 
using ll = long long; 
 
// active[id] = {start, end} (inclusive) 
unordered_map<ll, pair<ll, ll>> active; 
// freeBlocks stores disjoint free intervals {start, end}, sorted by start 
set<pair<ll, ll>> freeBlocks; 
// dead stores terminated process IDs 
unordered_set<ll> dead; 
 
void allocate_mem(ll id, ll size) { 
    if (dead.count(id) || size <= 0) return; 
 
    // Case 1: Existing Process (Extension) 
    if (active.count(id)) { 
        ll en = active[id].second; 
        ll needStart = en + 1; 
 
        auto it = freeBlocks.lower_bound({needStart, -1}); 
        if (it != freeBlocks.end() && it->first == needStart) { 
            ll fStart = it->first, fEnd = it->second; 
            ll len = fEnd - fStart + 1; 
            if (len >= size) { 
                freeBlocks.erase(it); 
                if (len > size) { 
                    freeBlocks.insert({fStart + size, fEnd}); 
                } 
                active[id].second = en + size; 
            } 
        } 
    } 
    // Case 2: New Process (First-Fit) 
    else { 
        for (auto it = freeBlocks.begin(); it != freeBlocks.end(); ++it) { 
            ll fStart = it->first, fEnd = it->second; 
            ll len = fEnd - fStart + 1; 
            if (len >= size) { 
                freeBlocks.erase(it); 
                if (len > size) { 
                    freeBlocks.insert({fStart + size, fEnd}); 
                } 
                active[id] = {fStart, fStart + size - 1}; 
                break; 
            } 
        } 
    } 
} 
 
void free_mem(ll id, ll size) { 
    if (!active.count(id) || size <= 0) return; 
 
    ll st = active[id].first, en = active[id].second; 
    ll len = en - st + 1; 
    if (len < size) return; 
 
    // Rightmost 'size' units free honge 
    ll newStart = en - size + 1, newEnd = en; 
 
    if (len == size) { 
        active.erase(id); 
        dead.insert(id); 
    } else { 
        active[id].second = en - size; 
    } 
 
    // Insert & Merge (Coalesce) with adjacent free blocks 
    auto it = freeBlocks.lower_bound({newStart, -1}); 
 
    // Right neighbor check 
    if (it != freeBlocks.end() && it->first == newEnd + 1) { 
        newEnd = it->second; 
        it = freeBlocks.erase(it); 
    } 
    // Left neighbor check 
    if (it != freeBlocks.begin()) { 
        auto prevIt = prev(it); 
        if (prevIt->second + 1 == newStart) { 
            newStart = prevIt->first; 
            freeBlocks.erase(prevIt); 
        } 
    } 
    freeBlocks.insert({newStart, newEnd}); 
} 
 
void compact_mem(ll N) { 
    // { {start, end}, id } taaki start ke hisaab se sort ho sake 
    vector<pair<pair<ll, ll>, ll>> procs; 
    procs.reserve(active.size()); 
    for (auto& kv : active) { 
        procs.push_back({kv.second, kv.first}); 
    } 
    sort(procs.begin(), procs.end()); 
 
    ll curr = 0; 
    for (auto& p : procs) { 
        ll len = p.first.second - p.first.first + 1; 
        ll id = p.second; 
        active[id] = {curr, curr + len - 1}; 
        curr += len; 
    } 
 
    freeBlocks.clear(); 
    if (curr < N) { 
        freeBlocks.insert({curr, N - 1}); 
    } 
} 
 
void report_mem() { 
    ll totalFree = 0, maxBlock = 0; 
    ll groups = (ll)freeBlocks.size(); 
 
    for (auto& p : freeBlocks) { 
        ll len = p.second - p.first + 1; 
        totalFree += len; 
        maxBlock = max(maxBlock, len); 
    } 
    cout << totalFree << " " << maxBlock << " " << groups << "\n"; 
} 
 
int main() { 
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 
 
    ll N; 
    int Q; 
    if (!(cin >> N >> Q)) return 0; 
 
    if (N > 0) freeBlocks.insert({0, N - 1}); 
 
    while (Q--) { 
        string cmd; 
        cin >> cmd; 
        if (cmd == "ALLOCATE") { 
            ll id, sz; 
            cin >> id >> sz; 
            allocate_mem(id, sz); 
        } else if (cmd == "FREE") { 
            ll id, sz; 
            cin >> id >> sz; 
            free_mem(id, sz); 
        } else if (cmd == "COMPACT") { 
            compact_mem(N); 
        } else if (cmd == "REPORT") { 
            report_mem(); 
        } 
    } 
    return 0; 
} 
 
