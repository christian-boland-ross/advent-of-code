
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int findMinPatternLength(const string& barcode)
{
    int length = barcode.size();

    for(int n = 1; n <= length; n++)
    {
        bool valid = true;

        for(int i = 0; i < length; i++)
        {
            for(int j = i + n; j < length; j += n)
            {
                if(barcode[i] != '?' && barcode[j] != '?' && barcode[i] != barcode[j])
                {
                    valid = false;
                    break;
                }
            }

            if(!valid)
                break;
        }

        if(valid)
            return n;
    }

    return length;
}

int main()
{
    ifstream input("input.txt");

    string barcode;
    string line;
    int total = 0;

    while(getline(input, line))
    {
        barcode += line;
    }

    total = findMinPatternLength(barcode);

    cout << total << endl;
}
