#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

int main()
{
    ifstream input("input.txt");

    long long acc = 2026;

    string line;
    while(getline(input, line))
    {
        line = line.substr(6);
        
        int ifLocation = line.find("if");

        if (ifLocation != string::npos)
        {
            char op = line[ifLocation + 7];
            long long condition = stoll(line.substr(ifLocation + 9));

            if (op == '<' && !(acc < condition))
                continue;

            if (op == '>' && !(acc > condition))
                continue;

            line = line.substr(0, ifLocation - 1);
        }

        if(line[0] == 'a')
            acc += stoll(line.substr(6));
        else
            acc = stoll(line.substr(0, line.find(" "))) - acc;
    }

    cout << acc << endl;
}