#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    ifstream input("input.txt");

    int total = 0;
    int currentIndex = 0;
    int index = 0;

    char c;
    while(input >> c)
    {
        switch(c)
        {
            case 'r': index = 0; break;
            case 'o': index = 1; break;
            case 'y': index = 2; break;
            case 'g': index = 3; break;
            case 'b': index = 4; break;
            case 'v': index = 5; break;
            default:
                cout << "Invalid letter found" << endl;
                return 1;
        }

        total += ((6 - currentIndex) + index) % 6;

        if(currentIndex == index)
            total +=6;

        currentIndex = index;
    }

    cout << total << endl;
}