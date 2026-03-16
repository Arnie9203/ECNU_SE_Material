#include <iostream>
#include <string>
#include <vector>


void calculateGuessResult(const std::string& solution, const std::string& guess, int& num_correct, int& num_partial_correct) {
    num_correct = 0;
    num_partial_correct = 0;
    std::vector<int> solution_count(4, 0);
    std::vector<int> guess_count(4, 0);

    for (int i = 0; i < 4; i++) {
        if (solution[i] == guess[i]) {
            num_correct++;
        } else {
            switch (solution[i]) {
                case 'R':
                    solution_count[0]++;
                    break;
                case 'Y':
                    solution_count[1]++;
                    break;
                case 'G':
                    solution_count[2]++;
                    break;
                case 'B':
                    solution_count[3]++;
                    break;
            }
            switch (guess[i]) {
                case 'R':
                    guess_count[0]++;
                    break;
                case 'Y':
                    guess_count[1]++;
                    break;
                case 'G':
                    guess_count[2]++;
                    break;
                case 'B':
                    guess_count[3]++;
                    break;
            }
        }
    }

    for (int i = 0; i < 4; i++) {
        num_partial_correct += std::min(solution_count[i], guess_count[i]);
    }
}

int main() {
    std::string solution;
    std::string guess;
    std::cin >> solution;
    std::cin >> guess;

    int num_correct, num_partial_correct;
    calculateGuessResult(solution, guess, num_correct, num_partial_correct);

    std::cout << num_correct << std::endl;
    std::cout << num_partial_correct << std::endl;

    return 0;
}
