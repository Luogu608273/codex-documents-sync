#include <bits/stdc++.h>
#define endl '\n'

using namespace std;

using ll = long long;

const ll N = 5e5 + 5;

int n, m, pre[N], nxt[N], stk[N], L, R, cnt;
ll a[N], x[N], sum[N], b, y, s;
bool d;

void init()
{
	int top = 0;
	for (int i = n; i >= 1; --i)
	{
		while (top && a[stk[top]] - sum[stk[top] - 1] <= a[i] - sum[i - 1])
			--top;
		nxt[i] = top ? stk[top] : n + 1;
		stk[++top] = i;
	}
	top = 0;
	for (int i = 1; i <= n; ++i)
	{
		while (top && a[stk[top]] + sum[stk[top]] <= a[i] + sum[i])
			--top;
		pre[i] = top ? stk[top] : 0;
		stk[++top] = i;
	}
}

void solve()
{
	cin >> n >> m;
	for (int i = 1; i <= n; ++i)
	{
		cin >> a[i];
		sum[i] = sum[i - 1] + a[i];
	}
	for (int i = 1; i <= n; ++i)
		cin >> x[i];
	init();
	for (int i = 1, p; i <= m; ++i)
	{
		cin >> b >> y >> s;
		R = lower_bound(x + 1, x + n + 1, y) - x, L = R - 1;
		d = 1, cnt = 0;
		while (1)
		{
			p = d ? R : L;
			if (!p || p > n)
				break;
			ll t = abs(x[p] - y);
			if (t > s)
				break;
			if (b < a[p])
			{
				if (++cnt == 2)
					break;
				s -= t, y = x[p], d ^= 1;
				continue;
			}
			cnt = 0;
			if (d)
			{
				int r = nxt[p];
				if (r > n || x[r] - y > s)
				{
					r = upper_bound(x + p, x + r, y + s) - x;
					b += sum[r - 1] - sum[p - 1];
					break;
				}
				b += sum[r - 1] - sum[p - 1], R = r;
			}
			else
			{
				int l = pre[p];
				if (!l || y - x[l] > s)
				{
					l = lower_bound(x + l + 1, x + p + 1, y - s) - x;
					b += sum[p] - sum[l - 1];
					break;
				}
				b += sum[p] - sum[l], L = l;
			}
		}
		cout << b << " \n"[i == m];
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int _, c;
	cin >> c >> _;
	while (_--)
		solve();
	return 0;
}
