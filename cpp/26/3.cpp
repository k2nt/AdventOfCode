#include <iostream>
#include <string>
#include <vector>

int CountSquareCorners(const std::vector<std::string>& map)
{
    const int n = (int) map.size();
    const int m =  (int) (map.empty() ? 0 : map[0].size());

    int count = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (map[i][j] == '#')
            {
                for (int l = 2; i - l + 1 >= 0 && j - l + 1 >= 0; l++)
                {
                    count += 
                        map[i - l + 1][j] == '#' 
                        && map[i][j - l + 1] == '#' 
                        && map[i - l + 1][j - l + 1] == '#';
                }
            }
        }
    }

    return count;
}

int CountRotatedSquareCorners(const std::vector<std::string>& map)
{
    const int n = (int) map.size();
    const int m =  (int) (map.empty() ? 0 : map[0].size());

    int count = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (map[i][j] == '#')
            {
                for (int l1 = 0; i - l1 >= 0; l1++)
                {
                    for (int l2 = 1; j - l2 >= 0; l2++)
                    {
                        std::vector<std::pair<int, int>> delta = {
                            {-l1, -l2},
                            {-l2, l1},
                            {l1, l2},
                            // {l2, -l1}
                        };

                        int curI = i;
                        int curJ = j;

                        bool valid = true;
                        for (const auto& d : delta)
                        {
                            curI += d.first;
                            curJ += d.second;

                            if (curI < 0 || curI >= n || curJ < 0 || curJ >= m || map[curI][curJ] != '#')
                            {
                                valid = false;
                                break;
                            }
                        }

                        count += valid;
                    }
                }
            }
        }
    }

    return count;
}

int main()
{
    std::vector<std::string> map;
    map.reserve(100);

    std::string line;
    while (std::cin >> line)
    {
        map.push_back(line);
    }

    std::cout << CountSquareCorners(map) << "\n";

    
    std::cout << CountRotatedSquareCorners(map) << "\n";
}
