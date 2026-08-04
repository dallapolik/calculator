#ifndef POLIZ_H
#define POLIZ_H
#include <string>
#include <vector>
#include <unordered_map>


class Poliz{
private:
    long double value;
    std::string expression;
    std::vector<std::string> pexpression;
    std::vector<std::string> lexem;
    std::unordered_map<char, int> priorities = {{'+', 3}, {'-', 3}, {'/', 2}, {'*', 2}, {'^', 1}, {'~', 1}};
    bool operations(char);
    long double bin_pow(double a, int n);
    void createLex();
    void createPoliz();
    void solvePoliz();

public:
    Poliz(std::string exp);

    long double getValue();
    std::vector<std::string> getPoliz();
    std::vector<std::string> getLexem();
    std::string getExp();
};

#endif // POLIZ_H
