#include "Poliz.h"
#include <stack>

long double Poliz::bin_pow(double a, int n){
    if(n == 0) return 1;
    if(n % 2 == 0) return bin_pow(a, n / 2) * bin_pow(a, n / 2);
    else return a * bin_pow(a, n - 1);
}

bool Poliz::operations(char c){
    return (c == '+' or c == '-' or c == '*' or c == '/' or c == '^' or c == '~');
}

void Poliz::createLex(){
    std::string hlp = "";
    for(auto& i : expression){
        if(operations(i) or i == '(' or i == ')'){
            if(hlp.size()){
                lexem.push_back(hlp);
            }
            hlp = "";
            lexem.push_back(std::string(1, i));
        } else{
            hlp.push_back(i);
        }
    }
    if(hlp.size()){
        lexem.push_back(hlp);
    }
}

void Poliz::createPoliz(){
    std::stack<char> st;
    std::unordered_map<char, int> priorities = {{'+', 3}, {'-', 3}, {'/', 2}, {'*', 2}, {'^', 1}, {'~', 1}};

    for(int i = 0; i < lexem.size(); ++i){
        if(lexem[i][0] == '-'){
            if(i == 0){
                lexem[i] = '~';
            }
            else if(lexem[i - 1][0] == '(' or operations(lexem[i - 1][0])){
                lexem[i] = '~';
            }
        }
    }
    for(int i = 0; i < lexem.size(); ++i){
        if(!operations(lexem[i][0]) and lexem[i][0] != ')' and lexem[i][0] != '('){
            pexpression.push_back(lexem[i]);
        } else{
            if(lexem[i][0] == '('){
                st.push(lexem[i][0]);
            } else if(lexem[i][0] == ')'){
                while(st.top() != '('){
                    pexpression.push_back(std::string(1, st.top()));
                    st.pop();
                }
                st.pop();
            } else{
                if(lexem[i][0] == '^' or lexem[i][0] == '~'){
                    while(st.size() and st.top() != '(' and priorities[lexem[i][0]] > priorities[st.top()]){
                        pexpression.push_back(std::string(1, st.top()));
                        st.pop();
                    }
                    st.push(lexem[i][0]);
                } else{
                    while(st.size() and st.top() != '(' and priorities[lexem[i][0]] >= priorities[st.top()]){
                        pexpression.push_back(std::string(1, st.top()));
                        st.pop();
                    }
                    st.push(lexem[i][0]);
                }
            }
        }
    }

    while(st.size()){
        if(operations(st.top())){
            pexpression.push_back(std::string(1, st.top()));
        }
        st.pop();
    }
}

void Poliz::solvePoliz(){
    std::stack<double> st;

    for(auto& i : pexpression){
        if(operations(i[0])){
            if(i[0] == '~'){
                double h = st.top();
                st.pop();
                st.push(-h);
            } else{
                double a = st.top();
                st.pop();
                double b = st.top();
                st.pop();
                if(i[0] == '+'){
                    st.push(a + b);
                } else if(i[0] == '-'){
                    st.push(b - a);
                } else if(i[0] == '*'){
                    st.push(b * a);
                } else if(i[0] == '/'){
                    st.push(b / a);
                } else if(i[0] == '^'){
                    if(a < 0){
                        st.push(1 / bin_pow(b, -a));
                    } else{
                        st.push(bin_pow(b, a));
                    }
                }
            }
        } else{
            st.push(stold(i));
        }
    }

    value = st.top();
    st.pop();
}

long double Poliz::getValue(){
    return value;
}
std::vector<std::string> Poliz::getPoliz(){
    return pexpression;
}
std::vector<std::string> Poliz::getLexem(){
    return lexem;
}
std::string Poliz::getExp(){
    return expression;
}

Poliz::Poliz(std::string exp) : expression(exp) {
    createLex();
    createPoliz();
    solvePoliz();
}