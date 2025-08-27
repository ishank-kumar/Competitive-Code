#include <bits/stdc++.h>
using namespace std;

class Seg {
    vector<int> seg;

public:
    Seg(int n) {
        seg.resize(4 * n + 1, INT_MAX);
    }

    void build(int ind, int left, int right, vector<int>& arr) {
        if (left == right) {
            seg[ind] = arr[left];
            return;
        }
        int mid = (left + right) >> 1;
        build(2 * ind + 1, left, mid, arr);
        build(2 * ind + 2, mid + 1, right, arr);
        seg[ind] = min(seg[2 * ind + 1], seg[2 * ind + 2]);
    }

    int query(int ind, int left, int right, int l, int r) {
        if (right < l || r < left) return INT_MAX;      // no overlap
        if (l <= left && right <= r) return seg[ind];   // complete overlap
        int mid = (left + right) >> 1;
        int q1 = query(2 * ind + 1, left, mid, l, r);
        int q2 = query(2 * ind + 2, mid + 1, right, l, r);
        return min(q1, q2);
    }
    
    void updatePoint(int, left, right, i , val){
        if(left == right){
            s[ind] = val;
        }
        int mid = (left+right)>>1;
        if(i<=mid) updatePoint(2*ind+1, left, mid, i, val);
        else updatePoint(2*ind+2, mid+1, right, i, val);
        seg[ind] = min(seg[2*ind+1], seg[2*ind+2]);
    }

    void printSeg(int n) {
        for (int i = 0; i < 4 * n; i++) {
            if (seg[i] != INT_MAX)
                cout << seg[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    Seg s(n);
    s.build(0, 0, n - 1, arr);

    cout << "Segment Tree: ";
    s.printSeg(n);

    int q;
    cin >> q; // number of queries
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << "Min in range [" << l << "," << r << "] = "
             << s.query(0, 0, n - 1, l, r) << endl;
    }

    return 0;
}
