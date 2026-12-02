// finds 3 least frequent numbers and multiplies them together
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <climits>

using namespace std;

int main()
{
    ifstream input("input.txt");

    int number;
    unordered_map<int, int> frequency;
    
    while (input >> number)
        frequency[number] ++;
    
    pair<int, int> leastFrequent = {0, INT_MAX}, secondleastFrequent = {0, INT_MAX}, thirdleastFrequent = {0, INT_MAX};

    for(auto entry : frequency)
    {
        if(entry.second < leastFrequent.second)
        {
            thirdleastFrequent = secondleastFrequent;
            secondleastFrequent = leastFrequent;
            leastFrequent = entry;
        }
        else if(entry.second < secondleastFrequent.second)
        {
            thirdleastFrequent = secondleastFrequent;
            secondleastFrequent = entry;
        }
        else if(entry.second < thirdleastFrequent.second)
            thirdleastFrequent = entry;
    }

    cout << leastFrequent.first*secondleastFrequent.first*thirdleastFrequent.first << endl;
}