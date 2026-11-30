#include <bits/stdc++.h>
#define endl '\n'

using namespace std;

using ll = long long;

const ll N = 5e5 + 5, M = 19;

int n, q, x[N];
ll s[N], st1[M][N], st2[M][N];

ll query1(int l, int r)
{
	int k = __lg(r - l + 1);
	return max(st1[k][l], st1[k][r - (1 << k) + 1]);
}

ll query2(int l, int r)
{
	int k = __lg(r - l + 1);
	return max(st2[k][l], st2[k][r - (1 << k) + 1]);
}

void build()
{
	for (int k = 1; (1 << k) <= n; ++k)
	{
		for (int i = 1; i + (1 << k) - 1 <= n; ++i)
		{
			st1[k][i] = max(st1[k - 1][i], st1[k - 1][i + (1 << (k - 1))]);
			st2[k][i] = max(st2[k - 1][i], st2[k - 1][i + (1 << (k - 1))]);
		}
	}
}

ll work(ll b, ll y, ll t)
{
	int r = upper_bound(x + 1, x + n + 1, y) - x, l = r - 1;
	bool d = 0, fl = 0;
	while (t)
	{
		ll pre = b;
		int p;
		if (!d)
		{
			int L = r - 1, R = n + 1;
			ll lim = b - s[r - 1];
			while (L + 1 < R)
			{
				int mid = (L + R) >> 1;
				if (x[mid] <= y + t && query1(r, mid) <= lim)
					L = mid;
				else
					R = mid;
			}
			b += s[L] - s[r - 1], p = r = L + 1;
		}
		else
		{
			int L = 0, R = l + 1;
			ll lim = b + s[l];
			while (L + 1 < R)
			{
				int mid = (L + R) >> 1;
				if (x[mid] >= y - t && query2(mid, l) <= lim)
					R = mid;
				else
					L = mid;
			}
			b += s[l] - s[R - 1], p = l = R - 1;
		}
		if (!p || p > n || abs(x[p] - y) > t || (fl && b == pre))
			break;
		fl = b == pre;
		t -= abs(x[p] - y), y = x[p], d ^= 1;
	}
	return b;
}

void solve()
{
	cin >> n >> q;
	for (int i = 1, a; i <= n; ++i)
	{
		cin >> a;
		s[i] = s[i - 1] + a;
		st1[0][i] = a - s[i - 1], st2[0][i] = a + s[i];
	}
	for (int i = 1; i <= n; ++i)
		cin >> x[i];
	build();
	for (int i = 1; i <= q; ++i)
	{
		ll b, y, t;
		cin >> b >> y >> t;
		cout << work(b, y, t) << (i == q ? endl : ' ');
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int c, _;
	cin >> c >> _;
	while (_--)
		solve();
	return 0;
}
