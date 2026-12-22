//Devilish Calculations from Brain Age: Concentration Training.
//Use this software however you like. Credit is appreciated, but not required.


#include <chrono>
#include <vector>
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <fstream>

void sleep() {std::this_thread::sleep_for(std::chrono::seconds(3));}
void shortDelay() {std::this_thread::sleep_for(std::chrono::milliseconds(400));}
bool isFull() {return !std::cin.eof() && std::cin.peek() != '\n';}
void clearAll() {std::cin.clear();
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int frando() {
return (std::rand() % 10); 
}

int srando(int first, char chop) {
if (chop == '+') {
int set = 10-first; return (std::rand() % set);
}
else {
return (std::rand() % (first+1));
}

}

char getOp() {
bool test = std::rand() % 2;
if (test) return '+';
else return '-';
}

int answer(int first, int second, char op) {
if (op == '+') return first+second;
else return first-second;
}

int problemCount(int level) {
return 20+level*2;
}


int main() {
std::srand(std::time({}));
std::vector<int> first {};
std::vector<int> second {};
std::vector<char> op {};
std::vector<int> third {};
int level; 
int ans{};
int correct{};
double percent {};



while (1) {
std::cout << "Enter the level to train at: ";
std::cin >> level;
if (isFull()) {
std::cout << "integers only\n\n";
clearAll();
}
else if (level < 1) {
std::cout << "minimum level is one\n\n";
clearAll();
}
else break;
}


for (int i = 0; i < 8; i++) {

int problem = problemCount(level);

for (int i = 0; i < level; i++) {
first.push_back(frando());
op.push_back(getOp());
second.push_back(srando(first[i],op[i]));
third.push_back(answer(first[i], second[i], op[i]));
}

std::cout << "Allocation complete\n\n";
std::cout << "Enter the answer that is " << (level-1) << " problems back.\n";
sleep();
for (int i = 0; i < (level-1); i++) {
std::cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
std::cout << first[i] << ' ' << op[i] << ' ' << second[i]; std::cout.flush();
sleep();
}

for (int i = 0; i < problem; i++) {
std::cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
std::cout << first[level-1] << ' ' << op[level-1] << ' ' << second[level-1] << " = ";
std::cin >> ans; 
if (isFull()) {std::cout << "integers only\n"; clearAll();}
else if(ans == third[0]) {std::cout << "yep\n"; ++correct;}
else std::cout << "nope\n";
shortDelay();
first.erase(first.begin()); op.erase(op.begin()); second.erase(second.begin()); third.erase(third.begin());
first.push_back(frando());
op.push_back(getOp());
second.push_back(srando(first[level-1],op[level-1]));
third.push_back(answer(first[level-1], second[level-1], op[level-1]));
}
std::cout << "\nComplete\n";
std::cout << correct << " out of " << problem << " correct\n";
percent = static_cast<double>(correct)/static_cast<double>(problem); correct = 0;
std::cout << "Percent correct: " << percent*100 << "\n\n";
first.clear(), second.clear(), third.clear(), op.clear();
if (percent > .95) {++level; std::cout << "You go up a level\n"; sleep(); }
else if (percent > .65) {std::cout << "You stay at the same level\n"; sleep(); }
else {if (level > 1) {--level; std::cout << "You go down a level\n"; sleep();} else std::cout << "You stay at the same level\n"; sleep(); }
}
std::cout << "Training complete\n";
}
