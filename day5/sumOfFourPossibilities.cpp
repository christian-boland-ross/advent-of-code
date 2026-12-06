#include <iostream>
#include <unordered_set>
#include <vector>
#include <string>

using namespace std;

//convert decimal value to octal digits, interpreted as decimal
int oct(int n)
{
    if (n == 0)
        return 0;

    string result;

    while (n > 0)
    {
        result = to_string(n % 8) + result;
        n /= 8;
    }

    return stoi(result);
}

//replace every occurrence of digit A with digit B
int replaceDigit(int n, char a, char b)
{
    string s = to_string(n);

    for (char& c : s)
    {
        if (c == a)
            c = b;
    }

    return stoi(s);
}

//remove last digit
int bksp(int n)
{
    return n / 10;
}

int main()
{
    unordered_set<int> reachable = {0};
    vector<int> queue = {0};

    for (int index = 0; index < queue.size(); index++)
    {
        int i = queue[index];

        //all valid button presses
        int moves[] = {
            (i * 10) + 6,
            (i * 10) + 9,
            i * 8,
            i * 9,
            i / 3,
            oct(i),
            bksp(i),
            replaceDigit(i, '1', '9'),
            replaceDigit(i, '0', '4')
        };

        for (int move : moves)
        {
            //iff the result exceeds four digits, the button does nothing
            if (move > 9999)
                move = i;

            //only process previously undiscovered numbers
            if (reachable.insert(move).second)
                queue.push_back(move);
        }
    }

    int total = 0;

    for (int i : reachable)
        total += i;

    cout << total << endl;

    return 0;
}