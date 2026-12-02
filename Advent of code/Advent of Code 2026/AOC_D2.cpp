#include <iostream>
#include <fstream>
#include <map>
#include <vector>

using namespace std;

// roygbv vector for pattern
vector<char> roygbv = {'r', 'o', 'y', 'g', 'b', 'v'};

// distance function to get the distance between set values
int getDistance(char from, char to) {
    if (from == to)
        return 6;

    int indexFrom = 0, indexTo = 0;
    for (int i = 0; i < roygbv.size(); i++) {
        if (roygbv[i] == from)
            indexFrom = i;
        if (roygbv[i] == to)
            indexTo = i;
    }

    return (indexTo - indexFrom + 6) % 6;
}

void part1() {
    ifstream input("inputP2.txt");

    // currentChar and prevChar used for iterating the program, and also to check if
    // there are repeating characters one after another
    char currentChar, prevChar = 'r';
    int index = 0;
    int sum = 0, steps = 0;

    while (input.get(currentChar)) {
        // skip current char if its equal to previous one. If not, it would result in a step of 0
        if (currentChar == prevChar) {
            index++;
            steps = 1;
        }

        // loop the pattern and count
        while (currentChar != roygbv.at(index%roygbv.size())) {
            index++;
            steps++;
        }
        sum += steps;

        //cout << currentChar<<" "<< index%roygbv.size() << " " << steps << endl;

        prevChar = currentChar;
        steps = 0;
    }
    cout << sum;
}

void part2() {
    ifstream input("input.txt");

    char currentChar;
    int fileSizeChar = 0;

    // initialize the map with values of 0
    map<char, int> freq;
    for (char c : roygbv) {
        freq[c] = 0;
    }

    while (input.get(currentChar)) {
        // increment currentChar value in map and count the total no of chars
        freq[currentChar]++;
        fileSizeChar++;
    }

    //cout << freq['r'] << endl << freq['o'] << endl << freq['y'] << endl << freq['g'] << endl << freq['b'] << endl << freq['v'] << endl;

    ofstream newInput("inputP2.txt");

    char currentPos = 'r';

    for (int step = 0; step < fileSizeChar; step++) {
        char bestColor = ' ';
        int maxDist = -1;

        // find the best color for max distance
        for (char c : roygbv) {
            if (freq[c] > 0) {
                int dist = getDistance(currentPos, c);
                if (dist > maxDist) {
                    maxDist = dist;
                    bestColor = c;
                }
            }
        }

        newInput << bestColor;
        freq[bestColor]--;
        currentPos = bestColor;
    }
}

int main() {
    part1();
    return 0;
}