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
    unordered_set<int> secondMoves;
    unordered_set<int> thirdMoves;

    //valid first moves: [6] [9] [0->4]
    vector<int> firstMoves = {4, 6, 9};

    //valid second moves: [6] [9] [*8] [*9] [/3] [oct]
    secondMoves.insert(oct(9));
    for (int i : firstMoves)
    {
        secondMoves.insert((i * 10) + 6);
        secondMoves.insert((i * 10) + 9);
        secondMoves.insert(i * 8);
        secondMoves.insert(i * 9);
        secondMoves.insert(i / 3);
    }

    //valid third moves: [6] [9] [*8] [*9] [/3] [oct] [bksp] [1->9] [0->4]

    for (int i : secondMoves)
    {
        thirdMoves.insert((i * 10) + 6);
        thirdMoves.insert((i * 10) + 9);

        thirdMoves.insert(i * 8);
        thirdMoves.insert(i * 9);

        thirdMoves.insert(i / 3);

        thirdMoves.insert(oct(i));

        thirdMoves.insert(bksp(i));

        thirdMoves.insert(replaceDigit(i, '1', '9'));
        thirdMoves.insert(replaceDigit(i, '0', '4'));
    }

    int total = 0;

    for (int i : thirdMoves)
        total += i;

    cout << total << endl;

    return 0;
}