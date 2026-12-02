#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <unordered_map>
#include <unordered_set>

/**
 * Use hash map to count frequencies and then sort by frequency.
 * 
 * Let n be the number of IDs in the list and k be the number of distinct IDs.
 * 
 * Time complexity: O(n + k log k) from counting frequencies (O(n)) and sorting the entries (O(k log k))
 * Space complexity: O(k) from storing the frequency map and the entries vector.
 */
int frequencyCountThenSort(const std::vector<int>& idList)
{
    std::unordered_map<int, int> freq;
    for (int id : idList)
    {
        ++freq[id];
    }

    std::vector<std::pair<int, int>> entries(freq.begin(), freq.end());
    std::sort(
        entries.begin(),
        entries.end(), 
        [](const std::pair<int, int>& a, const std::pair<int, int>& b)
        {
            return a.second > b.second;
        });

    return entries[0].first * entries[1].first * entries[2].first;
}

/**
 * Use hash map to count frequencies and then use frequency buckets.
 * 
 * Let n be the number of IDs in the list and k be the number of distinct IDs.
 * 
 * Time complexity: O(n + k) from counting frequencies (O(n)) and iterating over the frequency buckets (O(k))
 * Space complexity: O(2k) from storing the frequency map and the frequency buckets.
 */
int frequencyBucketMostFrequent(const std::vector<int>& idList)
{
    std::unordered_map<int, int> freq;
    std::unordered_map<int, std::unordered_set<int>> freqBucket;

    for (int id : idList)
    {
        freqBucket[0].insert(id);
    }

    int maxFreq = 0;
    for (int id : idList)
    {
        int curFreq = freq[id];
        freqBucket[curFreq].erase(id);
        const int nextFreq = ++freq[id];
        freqBucket[nextFreq].insert(id);
        maxFreq = std::max(maxFreq, nextFreq);
    }

    int product = 1;
    int remaining = 3;

    for (int count = maxFreq; count > 0; --count)
    {
        const auto bucket = freqBucket.find(count);
        if (bucket == freqBucket.end())
        {
            continue;
        }

        for (int id : bucket->second)
        {
            product *= id;
            if (--remaining == 0)
            {
                return product;
            }
        }
    }

    return -1;
}

/**
 * Use hash map to count frequencies and then use frequency buckets.
 * 
 * Let n be the number of IDs in the list and k be the number of distinct IDs.
 * 
 * Time complexity: O(n + k) from counting frequencies (O(n)) and iterating over the frequency buckets (O(k))
 * Space complexity: O(2k) from storing the frequency map and the frequency buckets.
 */
int frequencyBucketLeastFrequent(const std::vector<int>& idList)
{
    std::unordered_map<int, int> freq;
    std::unordered_map<int, std::unordered_set<int>> freqBucket;

    for (int id : idList)
    {
        freqBucket[0].insert(id);
    }

    int minFreq = 0;
    for (int id : idList)
    {
        int curFreq = freq[id];
        freqBucket[curFreq].erase(id);
        const int nextFreq = ++freq[id];
        freqBucket[nextFreq].insert(id);
        minFreq = std::min(minFreq, nextFreq);
    }

    int product = 1;
    int remaining = 3;

    for (int count = minFreq; count < (int) idList.size(); ++count)
    {
        const auto bucket = freqBucket.find(count);
        if (bucket == freqBucket.end())
        {
            continue;
        }

        for (int id : bucket->second)
        {
            product *= id;
            if (--remaining == 0)
            {
                return product;
            }
        }
    }

    return -1;
}

int main()
{
    std::vector<int> idList; 

    int curId;
    while (std::cin >> curId)
    {
        idList.push_back(curId);
    }

    // std::cout << frequencyCountThenSort(idList) << "\n";
    std::cout << "1A: " << frequencyBucketMostFrequent(idList) << "\n";
    std::cout << "1B: " << frequencyBucketLeastFrequent(idList) << "\n";

    return 0;
}
