#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int size) {
        n = size;
        bit.assign(n + 1, 0);
    }

    void update(int i, long long delta) {
        while (i <= n) {
            bit[i] += delta;
            i += i & -i;
        }
    }

    void set(int i, long long value) {
        long long delta = value - query(i) + query(i - 1);
        update(i, delta);
    }

    long long query(int i) {
        long long sum = 0;

        while (i > 0) {
            sum += bit[i];
            i -= i & -i;
        }

        return sum;
    }

    long long rangeSum(int l, int r) {
        return query(r) - query(l - 1);
    }
};

int main() {
	int n, q;
    cin >> n >> q;

    Fenwick fw(n);

    for (int i = 1; i <= n; i++) {
        int num;
        cin >> num;

        fw.update(i, num);
    }

    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;

        if (type == 1) {
            int k, u;
            cin >> k >> u;
            fw.set(k, u);
        } else if (type == 2) {
            int a, b;
            cin >> a >> b;
            cout << fw.rangeSum(a, b) << '\n';
        }
    }

    return 0;
}
