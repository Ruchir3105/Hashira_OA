#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
using namespace std;

static long double from_base(const string &s, int base)
{
    auto val_of = [](char c) -> int
    {
        if ('0' <= c && c <= '9')
            return c - '0';
        if ('a' <= c && c <= 'z')
            return 10 + (c - 'a');
        if ('A' <= c && c <= 'Z')
            return 10 + (c - 'A');
        return 0;
    };
    long double v = 0.0L;
    for (char c : s)
        v = v * (long double)base + (long double)val_of(c);
    return v;
}

static string neat(long double z)
{
    long double r = llround(z);
    if (fabsl(z - r) < 1e-7L)
        return to_string((long long)r);
    ostringstream os;
    os.setf(std::ios::fixed);
    os << setprecision(10) << (double)z;
    string s = os.str();
    while (!s.empty() && s.back() == '0')
        s.pop_back();
    if (!s.empty() && s.back() == '.')
        s.pop_back();
    return s;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string json((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());

    int n = 0, k = 0;
    {
        smatch m;
        regex rn("\"n\"\\s*:\\s*(\\d+)");
        regex rk("\"k\"\\s*:\\s*(\\d+)");
        if (regex_search(json, m, rn))
            n = stoi(m[1]);
        if (regex_search(json, m, rk))
            k = stoi(m[1]);
    }
    if (k <= 0)
    {
        cout << "{\"error\":\"invalid k\"}\n";
        return 0;
    }

    regex re_entry(
        "\"(\\d+)\"\\s*:\\s*\\{\\s*\"base\"\\s*:\\s*\"(\\d+)\"\\s*,\\s*\"value\"\\s*:\\s*\"([0-9A-Za-z]+)\"\\s*\\}");

    vector<long double> xs, ys;
    for (auto it = sregex_iterator(json.begin(), json.end(), re_entry);
         it != sregex_iterator(); ++it)
    {
        int x = stoi((*it)[1]);
        int base = stoi((*it)[2]);
        string val = (*it)[3];
        xs.push_back((long double)x);
        ys.push_back(from_base(val, base));
    }

    if ((int)xs.size() < k)
    {
        cout << "{\"error\":\"not enough points\"}\n";
        return 0;
    }

    xs.resize(k);
    ys.resize(k);
    int m = k;
    int deg = k - 1;

    vector<vector<long double>> A(m, vector<long double>(m + 1, 0.0L));
    for (int i = 0; i < m; ++i)
    {
        for (int j = 0; j < m; ++j)
        {

            A[i][j] = pow(xs[i], (long double)(deg - j));
        }
        A[i][m] = ys[i];
    }

    const long double EPS = 1e-12L;
    for (int col = 0, row = 0; col < m && row < m; ++col, ++row)
    {
        int piv = row;
        for (int i = row + 1; i < m; ++i)
            if (fabsl(A[i][col]) > fabsl(A[piv][col]))
                piv = i;
        if (fabsl(A[piv][col]) < EPS)
        {
            cout << "{\"error\":\"singular system\"}\n";
            return 0;
        }
        if (piv != row)
            swap(A[piv], A[row]);

        long double div = A[row][col];
        for (int j = col; j <= m; ++j)
            A[row][j] /= div;

        for (int i = 0; i < m; ++i)
            if (i != row)
            {
                long double f = A[i][col];
                if (fabsl(f) > EPS)
                    for (int j = col; j <= m; ++j)
                        A[i][j] -= f * A[row][j];
            }
    }

    vector<long double> coeffs(m);
    for (int i = 0; i < m; ++i)
        coeffs[i] = A[i][m];

    cout << "{\n  \"degree\": " << deg << ",\n  \"coefficients\": [";
    for (int i = 0; i < m; ++i)
    {
        if (i)
            cout << ", ";
        cout << neat(coeffs[i]);
    }
    cout << "]\n}\n";
    return 0;
}