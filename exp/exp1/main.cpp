#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <cmath>
#include "../../mystl/stack.h"

int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

double calc(double a, double b, char op) {
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/':
        if (std::fabs(b) < 1e-12) {
            throw std::runtime_error("除零错误");
        }
        return a / b;
    default: throw std::runtime_error("未知运算符");
    }
}

double evaluate(const std::string& expr) {
    mystl::Stack<double> numStk;
    mystl::Stack<char> opStk;

    size_t n = expr.size();
    int expectNum = 1;
    int leftBracketCnt = 0;

    for (size_t i = 0; i < n; ++i) {
        char ch = expr[i];
        if (std::isspace(static_cast<unsigned char>(ch)))
            continue;

        if (std::isdigit(static_cast<unsigned char>(ch)) || ch == '.') {
            if (!expectNum)
                throw std::runtime_error("缺运算符");
            size_t j = i;
            while (j < n && (std::isdigit(static_cast<unsigned char>(expr[j])) || expr[j] == '.'))
                j++;
            std::string numStr = expr.substr(i, j - i);
            double val;
            try {
                val = std::stod(numStr);
            }
            catch (...) {
                throw std::runtime_error("非法数字");
            }
            numStk.push(val);
            i = j - 1;
            expectNum = 0;
            continue;
        }

        if (ch == '(') {
            if (!expectNum)
                throw std::runtime_error("缺运算符");
            opStk.push(ch);
            leftBracketCnt++;
            expectNum = 1;
            continue;
        }

        if (ch == ')') {
            if (expectNum)
                throw std::runtime_error("缺操作数");
            leftBracketCnt--;
            if (leftBracketCnt < 0)
                throw std::runtime_error("括号不匹配");

            while (!opStk.empty() && opStk.top() != '(') {
                if (numStk.size() < 2)
                    throw std::runtime_error("缺操作数");
                double b = numStk.top(); numStk.pop();
                double a = numStk.top(); numStk.pop();
                char op = opStk.top(); opStk.pop();
                numStk.push(calc(a, b, op));
            }
            if (opStk.empty())
                throw std::runtime_error("括号不匹配");
            opStk.pop();
            expectNum = 0;
            continue;
        }

        if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            if (expectNum)
                throw std::runtime_error("缺操作数");
            while (!opStk.empty() && opStk.top() != '(' && priority(opStk.top()) >= priority(ch)) {
                if (numStk.size() < 2)
                    throw std::runtime_error("缺操作数");
                double b = numStk.top(); numStk.pop();
                double a = numStk.top(); numStk.pop();
                char op = opStk.top(); opStk.pop();
                numStk.push(calc(a, b, op));
            }
            opStk.push(ch);
            expectNum = 1;
            continue;
        }
        throw std::runtime_error("非法字符");
    }

    if (leftBracketCnt != 0)
        throw std::runtime_error("括号不匹配");
    if (expectNum)
        throw std::runtime_error("缺操作数");

    while (!opStk.empty()) {
        if (numStk.size() < 2)
            throw std::runtime_error("缺操作数");
        double b = numStk.top(); numStk.pop();
        double a = numStk.top(); numStk.pop();
        char op = opStk.top(); opStk.pop();
        numStk.push(calc(a, b, op));
    }

    if (numStk.size() != 1)
        throw std::runtime_error("表达式语法错误");
    return numStk.top();
}

void demoSamples() {
    std::cout << "===== 演示样例 =====\n";
    std::string cases[] = {
        "2 + 3 * (4 - 1)",
        "8 / 4 / 2",
        "10.5 + 0.5",
        "1 / (2 - 2)",
        "(1 + 2",
        "3 + "
    };
    for (auto& s : cases) {
        std::cout << "输入: " << s << "\t";
        try {
            double res = evaluate(s);
            std::cout << "结果: " << res << "\n";
        }
        catch (std::runtime_error& e) {
            std::cout << e.what() << "\n";
        }
    }
}

void runFile(const std::string& path) {
    std::ifstream fin(path);
    if (!fin.is_open()) {
        std::cerr << "无法打开文件：" << path << "\n";
        return;
    }
    std::string line;
    while (std::getline(fin, line)) {
        std::cout << "> " << line << "\t";
        try {
            double r = evaluate(line);
            std::cout << r << "\n";
        }
        catch (std::runtime_error& e) {
            std::cout << e.what() << "\n";
        }
    }
    fin.close();
}

void interactive() {
    std::cout << "\n=====交互模式，输入q退出=====\n";
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "q" || line == "Q") break;
        try {
            double r = evaluate(line);
            std::cout << r << "\n";
        }
        catch (std::runtime_error& e) {
            std::cout << e.what() << "\n";
        }
    }
}

int main() {
    demoSamples();
    //runFile("exp/exp1/data/expressions.txt");
    interactive();
    return 0;
}
