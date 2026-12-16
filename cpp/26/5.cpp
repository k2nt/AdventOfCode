#include <algorithm>
#include <cstdint>
#include <format>
#include <iostream>
#include <queue>
#include <ranges>
#include <unordered_set>
#include <variant>
#include <vector>

namespace Op
{

struct Append
{
    char Digit;
};

struct Multiply
{
    std::uint32_t Multiplier;
};

struct Divide
{
    std::uint32_t Divisor;
};

struct ReplaceDigit
{
    char FromDigit;
    char ToDigit;
};

struct ConvertOctal {};

struct Bksv {};

using Operation = 
    std::variant<
        Append,
        Multiply,
        Divide,
        ReplaceDigit,
        ConvertOctal,
        Bksv>;

    namespace
    {
        class Action
        {
        public:
            Action(std::uint32_t& value)
                : m_value(value) {};

            void operator()(const Append& param)
            {
                if (this->m_value == 0)
                {
                    this->m_value = param.Digit;
                }
                else
                {
                    this->m_value = this->m_value * 10 + param.Digit;
                }
            }

            void operator()(const Multiply& param)
            {
                this->m_value = this->m_value * param.Multiplier;
            }

            void operator()(const Divide& param)
            {
                this->m_value = this->m_value / param.Divisor;
            }

            void operator()(const ReplaceDigit& param)
            {
                std::string tmp = std::to_string(this->m_value);
                std::replace(tmp.begin(), tmp.end(), param.FromDigit, param.ToDigit);
                this->m_value = std::stoi(tmp);
            }

            void operator()(const ConvertOctal&)
            {
                this->m_value = std::stoul(std::format("{:o}", this->m_value));
            }

            void operator()(const Bksv&)
            {
                this->m_value /= 10;
            }

        private:
            std::uint32_t& m_value;
        };
    }

    void Apply(Operation& op, std::uint32_t& value)
    {
        std::visit(Action{value}, op);
    }
}

std::uint32_t SumAllResults()
{
    std::vector<Op::Operation> buttons = {
        Op::Divide{3},
        Op::Multiply{9},
        Op::Append{9},
        Op::Multiply{7},
        Op::Bksv{},
        Op::ConvertOctal{},
        Op::ReplaceDigit{.FromDigit = '0', .ToDigit = '3'},
        Op::ReplaceDigit{.FromDigit = '1', .ToDigit = '9'},
        Op::Append{7}};

    std::unordered_set<std::uint32_t> seen;

    for (auto& button : buttons)
    {
        std::uint32_t value = 0;
        Op::Apply(button, value);
        seen.insert(value);
    }

    for (auto [first, second] : std::views::cartesian_product(buttons, buttons))
    {
        std::uint32_t value = 0;
        Op::Apply(first, value);
        Op::Apply(second, value);
        seen.insert(value);
    }

    for (auto [first, second, third] : std::views::cartesian_product(buttons, buttons, buttons))
    {
        std::uint32_t value = 0;
        Op::Apply(first, value);
        Op::Apply(second, value);
        Op::Apply(third, value);
        seen.insert(value);
    }

    std::uint32_t sum = 0;
    for (auto& v : seen)
    {
        sum += v;
    }

    return sum;
}

std::uint32_t SummAllBoundedResults()
{
    std::vector<Op::Operation> buttons = {
        Op::Divide{3},
        Op::Multiply{9},
        Op::Append{9},
        Op::Multiply{7},
        Op::Bksv{},
        Op::ConvertOctal{},
        Op::ReplaceDigit{.FromDigit = '0', .ToDigit = '3'},
        Op::ReplaceDigit{.FromDigit = '1', .ToDigit = '9'},
        Op::Append{7}};

    auto mark = std::vector<bool>(10000, false);
    mark[0] = true;
    
    std::queue<std::uint32_t> q;
    q.push(0);

    while (!q.empty())
    {
        auto cur = q.front();
        q.pop();

        for (auto& button : buttons)
        {
            auto next = cur;

            Op::Apply(button, next);
            if (next >= 10000)
            {
                next = cur;
            }

            if (!mark[next])
            {
                mark[next] = true;
                q.push(next);
            }
        }
    }

    std::uint32_t sum = 0;
    for (auto v = 0; v < 10000; v++)
    {
        if (mark[v])
        {
            sum += v;
        }
    }

    return sum;
}

int main()
{
    std::cout << std::format("5A: {}", SumAllResults()) << "\n";
    std::cout << std::format("5B: {}", SummAllBoundedResults()) << "\n";
}
