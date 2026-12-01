// finds 3 most frequent numbers and multiplies them together
#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;

int main()
{
    ifstream input("input.txt");

    int number;
    unordered_map<int, int> frequency;
    
    while (input >> number)
        frequency[number] ++;
    
    pair<int, int> mostFrequent, secondMostFrequent, thirdMostFrequent;
    
    for(auto entry : frequency)
    {
        if(entry.second > mostFrequent.second)
        {
            thirdMostFrequent = secondMostFrequent;
            secondMostFrequent = mostFrequent;
            mostFrequent = entry;
        }
        else if(entry.second > secondMostFrequent.second)
        {
            thirdMostFrequent = secondMostFrequent;
            secondMostFrequent = entry;
        }
        else if(entry.second > thirdMostFrequent.second)
            thirdMostFrequent = entry;
    }

    cout << mostFrequent.first*secondMostFrequent.first*thirdMostFrequent.first << endl;
}