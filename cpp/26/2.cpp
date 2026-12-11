#include <iostream>
#include <unordered_map>
#include <string>
#include <array>

// Red (r) -> Orange (o) -> Yellow (y) -> Green (g) -> Blue (b) -> Violet (v)
// 0          1             2             3            4           5

constexpr int NUM_COLORS = 6;

std::unordered_map<char, int> colorToPos = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}};

int GetDistance(std::string& program)
{
    // Starts at Red
    int curPos = 0; 
    
    int distance = 0;
    for (char next : program)
    {
        int nextPos = colorToPos[next];
        if (curPos < nextPos)
        {
            distance += nextPos - curPos;
        }
        else
        {
            distance += NUM_COLORS - (curPos - nextPos);
        }

        curPos = nextPos;
    }
    

    return distance;
}

int GetMaxDistance(std::string& program)
{
    std::array<int, NUM_COLORS> freq = {};

    for (char c : program)
    {
        freq[colorToPos[c]]++;
    }

    // Start at Red.
    freq[0]++;
    int curPos = 0;
    int distance = 0;

    while (true)
    {
        distance += (freq[curPos] - 1) * NUM_COLORS;
        freq[curPos] = 0;

        int d = NUM_COLORS - 1;

        while (d > 0 && freq[(curPos + d) % NUM_COLORS] == 0)
        {
            d--;
        }

        if (d == 0)
        {
            break;
        }

        distance += d;
        curPos = (curPos + d) % NUM_COLORS;
    }

    return distance;
}

int main()
{
    std::string program;
    std::cin >> program;
    
    // 2A
    std::cout << GetDistance(program) << "\n";

    // 2B
    std::cout << GetMaxDistance(program) << "\n";

    return 0;
}
