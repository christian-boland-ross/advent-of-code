#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;

int main()
{
    ifstream input("input.txt");

    int total = 0;

    unordered_map<char, int> charFrequency;

    char c;
    while(input >> c)
        charFrequency[c]++;

    // there is at least 1 of each so we don't have to check for 0, the '+5' is guaranteed
    total += charFrequency['r'] * 6;
    total += ((charFrequency['v'] - 1) * 6) + 5;
    total += ((charFrequency['b'] - 1) * 6) + 5;
    total += ((charFrequency['g'] - 1) * 6) + 5;
    total += ((charFrequency['y'] - 1) * 6) + 5;
    total += ((charFrequency['o'] - 1) * 6) + 5;

    cout << total << endl;
}