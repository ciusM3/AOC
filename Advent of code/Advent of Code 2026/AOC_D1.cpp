#include <iostream>
#include <fstream>
#include <hash_map>
#include <map>

using namespace std;

// compare functions for map sorting
bool cmpDescending(const pair<int, int>& a, const pair<int, int>& b) {
    return a.second > b.second;
}

bool cmpAscending(const pair<int, int>& a, const pair<int, int>& b) {
    return a.second < b.second;
}

vector<pair<int, int>> mapSort(map<int, int>& myMap, bool (*cmp)(const pair<int, int>&, const pair<int, int>&)) {
    vector<pair<int, int>> sortVector;
    for (auto& iterator: myMap) {
        sortVector.push_back(iterator);
    }

    sort(sortVector.begin(), sortVector.end(), cmp);

    return sortVector;
}

void part1() {
    ifstream input("input.txt");

    int id;
    map<int, int> freq;
    while (input >> id) {
        //cout << id << endl;

        if (freq.count(id)) {
            // if the id is in the map, increment its value
            freq[id]++;
        }
        else {
            // if the id is not in the map already, add it
            freq.insert({id, 1});
        }
    }

    // sort the pair vector by strategy and do the multiplying
    vector<pair<int, int>> sortedPair = mapSort(freq, cmpDescending);

    cout<< sortedPair.at(0).first * sortedPair.at(1).first * sortedPair.at(2).first;
}

void part2() {
    ifstream input("input.txt");

    int id;
    map<int, int> freq;
    while (input >> id) {
        //cout << id << endl;

        if (freq.count(id)) {
            // if the id is in the map, increment its value
            freq[id]++;
        }
        else {
            // if the id is not in the map already, add it
            freq.insert({id, 1});
        }
    }

    // sort the pair vector by strategy and do the multiplying
    vector<pair<int, int>> sortedPair = mapSort(freq, cmpAscending);

    cout<< sortedPair.at(0).first * sortedPair.at(1).first * sortedPair.at(2).first;
}

int main() {
    part2();
    return 0;
}