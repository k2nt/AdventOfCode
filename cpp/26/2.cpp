#include <iostream>
#include <unordered_map>
#include <string>

// Red (r) -> Orange (o) -> Yellow (y) -> Green (g) -> Blue (b) -> Violet (v)
// 0          1             2             3            4           5

int getDistance(std::string& program)
{
    constexpr int NUM_COLORS = 6;

    // Starts at Red
    int curPos = 0; 

    std::unordered_map<char, int> colorToPos = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}};
    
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

int getMaxDistance(std::string& program)
{
    std::unordered_map<char, int> freq = {
        {'r', 0},
        {'o', 0},
        {'y', 0},
        {'g', 0},
        {'b', 0},
        {'v', 0}};

    for (char c : program)
    {
        freq[c]++;
    }

    // Start at Red
    int curPos = 0;

    int distance = 0;


}

int main()
{
    std::string program;
    std::cin >> program;
    std::cout << getDistance(program) << "\n";
    std::cout << getMaxDistance(program) << "\n";
    return 0;
}
