#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

int main()
{
    ifstream input("input.txt");

    string line;
    getline(input, line);
    string seed = line.substr(line.find(':') + 2);
    getline(input, line);
    int start = stoi(line.substr(line.find(':') + 2));
    getline(input, line);
    int length = stoi(line.substr(line.find(':') + 2));

    int n = 1;
    while(seed.size() < start + length)
    {
        string temp = seed.substr(n - 1, n);
        reverse(temp.begin(), temp.end());
        seed += temp;

        n++;
    }

    string password = seed.substr(start - 1, length);

    cout << password << endl;
}