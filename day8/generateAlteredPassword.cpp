#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>

using namespace std;

using ll = long long;

// Find the character at a particular zero-based position
char getChar(const string& seed, ll pos)
{
    ll seedLength = seed.size();

    while (pos >= seedLength)
    {
        // Find which step appended this position.
        // Length after step N = seedLength + N*(N+1)/2

        ll lo = 1;
        ll hi = 1;

        while (seedLength + (__int128)hi * (hi + 1) / 2 <= pos)
            hi *= 2;

        // Binary search for the step
        while (lo < hi)
        {
            ll mid = lo + (hi - lo) / 2;

            if (seedLength + (__int128)mid * (mid + 1) / 2 > pos)
                hi = mid;
            else
                lo = mid + 1;
        }

        ll n = lo;

        // Length of the string before this step
        ll previousLength = seedLength + n * (n - 1) / 2;

        // Map the position back into the previous string
        pos = previousLength + 2 * n - 2 - pos;
    }

    return seed[pos];
}

int main()
{
    ifstream input("input.txt");

    string line;
    getline(input, line);
    string seed = line.substr(line.find(':') + 2);
    getline(input, line);
    ll start = stoll(line.substr(line.find(':') + 2));
    start += 100000000000000LL;
    getline(input, line);
    ll length = stoll(line.substr(line.find(':') + 2));

    string password;
    for (ll i = 0; i < length; i++)
    {
        password += getChar(seed, start - 1 + i);
    }

    cout << password << endl;
}